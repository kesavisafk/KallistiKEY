#include "control_server.h"
#include "diagnostics.h"
#include "payload_engine.h"
#include "device_settings.h"
#include "command_dispatch.h"
#include "serial_console.h"
#include "board_config.h"
#include "web_assets.h"
#include "file_storage.h"
#include "execution_history.h"
#include "example_catalog.h"
#include "usb_mode_manager.h"
#include "status_indicator.h"
#include "sd_interface.h"
#include "usb_mass_storage.h"
#include "resource_store.h"

#include <WiFi.h>
#include <SPIFFS.h>
#include <SD.h>
#include <ESPAsyncWebServer.h>
#include <Update.h>
#include <esp_system.h>
#include <nvs_flash.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

static AsyncWebServer server(80);
static AsyncWebSocket ws("/ws");
static File uploadFile;
static bool uploadRejected = false;
static bool fwUpdateOk = false;
static AsyncWebSocketClient *activeWsClient = nullptr;

static bool checkAuth(AsyncWebServerRequest *req) {
  String pw = device_settings::getWebPassword();
  if (!pw.length()) return true;
  if (req->hasHeader("X-Duck-Password")) {
    return req->header("X-Duck-Password") == pw;
  }
  if (req->hasParam("pw")) {
    return req->getParam("pw")->value() == pw;
  }
  return false;
}

static void sendAuthRequired(AsyncWebServerRequest *req) {
  req->send(401, "text/plain", "Unauthorized — set X-Duck-Password header or ?pw=");
}

static bool isScriptFile(const String &filename) {
  return filename.endsWith(".txt") || filename.endsWith(".duck");
}

static String scriptBaseName(const String &name) {
  if (name.startsWith("sd:") || name.startsWith("SD:")) return name.substring(3);
  return name;
}

static bool isSafeScriptName(const String &name) {
  String base = scriptBaseName(name);
  if (!base.length() || !isScriptFile(base)) return false;
  if (base.indexOf("..") >= 0 || base.indexOf('\\') >= 0) return false;
  for (size_t i = 0; i < base.length(); ++i) {
    char c = base[i];
    bool ok = (c >= 'a' && c <= 'z') ||
              (c >= 'A' && c <= 'Z') ||
              (c >= '0' && c <= '9') ||
              c == '_' || c == '-' || c == '.' || c == '/';
    if (!ok) return false;
  }
  return true;
}

static bool parseScriptParam(const String &name, file_storage::Ref &ref) {
  if (!isSafeScriptName(name)) return false;
  if (!file_storage::parseRef(name, ref)) return false;
  return true;
}

static bool wantsSdStorage(AsyncWebServerRequest *req) {
  if (req->hasParam("storage")) {
    String v = req->getParam("storage")->value();
    v.toLowerCase();
    return v == "sd";
  }
  if (req->hasParam("storage", true)) {
    String v = req->getParam("storage", true)->value();
    v.toLowerCase();
    return v == "sd";
  }
  return false;
}

static String getContentType(const String &filename) {
  if (filename.endsWith(".html")) return "text/html";
  if (filename.endsWith(".css"))  return "text/css";
  if (filename.endsWith(".js"))   return "application/javascript";
  if (filename.endsWith(".png"))  return "image/png";
  if (filename.endsWith(".jpg"))  return "image/jpeg";
  if (filename.endsWith(".ico"))  return "image/x-icon";
  return "text/plain";
}

static bool loadScriptBody(const String &filename, String &body, String &err, int &httpCode);

static void handleListScripts(AsyncWebServerRequest *req) {
  if (!checkAuth(req)) { sendAuthRequired(req); return; }
  bool includeSd = req->hasParam("include_sd") && req->getParam("include_sd")->value() == "1";
  req->send(200, "application/json", file_storage::listAllScriptsJson(includeSd));
}

