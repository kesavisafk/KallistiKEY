#include "example_catalog.h"
#include "file_storage.h"
#include "flash_filesystem.h"
#include "resource_store.h"
#include <SPIFFS.h>

struct ExampleScript {
  const char *name;
  const char *body;
};

static const ExampleScript EXAMPLES[] = {
  {"examples/hello.txt",
   "REM KallistiKEY example — types Hello World in notepad (Windows)\n"
   "DEFAULTDELAY 100\n"
   "GUI r\n"
   "DELAY 500\n"
   "STRING notepad\n"
   "ENTER\n"
   "DELAY 500\n"
   "STRING Hello from KallistiKEY!\n"},
  {"examples/linux_shell.txt",
   "REM Open terminal on many Linux desktops\n"
   "DEFAULTDELAY 100\n"
   "GUI\n"
   "DELAY 300\n"
   "STRING terminal\n"
   "ENTER\n"
   "DELAY 500\n"
   "STRING echo KallistiKEY was here\n"
   "ENTER\n"},
  {"examples/attackmode_demo.txt",
   "REM Toggle USB modes (HID + storage)\n"
   "ATTACKMODE HID STORAGE\n"
   "DELAY 1000\n"
   "STRING storage and keyboard active\n"},
};

static void removeLegacyExamplesOnce() {
  const char *marker = "/.script_cleanup_v2";
  if (SPIFFS.exists(marker)) return;
  SPIFFS.remove("/examples/save_log.txt");
  SPIFFS.remove("/advanced/05_save_sd.txt");
  SPIFFS.remove("/windows/hacker_terminals_3_monitors.txt");
  SPIFFS.remove("/windows/open_dedsec_image.txt");
  File f = SPIFFS.open(marker, FILE_WRITE);
  if (f) { f.print("1"); f.close(); }
}

namespace example_catalog {

bool allExamplesOnDisk() {
  for (size_t i = 0; i < sizeof(EXAMPLES) / sizeof(EXAMPLES[0]); ++i) {
    if (resource_store::isScriptDeleted(String(EXAMPLES[i].name))) continue;
    file_storage::Ref ref;
    if (!file_storage::parseRef(String(EXAMPLES[i].name), ref)) return false;
    if (!file_storage::exists(ref)) return false;
  }
  return true;
}

void installIfNeeded() {
  removeLegacyExamplesOnce();
  for (size_t i = 0; i < sizeof(EXAMPLES) / sizeof(EXAMPLES[0]); ++i) {
    if (resource_store::isScriptDeleted(String(EXAMPLES[i].name))) continue;
    file_storage::Ref ref;
    if (!file_storage::parseRef(String(EXAMPLES[i].name), ref)) continue;
    if (!file_storage::exists(ref)) file_storage::writeFile(ref, String(EXAMPLES[i].body));
  }
  File f = SPIFFS.open("/examples/.installed", FILE_WRITE);
  if (f) { f.print("1"); f.close(); }
}

String listJson() {
  String j = "[";
  bool first = true;
  for (size_t i = 0; i < sizeof(EXAMPLES) / sizeof(EXAMPLES[0]); ++i) {
    if (resource_store::isScriptDeleted(String(EXAMPLES[i].name))) continue;
    if (!first) j += ",";
    first = false;
    j += "\"" + String(EXAMPLES[i].name) + "\"";
  }
  j += "]";
  return j;
}

String listSpiffsOnlyJson() {
  return file_storage::listAllScriptsJson(false);
}

String listCombinedJson() {
  String j = listJson();
  String spiffs = file_storage::listAllScriptsJson();
  if (spiffs.length() <= 2) return j;
  String inner = spiffs.substring(1, spiffs.length() - 1);
  if (!inner.length()) return j;
  if (j.length() <= 2) return spiffs;
  j.remove(j.length() - 1);
  j += ",";
  j += inner;
  j += "]";
  return j;
}

bool readFirmware(const String &name, String &out) {
  for (size_t i = 0; i < sizeof(EXAMPLES) / sizeof(EXAMPLES[0]); ++i) {
    if (name == EXAMPLES[i].name) {
      if (resource_store::isScriptDeleted(name)) return false;
      out = String(EXAMPLES[i].body);
      return true;
    }
  }
  return false;
}

bool readExample(const String &name, String &out) {
  if (readFirmware(name, out)) return true;
  file_storage::Ref ref;
  if (file_storage::parseRef(name, ref) && file_storage::exists(ref)) {
    out = file_storage::readFile(ref);
    return true;
  }
  return false;
}

}
