#include "file_storage.h"
#include "flash_filesystem.h"
#include "sd_interface.h"
#include "board_config.h"
#include "resource_store.h"
#include <SPIFFS.h>

namespace file_storage {

namespace {

bool isScriptFile(const String &name) {
  return name.endsWith(".txt") || name.endsWith(".duck");
}

bool isSdReference(const String &value) {
  String name = value;
  name.trim();
  name.toLowerCase();
  return name.startsWith("sd:") || name.startsWith("sd/") || name.startsWith("/sd/");
}

String normalizedRelativePath(const String &input) {
  String path = input;
  path.trim();
  path.replace('\\', '/');
  while (path.startsWith("/")) path.remove(0, 1);
  while (path.endsWith("/")) path.remove(path.length() - 1);
  return path;
}

bool safeRelativePath(const String &path) {
  if (!path.length() || path.indexOf(':') >= 0 || path.indexOf('\\') >= 0) return false;
  if (path.startsWith("/") || path.endsWith("/")) return false;
  if (path.indexOf("//") >= 0) return false;
  int start = 0;
  while (start < path.length()) {
    int slash = path.indexOf('/', start);
    String part = slash < 0 ? path.substring(start) : path.substring(start, slash);
    if (!part.length() || part == "." || part == "..") return false;
    start = slash < 0 ? path.length() : slash + 1;
  }
  return true;
}

String spiffsPath(const String &name) {
  String relative = normalizedRelativePath(name);
  if (!safeRelativePath(relative)) return "";
  return String("/") + relative;
}

String dirPrefix(const String &dirPath) {
  String d = dirPath;
  while (d.startsWith("/")) d.remove(0, 1);
  while (d.endsWith("/")) d.remove(d.length() - 1);
  return d;
}

String scriptRelPath(const String &dirPath, const String &entryName) {
  String rel = entryName;
  while (rel.startsWith("/")) rel.remove(0, 1);
  if (isScriptFile(rel) && rel.indexOf('/') < 0) {
    String prefix = dirPrefix(dirPath);
    if (prefix.length()) rel = prefix + "/" + rel;
  }
  return rel;
}

bool ensureSpiffsParents(const String &filePath) {
  if (!filePath.length() || filePath == "/") return true;
  int slash = filePath.lastIndexOf('/');
  if (slash <= 0) return true;
  String dir = filePath.substring(0, slash);
  if (SPIFFS.exists(dir)) return true;
  if (!ensureSpiffsParents(dir)) return false;
  return SPIFFS.mkdir(dir);
}

bool spiffsExistsPath(const String &path) {
  return path.length() && SPIFFS.exists(path);
}

}

bool begin() {
  bool ok = flash_filesystem::begin();
#if SD_ENABLED
  sd_interface::begin();
#endif
  return ok;
}

bool sdReady() {
#if SD_ENABLED
  return sd_interface::ready();
#else
  return false;
#endif
}

bool parseRef(const String &input, Ref &out) {
  String value = input;
  value.trim();
  if (!value.length() || isSdReference(value)) return false;
  String path = spiffsPath(value);
  if (!path.length()) return false;
  if (!isScriptFile(path) && path.indexOf('.') < 0) return false;
  out.volume = Volume::SPIFFS;
  out.path = path;
  out.display = path.substring(1);
  return true;
}

String toDisplay(const Ref &ref) {
  return ref.display;
}

bool exists(const Ref &ref) {
  return ref.volume == Volume::SPIFFS && spiffsExistsPath(ref.path);
}

bool resolveScriptForLoad(const String &name, Ref &out) {
  if (parseRef(name, out) && exists(out)) return true;
  if (name.indexOf(':') >= 0) return false;

  // The Library hides a leading numeric prefix when displaying script names:
  // advanced/01_variables.txt is shown as "variables.txt". Resolve that
  // visible label back to its real bundled path, including folder-qualified
  // labels such as "advanced/variables.txt".
  String bundledPath;
  if (resource_store::resolveBundledScriptAlias(name, bundledPath) &&
      parseRef(bundledPath, out) && exists(out)) {
    return true;
  }

  if (name.indexOf('/') >= 0) return false;
  static const char *DIRS[] = {
      "demos/", "windows/", "advanced/", "examples/", "scripts/", nullptr};
  for (int i = 0; DIRS[i]; ++i) {
    String tryName = String(DIRS[i]) + name;
    if (parseRef(tryName, out) && exists(out)) return true;
  }
  return false;
}

bool remove(const Ref &ref) {
  return ref.volume == Volume::SPIFFS && flash_filesystem::remove(ref.path);
}

String readFile(const Ref &ref) {
  if (ref.volume != Volume::SPIFFS) return "";
  return flash_filesystem::readFile(ref.path);
}

bool writeFile(const Ref &ref, const String &content) {
  if (ref.volume != Volume::SPIFFS || !ensureSpiffsParents(ref.path)) return false;
  File f = SPIFFS.open(ref.path, FILE_WRITE);
  if (!f) return false;
  size_t written = f.print(content);
  f.close();
  return written == content.length();
}

bool appendFile(const Ref &ref, const String &content) {
  if (ref.volume != Volume::SPIFFS) return false;
  return flash_filesystem::append(ref.path, content);
}

File openRead(const Ref &ref) {
  if (ref.volume != Volume::SPIFFS) return File();
  return SPIFFS.open(ref.path, FILE_READ);
}

bool resolveScript(const String &name, Ref &out) {
  // Use the same lookup rules as the Library and Script Editor. Autorun
  // settings are often entered as a short filename (for example,
  // "01_hello_windows.txt"), while the actual file lives in a SPIFFS
  // subdirectory such as /demos/ or /examples/.
  return resolveScriptForLoad(name, out);
}

String listSpiffsScriptsJson() {
  String json = "[";
  File root = SPIFFS.open("/");
  File file = root.openNextFile();
  bool first = true;
  while (file) {
    if (!file.isDirectory()) {
      String filename = String(file.name());
      if (filename.startsWith("/")) filename.remove(0, 1);
      if (isScriptFile(filename)) {
        if (!first) json += ",";
        first = false;
        json += "\"" + filename + "\"";
      }
    }
    file = root.openNextFile();
  }
  json += "]";
  return json;
}

static void appendSpiffsDir(const String &dirPath, String &json, bool &first) {
  File dir = SPIFFS.open(dirPath);
  if (!dir || !dir.isDirectory()) return;
  File entry = dir.openNextFile();
  while (entry) {
    String path = String(entry.name());
    String rel = scriptRelPath(dirPath, path);
    if (entry.isDirectory()) {
      appendSpiffsDir(path, json, first);
    } else if (isScriptFile(rel)) {
      if (!first) json += ",";
      first = false;
      json += "\"" + rel + "\"";
    }
    entry = dir.openNextFile();
  }
  dir.close();
}

String listAllScriptsJson() {
  String json = "[";
  bool first = true;
  File root = SPIFFS.open("/");
  if (root && root.isDirectory()) {
    File f = root.openNextFile();
    while (f) {
      String rel = String(f.name());
      if (rel.startsWith("/")) rel.remove(0, 1);
      if (!f.isDirectory() && isScriptFile(rel) && rel.indexOf('/') < 0) {
        if (!first) json += ",";
        first = false;
        json += "\"" + rel + "\"";
      }
      f = root.openNextFile();
    }
  }
  static const char *DIRS[] = {
      "/examples", "/demos", "/windows", "/advanced", "/scripts", nullptr};
  for (int i = 0; DIRS[i]; ++i) appendSpiffsDir(DIRS[i], json, first);
  json += "]";
  return json;
}

String infoJson() {
  String json = "{\"spiffs\":{\"total\":";
  json += String(flash_filesystem::size());
  json += ",\"used\":" + String(flash_filesystem::usedBytes());
  json += ",\"free\":" + String(flash_filesystem::freeBytes()) + "}";
  json += ",\"sd\":{\"present\":";
  json += sd_interface::detected() ? "true" : "false";
  json += ",\"enabled\":";
  json += sd_interface::enabled() ? "true" : "false";
  json += ",\"msc_ready\":";
  json += sdReady() ? "true" : "false";
  json += "}}";
  return json;
}

}