static void handleLibrary(AsyncWebServerRequest *req) {
  if (!checkAuth(req)) { sendAuthRequired(req); return; }
  if (req->hasParam("s")) {
    String body, err;
    int code = 500;
    if (!loadScriptBody(req->getParam("s")->value(), body, err, code)) {
      req->send(code, "text/plain", err);
      return;
    }
    req->send(200, "text/plain", body);
    return;
  }
  if (req->hasParam("all")) {
    req->send(200, "application/json", example_catalog::listCombinedJson());
    return;
  }
  req->send(200, "application/json", example_catalog::listJson());
}

static void handleExecLog(AsyncWebServerRequest *req) {
  if (!checkAuth(req)) { sendAuthRequired(req); return; }
  if (req->hasParam("format") && req->getParam("format")->value() == "text") {
    req->send(200, "text/plain", execution_history::getText());
    return;
  }
  req->send(200, "application/json", execution_history::getJson());
}

static void handleStorageInfo(AsyncWebServerRequest *req) {
  req->send(200, "application/json", file_storage::infoJson());
}

static void handleDeleteScript(AsyncWebServerRequest *req) {
  if (!checkAuth(req)) { sendAuthRequired(req); return; }
  if (!req->hasParam("s") && !req->hasParam("s", true)) {
    req->send(400, "text/plain", "Missing parameter s");
    return;
  }
  String filename = req->hasParam("s", true)
      ? req->getParam("s", true)->value()
      : req->getParam("s")->value();
  file_storage::Ref ref;
  if (!parseScriptParam(filename, ref)) {
    req->send(400, "text/plain", "Invalid script name");
    return;
  }
  if (ref.volume == file_storage::Volume::SD && usb_mass_storage::active()) {
    req->send(409, "text/plain", "Disable MSC before deleting a script from the SD card.");
    return;
  }
  if (ref.volume == file_storage::Volume::SD && !sd_interface::ready()) {
    req->send(409, "text/plain", "Enable the SD interface and make sure the card is mounted before deleting this script.");
    return;
  }
  if (!file_storage::exists(ref)) {
    req->send(404, "text/plain", "Not found");
    return;
  }
  if (!file_storage::remove(ref)) {
    req->send(500, "text/plain", "Delete failed. Check storage availability and disable MSC if the file is on SD.");
    return;
  }
  if (file_storage::exists(ref)) {
    req->send(500, "text/plain", "Delete was not confirmed by the filesystem.");
    return;
  }
  if (ref.volume == file_storage::Volume::SPIFFS) {
    // Prevent bundled examples from being silently reinstalled on the next
    // boot. A new firmware bundle version makes updated examples available.
    if (!resource_store::markScriptDeleted(ref.path)) {
      diagnostics::warn(String("Deleted script but could not persist its bundle tombstone: ") + ref.display);
    }
  }
  req->send(200, "text/plain", "Deleted " + ref.display);
}

static void handleRunScript(AsyncWebServerRequest *req) {
  if (!checkAuth(req)) { sendAuthRequired(req); return; }
  if (req->hasParam("cmd")) {
    String cmd = req->getParam("cmd")->value();
    if (!cmd.length()) {
      req->send(400, "text/plain", "Empty cmd");
      return;
    }
    if (!command_dispatch::executeNow(cmd)) {
      req->send(400, "text/plain", "Command parse failed");
      return;
    }
    req->send(200, "text/plain", "Run: " + cmd);
    return;
  }

  if (!req->hasParam("s")) {
    req->send(400, "text/plain", "Missing parameter s");
    return;
  }
  String filename = req->getParam("s")->value();
  if (!isSafeScriptName(filename)) {
    req->send(400, "text/plain", "Invalid script name");
    return;
  }
  file_storage::Ref ref;
  if (!file_storage::resolveScript(filename, ref)) {
    String libraryBody;
    if (!example_catalog::readExample(filename, libraryBody)) {
      req->send(404, "text/plain", "Not found");
      return;
    }
    if (!file_storage::parseRef(filename, ref)) {
      req->send(400, "text/plain", "Invalid script name");
      return;
    }
    if (!file_storage::writeFile(ref, libraryBody)) {
      req->send(500, "text/plain", "Failed to install library script");
      return;
    }
    if (!file_storage::resolveScript(filename, ref)) {
      req->send(500, "text/plain", "Installed library script but could not resolve it");
      return;
    }
  }
  if (!payload_engine::run(ref.display)) {
    req->send(409, "text/plain", "Already running or failed");
    return;
  }
  req->send(200, "text/plain", "Running");
}

