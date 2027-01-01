#include "serial_console.h"
#include "payload_engine.h"
#include "device_settings.h"
#include "command_dispatch.h"
#include "diagnostics.h"
#include "flash_filesystem.h"
#include "file_storage.h"
#include "usb_mode_manager.h"
#include "execution_history.h"

namespace {
String lineBuffer;
PrintFunction activePrint = nullptr;

String trimLine(const String &in) {
  String s = in;
  s.trim();
  return s;
}

bool startsWithNoCase(const String &s, const char *pfx) {
  String a = s;
  String b = String(pfx);
  a.toLowerCase();
  b.toLowerCase();
  return a.startsWith(b);
}

bool equalsNoCase(const String &aIn, const char *bIn) {
  String a = aIn;
  String b = String(bIn);
  a.toLowerCase();
  b.toLowerCase();
  return a == b;
}

String normalizePath(const String &in) {
  if (!in.length()) return "/";
  if (in[0] == '/') return in;
  return "/" + in;
}

void out(const String &msg) {
  if (activePrint) activePrint(msg.c_str());
}

void serialOut(const char *s) { Serial.println(s); }

void printHelp() {
  out("CLI commands:");
  out("  help, ram, version, settings, set, reset, status, log");
  out("  run <file.txt>, stop, send <duckscript-line>");
  out("  autorun <file.txt|off>");
  out("  mem, format, ls <path>, cat <file>");
  out("  create <file>, remove <file>, rename <a> <b>");
  out("  write <file> <content>");
  out("  stream <file>, read, close");
  out("  File commands operate on internal SPIFFS only.");
  out("  Use USB mass storage on the host computer to manage the SD card.");
  out("Ducky extras: VAR, IF/ELSE, WHILE, SAVE/APPEND/READ, ATTACKMODE, LOCALE");
  out("Stealth settings: stealth, hidden_ap, disable_led, web_password,");
  out("  autorun_delay_min, autorun_delay_max (use: set <name> <value>)");
}

void executeCommand(const String &raw) {
  String cmd = trimLine(raw);
  if (!cmd.length()) return;

  if (startsWithNoCase(cmd, "help")) {
    printHelp();
    return;
  }
  if (startsWithNoCase(cmd, "ram")) {
    out(String(ESP.getFreeHeap()) + " bytes available");
    return;
  }
  if (startsWithNoCase(cmd, "version")) {
    out("Version S3-port");
    return;
  }
  if (startsWithNoCase(cmd, "settings")) {
    String s = "";
    s += "ssid=" + device_settings::getSSID() + "\n";
    s += "password=" + device_settings::getPassword() + "\n";
    s += "channel=" + String(device_settings::getChannel()) + "\n";
    s += "autorun=" + device_settings::getAutorun() + "\n";
    s += "stealth=" + String(device_settings::getStealthMode() ? 1 : 0) + "\n";
    s += "hidden_ap=" + String(device_settings::getHiddenAp() ? 1 : 0) + "\n";
    s += "disable_led=" + String(device_settings::getDisableLed() ? 1 : 0) + "\n";
    s += "web_password=" + device_settings::getWebPassword() + "\n";
    s += "autorun_delay_min=" + String(device_settings::getAutorunDelayMin()) + "\n";
    s += "autorun_delay_max=" + String(device_settings::getAutorunDelayMax()) + "\n";
    out(s);
    return;
  }
  if (startsWithNoCase(cmd, "log")) {
    out(execution_history::getText());
    return;
  }
  if (startsWithNoCase(cmd, "set ")) {
    String rest = trimLine(cmd.substring(4));
    int sp = rest.indexOf(' ');
    if (sp < 0) {
      out("Usage: set <name> <value>");
      return;
    }
    String name = trimLine(rest.substring(0, sp));
    String value = trimLine(rest.substring(sp + 1));
    if (value.startsWith("\"") && value.endsWith("\"") && value.length() >= 2) {
      value = value.substring(1, value.length() - 1);
    }
    name.toLowerCase();
    if (name == "ssid") device_settings::setSSID(value);
    else if (name == "password") device_settings::setPassword(value);
    else if (name == "channel") device_settings::setChannel(static_cast<uint8_t>(value.toInt()));
    else if (name == "autorun") {
      if (value.length() && !equalsNoCase(value, "off")) {
        file_storage::Ref ref;
        if (!file_storage::resolveScript(value, ref)) {
          out("Autorun accepts scripts stored in internal SPIFFS only.");
          return;
        }
        device_settings::setAutorun(ref.display);
      } else {
        device_settings::setAutorun("");
      }
    }
    else if (name == "stealth") device_settings::setStealthMode(value == "1" || equalsNoCase(value, "true"));
    else if (name == "hidden_ap") device_settings::setHiddenAp(value == "1" || equalsNoCase(value, "true"));
    else if (name == "disable_led") device_settings::setDisableLed(value == "1" || equalsNoCase(value, "true"));
    else if (name == "web_password") device_settings::setWebPassword(value);
    else if (name == "autorun_delay_min") {
      uint16_t maxv = device_settings::getAutorunDelayMax();
      device_settings::setAutorunDelay(static_cast<uint16_t>(value.toInt()), maxv);
    } else if (name == "autorun_delay_max") {
      uint16_t minv = device_settings::getAutorunDelayMin();
      device_settings::setAutorunDelay(minv, static_cast<uint16_t>(value.toInt()));
    } else {
      out("Unknown setting");
      return;
    }
    device_settings::save();
    out("> set \"" + name + "\" to \"" + value + "\"");
    return;
  }
  if (startsWithNoCase(cmd, "reset")) {
    device_settings::reset();
    out("Settings reset");
    return;
  }
  if (startsWithNoCase(cmd, "status")) {
    out(String("running=") + (payload_engine::running() ? "1" : "0") +
        ", script=" + payload_engine::runningScript() +
        ", line=" + String(payload_engine::currentLine()) +
        ", autorun=" + (device_settings::autorunEnabled() ? device_settings::getAutorun() : String("off")) +
        ", sd_msc_ready=" + (file_storage::sdReady() ? "1" : "0") +
        ", hid=" + (usb_mode_manager::hidEnabled() ? "1" : "0") +
        ", storage_usb=" + (usb_mode_manager::storageEnabled() ? "1" : "0"));
    if (payload_engine::lastError().length()) out("last_error=" + payload_engine::lastError());
    return;
  }
  if (equalsNoCase(cmd, "sd") || startsWithNoCase(cmd, "sd status") ||
      startsWithNoCase(cmd, "sdls") || startsWithNoCase(cmd, "import ") ||
      startsWithNoCase(cmd, "export ")) {
    out("SD file operations are disabled. Use USB mass storage from the host computer.");
    return;
  }
  if (startsWithNoCase(cmd, "run ")) {
    String name = trimLine(cmd.substring(4));
    if (!payload_engine::run(name)) out("Busy or failed to start");
    else out("> started \"" + name + "\"");
    return;
  }
  if (startsWithNoCase(cmd, "stop")) {
    payload_engine::stop();
    out("Stopped");
    return;
  }
  if (startsWithNoCase(cmd, "send ")) {
    String line = cmd.substring(5);
    if (!command_dispatch::executeNow(line)) out("Send failed");
    else out("OK");
    return;
  }
  if (startsWithNoCase(cmd, "autorun ")) {
    String value = trimLine(cmd.substring(8));
    if (startsWithNoCase(value, "off")) {
      device_settings::setAutorun("");
    } else {
      file_storage::Ref ref;
      if (!file_storage::resolveScript(value, ref)) {
        out("Autorun accepts scripts stored in internal SPIFFS only.");
        return;
      }
      device_settings::setAutorun(ref.display);
    }
    device_settings::save();
    out("Autorun saved");
    return;
  }

  if (startsWithNoCase(cmd, "mem")) {
    out(String(flash_filesystem::size()) + " byte");
    out(String(flash_filesystem::usedBytes()) + " byte used");
    out(String(flash_filesystem::freeBytes()) + " byte free");
    return;
  }
  if (startsWithNoCase(cmd, "format")) {
    out(flash_filesystem::format() ? "Formatted SPIFFS" : "Format failed");
    return;
  }
  if (startsWithNoCase(cmd, "ls")) {
    String path = "/";
    if (cmd.length() > 2) path = trimLine(cmd.substring(2));
    out(flash_filesystem::listDir(path));
    return;
  }
  if (startsWithNoCase(cmd, "cat ")) {
    String path = trimLine(cmd.substring(4));
    if (startsWithNoCase(path, "sd:") || startsWithNoCase(path, "sd/") || startsWithNoCase(path, "/sd/")) {
      out("SD file operations are disabled. Use USB mass storage from the host computer.");
      return;
    }
    file_storage::Ref ref;
    if (file_storage::parseRef(path, ref) && file_storage::exists(ref)) {
      out(file_storage::readFile(ref));
    } else {
      out(flash_filesystem::readFile(path));
    }
    return;
  }
  if (startsWithNoCase(cmd, "create ")) {
    String path = trimLine(cmd.substring(7));
    if (startsWithNoCase(path, "sd:") || startsWithNoCase(path, "sd/") || startsWithNoCase(path, "/sd/")) {
      out("SD file operations are disabled. Use USB mass storage from the host computer.");
      return;
    }
    out(flash_filesystem::create(path) ? ("> created file \"" + normalizePath(path) + "\"") : "Create failed");
    return;
  }
  if (startsWithNoCase(cmd, "remove ")) {
    String path = trimLine(cmd.substring(7));
    if (startsWithNoCase(path, "sd:") || startsWithNoCase(path, "sd/") || startsWithNoCase(path, "/sd/")) {
      out("SD file operations are disabled. Use USB mass storage from the host computer.");
      return;
    }
    out(flash_filesystem::remove(path) ? ("> removed file \"" + normalizePath(path) + "\"") : "Remove failed");
    return;
  }
  if (startsWithNoCase(cmd, "rename ")) {
    String rest = trimLine(cmd.substring(7));
    int sp = rest.indexOf(' ');
    if (sp < 0) {
      out("Usage: rename <fileA> <fileB>");
      return;
    }
    String a = trimLine(rest.substring(0, sp));
    String b = trimLine(rest.substring(sp + 1));
    if (startsWithNoCase(a, "sd:") || startsWithNoCase(a, "sd/") || startsWithNoCase(a, "/sd/") ||
        startsWithNoCase(b, "sd:") || startsWithNoCase(b, "sd/") || startsWithNoCase(b, "/sd/")) {
      out("SD file operations are disabled. Use USB mass storage from the host computer.");
      return;
    }
    out(flash_filesystem::rename(a, b) ? ("> renamed \"" + normalizePath(a) + "\" to \"" + normalizePath(b) + "\"") : "Rename failed");
    return;
  }
  if (startsWithNoCase(cmd, "write ")) {
    String rest = trimLine(cmd.substring(6));
    int sp = rest.indexOf(' ');
    if (sp < 0) {
      out("Usage: write <file> <content>");
      return;
    }
    String file = trimLine(rest.substring(0, sp));
    String content = rest.substring(sp + 1);
    if (startsWithNoCase(file, "sd:") || startsWithNoCase(file, "sd/") || startsWithNoCase(file, "/sd/")) {
      out("SD file operations are disabled. Use USB mass storage from the host computer.");
      return;
    }
    out(flash_filesystem::append(file, content) ? ("> wrote to file \"" + normalizePath(file) + "\"") : "Write failed");
    return;
  }
  if (startsWithNoCase(cmd, "stream ")) {
    String file = trimLine(cmd.substring(7));
    if (startsWithNoCase(file, "sd:") || startsWithNoCase(file, "sd/") || startsWithNoCase(file, "/sd/")) {
      out("SD file operations are disabled. Use USB mass storage from the host computer.");
      return;
    }
    out(flash_filesystem::streamOpen(file) ? ("> opened stream \"" + normalizePath(file) + "\"") : "Stream open failed");
    return;
  }
  if (startsWithNoCase(cmd, "close")) {
    flash_filesystem::streamClose();
    out("> closed stream");
    return;
  }
  if (startsWithNoCase(cmd, "read")) {
    if (!flash_filesystem::streaming()) {
      out("No stream");
      return;
    }
    if (!flash_filesystem::streamAvailable()) {
      out("> END");
      return;
    }
    char buf[1024];
    flash_filesystem::streamRead(buf, sizeof(buf));
    out(String(buf));
    return;
  }
  if (flash_filesystem::streaming()) {
    flash_filesystem::streamWrite((cmd + "\n").c_str(), cmd.length() + 1);
    out("> Written data to file");
    return;
  }

  out("Unknown command, type 'help'");
}
}

namespace serial_console {
void begin() {
  lineBuffer.reserve(256);
  diagnostics::info("CLI ready: type 'help'");
}

void parse(const char *input, PrintFunction printfunc, bool echo) {
  activePrint = printfunc;
  if (echo) out(String("# ") + input);
  executeCommand(String(input));
}

void update() {
  while (Serial.available() > 0) {
    char c = static_cast<char>(Serial.read());
    if (c == '\r') continue;
    if (c == '\n') {
      parse(lineBuffer.c_str(), serialOut, false);
      lineBuffer = "";
    } else if (lineBuffer.length() < 512) {
      lineBuffer += c;
    }
  }
}
}