static void handleSaveSettings(AsyncWebServerRequest *req) {
  if (!checkAuth(req)) { sendAuthRequired(req); return; }
  if (req->hasParam("ssid", true)) {
    String ssid = req->getParam("ssid", true)->value();
    if (!ssid.length() || ssid.length() > 32) {
      req->send(400, "text/plain", "Invalid ssid");
      return;
    }
    device_settings::setSSID(ssid);
  }

  if (req->hasParam("password", true)) {
    String password = req->getParam("password", true)->value();
    if (password.length() < 8 || password.length() > 63) {
      req->send(400, "text/plain", "Invalid password");
      return;
    }
    device_settings::setPassword(password);
  }

  if (req->hasParam("channel", true)) {
    uint8_t channel = static_cast<uint8_t>(req->getParam("channel", true)->value().toInt());
    if (channel < 1 || channel > 13) {
      req->send(400, "text/plain", "Invalid channel");
      return;
    }
    device_settings::setChannel(channel);
  }

  if (req->hasParam("autorun_script", true)) {
    String scriptName = req->getParam("autorun_script", true)->value();
    if (scriptName.length() && !isSafeScriptName(scriptName)) {
      req->send(400, "text/plain", "Invalid script name");
      return;
    }
    if (scriptName.length()) {
      file_storage::Ref ref;
      if (!file_storage::resolveScript(scriptName, ref)) {
        req->send(404, "text/plain", "Script not found");
        return;
      }
    }
    device_settings::setAutorun(scriptName);
  }

  if (req->hasParam("stealth", true)) {
    device_settings::setStealthMode(req->getParam("stealth", true)->value() == "1");
  }
  if (req->hasParam("hidden_ap", true)) {
    device_settings::setHiddenAp(req->getParam("hidden_ap", true)->value() == "1");
  }
  if (req->hasParam("disable_led", true)) {
    device_settings::setDisableLed(req->getParam("disable_led", true)->value() == "1");
  }
  if (req->hasParam("led_color", true)) {
    if (!device_settings::setLedColorHex(req->getParam("led_color", true)->value())) {
      req->send(400, "text/plain", "Invalid LED color");
      return;
    }
  }
  if (req->hasParam("web_password", true)) {
    device_settings::setWebPassword(req->getParam("web_password", true)->value());
  }
  if (req->hasParam("autorun_delay_min", true) && req->hasParam("autorun_delay_max", true)) {
    device_settings::setAutorunDelay(
        static_cast<uint16_t>(req->getParam("autorun_delay_min", true)->value().toInt()),
        static_cast<uint16_t>(req->getParam("autorun_delay_max", true)->value().toInt()));
  }

  device_settings::save();
  if (device_settings::getDisableLed()) {
    status_indicator::setColor(0, 0, 0);
  } else if (!payload_engine::running()) {
    uint32_t color = device_settings::getLedColor();
    status_indicator::setColor((color >> 16) & 0xFF, (color >> 8) & 0xFF, color & 0xFF);
  }
  req->send(200, "text/plain", "OK (reboot to apply hidden AP)");
}

static void handleGetSettings(AsyncWebServerRequest *req) {
  if (!checkAuth(req)) { sendAuthRequired(req); return; }
  String json = "{";
  json += "\"ssid\":\"" + device_settings::getSSID() + "\",";
  json += "\"password\":\"" + device_settings::getPassword() + "\",";
  json += "\"channel\":" + String(device_settings::getChannel()) + ",";
  json += "\"autorun_script\":\"" + device_settings::getAutorun() + "\",";
  json += "\"stealth\":" + String(device_settings::getStealthMode() ? "true" : "false") + ",";
  json += "\"hidden_ap\":" + String(device_settings::getHiddenAp() ? "true" : "false") + ",";
  json += "\"disable_led\":" + String(device_settings::getDisableLed() ? "true" : "false") + ",";
  json += "\"led_color\":\"" + device_settings::getLedColorHex() + "\",";
  json += "\"web_password\":\"" + device_settings::getWebPassword() + "\",";
  json += "\"autorun_delay_min\":" + String(device_settings::getAutorunDelayMin()) + ",";
  json += "\"autorun_delay_max\":" + String(device_settings::getAutorunDelayMax());
  json += "}";
  req->send(200, "application/json", json);
}

static void onUpload(AsyncWebServerRequest *request, String filename, size_t index,
                     uint8_t *data, size_t len, bool final) {
  if (!index) {
    if (!checkAuth(request)) {
      uploadRejected = true;
      request->send(401, "text/plain", "Unauthorized");
      return;
    }
    uploadRejected = false;
    if (!isSafeScriptName(filename)) {
      uploadRejected = true;
      request->send(400, "text/plain", "Invalid script name");
      return;
    }
    file_storage::Ref ref;
    if (wantsSdStorage(request)) {
      if (usb_mass_storage::active()) {
        uploadRejected = true;
        request->send(409, "text/plain", "Disable MSC before uploading to the SD card");
        return;
      }
      if (!sd_interface::ready()) {
        uploadRejected = true;
        request->send(409, "text/plain", "Enable the SD interface and make sure a card is mounted before uploading");
        return;
      }
      if (!file_storage::parseRef("sd:scripts/" + scriptBaseName(filename), ref)) {
        uploadRejected = true;
        request->send(400, "text/plain", "SD not available");
        return;
      }
#if SD_ENABLED
      uploadFile = SD.open(ref.path, FILE_WRITE);
#else
      uploadRejected = true;
      request->send(400, "text/plain", "SD disabled");
      return;
#endif
    } else {
      uploadFile = SPIFFS.open("/" + scriptBaseName(filename), FILE_WRITE);
    }
    if (!uploadFile) {
      uploadRejected = true;
      request->send(500, "text/plain", "Open failed");
      return;
    }
  }

  if (!uploadRejected && uploadFile) {
    uploadFile.write(data, len);
  }

  if (final) {
    if (uploadFile) uploadFile.close();
    if (!uploadRejected) {
      request->send(200, "text/plain", "Uploaded");
    }
  }
}

static void onFirmwareUpload(AsyncWebServerRequest *request, String filename, size_t index,
                             uint8_t *data, size_t len, bool final) {
  (void)filename;
  if (!index) {
    fwUpdateOk = false;
    if (!Update.begin(UPDATE_SIZE_UNKNOWN)) {
      request->send(500, "text/plain", "Update begin failed");
      return;
    }
  }

  if (Update.write(data, len) != len) {
    Update.abort();
    request->send(500, "text/plain", "Update write failed");
    return;
  }

  if (final) {
    fwUpdateOk = Update.end(true);
  }
}

static const char *currentResetReasonName() {
  switch (esp_reset_reason()) {
    case ESP_RST_POWERON: return "POWERON";
    case ESP_RST_EXT: return "EXTERNAL";
    case ESP_RST_SW: return "SOFTWARE";
    case ESP_RST_PANIC: return "PANIC";
    case ESP_RST_INT_WDT: return "INT_WATCHDOG";
    case ESP_RST_TASK_WDT: return "TASK_WATCHDOG";
    case ESP_RST_WDT: return "WATCHDOG";
    case ESP_RST_DEEPSLEEP: return "DEEPSLEEP";
    case ESP_RST_BROWNOUT: return "BROWNOUT";
    case ESP_RST_SDIO: return "SDIO";
    default: return "OTHER";
  }
}

static void handleStatus(AsyncWebServerRequest *req) {
  if (!checkAuth(req)) { sendAuthRequired(req); return; }
  String json = "{";
  json += "\"running\":";
  json += payload_engine::running() ? "true" : "false";
  json += ",\"autorunEnabled\":";
  json += device_settings::autorunEnabled() ? "true" : "false";
  json += ",\"autorunScript\":\"";
  json += device_settings::getAutorun();
  json += "\",\"ssid\":\"";
  json += device_settings::getSSID();
  json += "\",\"channel\":";
  json += String(device_settings::getChannel());
  json += ",\"sdReady\":";
  json += file_storage::sdReady() ? "true" : "false";
  json += ",\"sdPresent\":";
  json += sd_interface::detected() ? "true" : "false";
  json += ",\"sdEnabled\":";
  json += sd_interface::enabled() ? "true" : "false";
  json += ",\"mscAvailable\":";
  json += usb_mass_storage::available() ? "true" : "false";
  json += ",\"script\":\"";
  json += payload_engine::runningScript();
  json += "\",\"line\":";
  json += String(payload_engine::currentLine());
  json += ",\"lastError\":\"";
  json += payload_engine::lastError();
  json += "\",\"hid\":";
  json += usb_mode_manager::hidEnabled() ? "true" : "false";
  json += ",\"storage\":";
  json += usb_mode_manager::storageEnabled() ? "true" : "false";
  json += ",\"resetReason\":\"";
  json += currentResetReasonName();
  json += "\"}";
  req->send(200, "application/json", json);
}

static void handleSetLed(AsyncWebServerRequest *req) {
  if (!checkAuth(req)) { sendAuthRequired(req); return; }
  if (!req->hasParam("color", true)) {
    req->send(400, "text/plain", "Missing color");
    return;
  }
  if (!device_settings::setLedColorHex(req->getParam("color", true)->value())) {
    req->send(400, "text/plain", "Invalid LED color");
    return;
  }
  device_settings::save();
  if (device_settings::getDisableLed()) {
    status_indicator::setColor(0, 0, 0);
    req->send(200, "text/plain", "Saved (LED disabled)");
    return;
  }
  uint32_t color = device_settings::getLedColor();
  status_indicator::setColor((color >> 16) & 0xFF, (color >> 8) & 0xFF, color & 0xFF);
  req->send(200, "text/plain", "LED color saved");
}

static bool loadScriptBody(const String &filename, String &body, String &err, int &httpCode) {
  String name = filename;
  name.trim();
  if (!name.length()) {
    err = "Empty name";
    httpCode = 400;
    return false;
  }
  if (!isSafeScriptName(name)) {
    err = "Invalid script name";
    httpCode = 400;
    return false;
  }
  file_storage::Ref ref;
  if (file_storage::resolveScriptForLoad(name, ref)) {
    body = file_storage::readFile(ref);
    httpCode = 200;
    return true;
  }
  if (example_catalog::readFirmware(name, body)) {
    httpCode = 200;
    return true;
  }
  err = "Not found: " + name;
  httpCode = 404;
  return false;
}

static void handleGetScript(AsyncWebServerRequest *req) {
  if (!checkAuth(req)) { sendAuthRequired(req); return; }
  if (!req->hasParam("s")) {
    req->send(400, "text/plain", "Missing parameter s");
    return;
  }
  String body, err;
  int code = 500;
  if (!loadScriptBody(req->getParam("s")->value(), body, err, code)) {
    req->send(code, "text/plain", err);
    return;
  }
  req->send(200, "text/plain", body);
}

static void handleLoadScriptPost(AsyncWebServerRequest *req) {
  if (!checkAuth(req)) { sendAuthRequired(req); return; }
  if (!req->hasParam("name", true)) {
    req->send(400, "text/plain", "Missing name");
    return;
  }
  String body, err;
  int code = 500;
  if (!loadScriptBody(req->getParam("name", true)->value(), body, err, code)) {
    req->send(code, "text/plain", err);
    return;
  }
  req->send(200, "text/plain", body);
}

static void handleSaveScript(AsyncWebServerRequest *req) {
  if (!checkAuth(req)) { sendAuthRequired(req); return; }
  if (!req->hasParam("name", true) || !req->hasParam("content", true)) {
    req->send(400, "text/plain", "Missing name or content");
    return;
  }
  String filename = req->getParam("name", true)->value();
  filename.trim();
  if (!isSafeScriptName(filename)) {
    req->send(400, "text/plain", "Invalid script name");
    return;
  }
  file_storage::Ref ref;
  if (wantsSdStorage(req)) {
    if (usb_mass_storage::active()) {
      req->send(409, "text/plain", "Disable MSC before saving scripts to the SD card");
      return;
    }
    if (!sd_interface::ready()) {
      req->send(409, "text/plain", "Enable the SD interface and make sure a card is mounted before saving");
      return;
    }
    String sdName = filename;
    if (!sdName.startsWith("sd:") && !sdName.startsWith("SD:")) {
      sdName = "sd:" + scriptBaseName(filename);
    }
    if (!parseScriptParam(sdName, ref)) {
      req->send(400, "text/plain", "SD not available");
      return;
    }
  } else {
    if (!parseScriptParam(filename, ref)) {
      req->send(400, "text/plain", "Invalid name");
      return;
    }
  }
  String content = req->getParam("content", true)->value();
  if (!file_storage::writeFile(ref, content)) {
    req->send(500, "text/plain", "Write failed");
    return;
  }
  req->send(200, "text/plain", "Saved to " + ref.display);
}

static void handleSendLine(AsyncWebServerRequest *req) {
  if (!checkAuth(req)) { sendAuthRequired(req); return; }
  if (!req->hasParam("line", true)) {
    req->send(400, "text/plain", "Missing line");
    return;
  }
  String line = req->getParam("line", true)->value();
  if (!line.length()) {
    req->send(400, "text/plain", "Empty line");
    return;
  }
  if (!command_dispatch::executeNow(line)) {
    req->send(400, "text/plain", "Command parse failed");
    return;
  }
  req->send(200, "text/plain", "OK");
}

static void wsOut(const char *s) {
  if (activeWsClient) activeWsClient->text(s);
}

static void onWsEvent(AsyncWebSocket *serverPtr, AsyncWebSocketClient *client,
                      AwsEventType type, void *arg, uint8_t *data, size_t len) {
  (void)serverPtr;
  if (type != WS_EVT_DATA) return;
  AwsFrameInfo *info = reinterpret_cast<AwsFrameInfo *>(arg);
  if (!info || info->opcode != WS_TEXT || !info->final || info->index != 0) return;
  String cmd;
  cmd.reserve(len + 1);
  for (size_t i = 0; i < len; ++i) cmd += static_cast<char>(data[i]);
  activeWsClient = client;
  serial_console::parse(cmd.c_str(), wsOut, true);
  activeWsClient = nullptr;
}

static void sendProgmemNoCache(AsyncWebServerRequest *req, int status,
                               const char *contentType, PGM_P content) {
  AsyncWebServerResponse *response =
      req->beginResponse_P(status, String(contentType), content);
  if (!response) {
    req->send(500, "text/plain", "Could not create UI response");
    return;
  }
  response->addHeader("Cache-Control", "no-store, no-cache, must-revalidate, max-age=0");
  response->addHeader("Pragma", "no-cache");
  response->addHeader("Expires", "0");
  req->send(response);
}

static void sendSpiffsNoCache(AsyncWebServerRequest *req, const String &path,
                              const String &contentType) {
  AsyncWebServerResponse *response = req->beginResponse(SPIFFS, path, contentType);
  if (!response) {
    req->send(500, "text/plain", "Could not create SPIFFS response");
    return;
  }
  response->addHeader("Cache-Control", "no-store, no-cache, must-revalidate, max-age=0");
  response->addHeader("Pragma", "no-cache");
  response->addHeader("Expires", "0");
  req->send(response);
}

static void handleSetMode(AsyncWebServerRequest *req) {
  if (!checkAuth(req)) { sendAuthRequired(req); return; }
  if (!req->hasParam("hid", true) || !req->hasParam("storage", true)) {
    req->send(400, "text/plain", "Missing hid or storage mode");
    return;
  }
  if (payload_engine::running()) {
    req->send(409, "text/plain", "Stop the running script before changing USB modes");
    return;
  }

  bool hidOn = req->getParam("hid", true)->value() == "1";
  bool storageOn = req->getParam("storage", true)->value() == "1";
  bool sdOn = sd_interface::enabled();
  if (req->hasParam("sd", true)) sdOn = req->getParam("sd", true)->value() == "1";
  if (storageOn && !sdOn) {
    req->send(409, "text/plain", "Enable the SD interface before enabling MSC");
    return;
  }
  if (storageOn && !sd_interface::detected()) {
    req->send(409, "text/plain", "SD card is not detected; MSC was not enabled");
    return;
  }
  if (storageOn && !usb_mass_storage::available()) {
    req->send(409, "text/plain", "MSC is unavailable; check the board USB mode and reboot");
    return;
  }

  // Hide MSC before changing SD availability so the USB host never owns a card
  // whose firmware-side interface is being switched off.
  if (!sdOn) usb_mode_manager::setStorage(false);
  sd_interface::setEnabled(sdOn);

  if (hidOn && storageOn) usb_mode_manager::setHidStorage();
  else if (hidOn) usb_mode_manager::setHidOnly();
  else if (storageOn) usb_mode_manager::setStorageOnly();
  else usb_mode_manager::setOff();
  req->send(200, "text/plain", "Exposed interfaces updated");
}

static void factoryResetWorker(void *parameter) {
  (void)parameter;
  vTaskDelay(pdMS_TO_TICKS(1200)); // allow the HTTP confirmation response to reach the browser
  usb_mode_manager::setHidOnly();
  const bool filesystemOk = SPIFFS.format();
  const esp_err_t nvsResult = nvs_flash_erase();
  if (!filesystemOk) diagnostics::error("Factory reset: SPIFFS format failed");
  if (nvsResult != ESP_OK) diagnostics::error(String("Factory reset: NVS erase failed: ") + String((int)nvsResult));
  diagnostics::warn("Factory reset complete; restarting to reinstall bundled assets");
  vTaskDelay(pdMS_TO_TICKS(300));
  ESP.restart();
  vTaskDelete(nullptr);
}

static void handleFactoryReset(AsyncWebServerRequest *req) {
  if (!checkAuth(req)) { sendAuthRequired(req); return; }
  if (payload_engine::running()) {
    req->send(409, "text/plain", "Stop the running script before factory reset");
    return;
  }
  // Preserve the application/bootloader. Reset all user data in internal SPIFFS
  // and NVS; the bundled UI/scripts are restored by embedded_data on next boot.
  BaseType_t created = xTaskCreate(factoryResetWorker, "factory-reset", 4096, nullptr, 1, nullptr);
  if (created != pdPASS) {
    req->send(500, "text/plain", "Could not start factory reset task");
    return;
  }
  req->send(202, "text/plain", "Factory reset accepted. Internal data will be erased and the device will reboot.");
}

static void handleStatic(AsyncWebServerRequest *req) {
  String path = req->url();
  if (path == "/" || path == "/index.html" || path == "/index.htm") {
    if (SPIFFS.exists("/index.html")) {
      sendSpiffsNoCache(req, "/index.html", "text/html");
    } else {
      req->send(503, "text/plain", "KallistiKEY UI is missing from SPIFFS; reinstall the single-sketch firmware bundle.");
    }
    return;
  }
  if (path == "/settings.html") {
    sendProgmemNoCache(req, 200, "text/html", SETTINGS_HTML);
    return;
  }
  if (path == "/terminal.html") {
    sendProgmemNoCache(req, 200, "text/html", TERMINAL_HTML);
    return;
  }
  if (path == "/error404.html") {
    sendProgmemNoCache(req, 404, "text/html", ERROR404_HTML);
    return;
  }
  if (path == "/style.css") {
    sendProgmemNoCache(req, 200, "text/css", STYLE_CSS);
    return;
  }
  if (path == "/index.js") {
    sendProgmemNoCache(req, 200, "application/javascript", INDEX_JS);
    return;
  }
  if (path == "/script.js") {
    sendProgmemNoCache(req, 200, "application/javascript", INDEX_JS);
    return;
  }
  if (path == "/settings.js") {
    sendProgmemNoCache(req, 200, "application/javascript", SETTINGS_JS);
    return;
  }
  if (path == "/terminal.js") {
    sendProgmemNoCache(req, 200, "application/javascript", TERMINAL_JS);
    return;
  }
  if (path == "/three.min.js" || path == "/kallisti_model.js" || path == "/viewer.js") {
    String gzipPath = path + ".gz";
    if (SPIFFS.exists(gzipPath)) {
      AsyncWebServerResponse *response = req->beginResponse(SPIFFS, gzipPath, "application/javascript");
      response->addHeader("Content-Encoding", "gzip");
      response->addHeader("Cache-Control", "no-store");
      req->send(response);
      return;
    }
  }
  if (SPIFFS.exists(path)) {
    sendSpiffsNoCache(req, path, getContentType(path));
  } else {
    sendProgmemNoCache(req, 404, "text/html", ERROR404_HTML);
  }
}

namespace control_server {

void begin() {
  WiFi.mode(WIFI_AP);
  int hidden = device_settings::getHiddenAp() ? 1 : 0;
  WiFi.softAP(device_settings::getSSID().c_str(),
              device_settings::getPassword().c_str(),
              device_settings::getChannel(),
              hidden);

  diagnostics::info("AP SSID: " + device_settings::getSSID());
  diagnostics::info("AP IP: " + WiFi.softAPIP().toString());

  server.on("/list", HTTP_GET, handleListScripts);
  server.on("/library", HTTP_GET, handleLibrary);
  server.on("/exec/log", HTTP_GET, handleExecLog);
  server.on("/storage", HTTP_GET, handleStorageInfo);
  server.on("/script", HTTP_GET, handleGetScript);
  server.on("/script/load", HTTP_POST, handleLoadScriptPost);
  server.on("/script", HTTP_POST, handleSaveScript);
  server.on("/delete", HTTP_GET, handleDeleteScript);
  server.on("/delete", HTTP_POST, handleDeleteScript);
  server.on("/run", HTTP_GET, handleRunScript);
  server.on("/status", HTTP_GET, handleStatus);
  server.on("/mode", HTTP_POST, handleSetMode);
  server.on("/factory-reset", HTTP_POST, handleFactoryReset);
  server.on("/led", HTTP_POST, handleSetLed);
  server.on("/settings", HTTP_GET, handleGetSettings);
  server.on("/settings", HTTP_POST, handleSaveSettings);
  server.on("/send", HTTP_POST, handleSendLine);
  server.on("/upload", HTTP_POST,
            [](AsyncWebServerRequest *request) { /* handled in onUpload */ },
            onUpload);
  server.on("/update", HTTP_POST,
            [](AsyncWebServerRequest *request) {
              if (fwUpdateOk) {
                request->send(200, "text/plain", "OK");
                delay(100);
                ESP.restart();
              } else {
                request->send(500, "text/plain", "FAIL");
              }
            },
            onFirmwareUpload);

  ws.onEvent(onWsEvent);
  server.addHandler(&ws);
  server.onNotFound(handleStatic);

  server.begin();
  diagnostics::info("Webserver started");
}

}
