#include "file_storage.h"
#include "flash_filesystem.h"
#include "sd_interface.h"
#include "board_config.h"
#include <SPIFFS.h>

namespace file_storage {

namespace {

bool isScriptFile(const String &name) {
  return name.endsWith(".txt") || name.endsWith(".duck");
}

String basenameOnly(const String &name) {
  String n = name;
  if (n.startsWith("sd:") || n.startsWith("SD:")) n = n.substring(3);
  if (n.startsWith("/sd/")) n = n.substring(4);
  if (n.startsWith("sd/")) n = n.substring(3);
  while (n.length() && n[0] == '/') n = n.substring(1);
  return n;
}

String spiffsPath(const String &name) {
  String n = basenameOnly(name);
  if (!n.length()) return "";
  return n[0] == '/' ? n : String("/") + n;
}

bool spiffsExistsPath(const String &path) {
  if (!path.length()) return false;
  if (SPIFFS.exists(path)) return true;
  if (path.startsWith("/")) return SPIFFS.exists(path.substring(1));
  return SPIFFS.exists(String("/") + path);
}

String dirPrefix(const String &dirPath) {
  String d = dirPath;
  if (d.startsWith("/")) d = d.substring(1);
  while (d.length() && d.endsWith("/")) d.remove(d.length() - 1);
  return d;
}

String scriptRelPath(const String &dirPath, const String &entryName) {
  String rel = entryName;
  if (rel.startsWith("/")) rel = rel.substring(1);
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

String sdPath(const String &name) {
  String n = basenameOnly(name);
  while (n.length() && n[0] == '/') n.remove(0, 1);
  if (!n.length()) return "";

  // A path containing a directory is explicit (e.g. sd:scripts/demo.txt).
  // Bare SD names are resolved to their existing location first: older cards
  // may have scripts in the root, while new uploads default to /scripts/.
  if (n.indexOf('/') >= 0) return String("/") + n;
  if (sd_interface::ready() && sd_interface::exists(String("/") + n)) {
    return String("/") + n;
  }
  return String("/scripts/") + n;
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
  String s = input;
  s.trim();
  if (!s.length()) return false;
  if (!isScriptFile(s) && s.indexOf('.') < 0) return false;

  if (s.startsWith("sd:") || s.startsWith("SD:")) {
    out.volume = Volume::SD;
    out.path = sdPath(s);
    out.display = "sd:" + basenameOnly(s);
    return out.path.length() > 0;
  }
  if (s.startsWith("/sd/") || s.startsWith("sd/")) {
    out.volume = Volume::SD;
    out.path = sdPath(s);
    out.display = "sd:" + basenameOnly(s);
    return out.path.length() > 0;
  }

  out.volume = Volume::SPIFFS;
  out.path = spiffsPath(s);
  out.display = basenameOnly(s);
  return out.path.length() > 0 && isScriptFile(s);
}

String toDisplay(const Ref &ref) {
  return ref.display;
}

bool exists(const Ref &ref) {
  if (ref.volume == Volume::SD) {
#if SD_ENABLED
    return sd_interface::ready() && sd_interface::exists(ref.path);
#else
    return false;
#endif
  }
  return spiffsExistsPath(ref.path);
}

bool resolveScriptForLoad(const String &name, Ref &out) {
  if (parseRef(name, out) && exists(out)) return true;
  if (name.indexOf(':') >= 0) return false;
  if (name.indexOf('/') >= 0) {
    String alt = name;
    if (alt.startsWith("/")) alt = alt.substring(1);
    if (parseRef(alt, out) && exists(out)) return true;
    return false;
  }
  static const char *DIRS[] = {
      "demos/", "windows/", "linux/", "macos/", "advanced/",
      "examples/", "scripts/", nullptr};
  for (int i = 0; DIRS[i]; ++i) {
    String tryName = String(DIRS[i]) + name;
    if (parseRef(tryName, out) && exists(out)) return true;
  }
  return false;
}

bool remove(const Ref &ref) {
  if (ref.volume == Volume::SD) {
#if SD_ENABLED
    return sd_interface::ready() && sd_interface::remove(ref.path);
#else
    return false;
#endif
  }
  return flash_filesystem::remove(ref.path);
}

String readFile(const Ref &ref) {
  if (ref.volume == Volume::SD) {
#if SD_ENABLED
    return sd_interface::readFile(ref.path);
#else
    return "";
#endif
  }
  if (spiffsExistsPath(ref.path)) return flash_filesystem::readFile(ref.path);
  String alt = ref.path.startsWith("/") ? ref.path.substring(1) : String("/") + ref.path;
  if (spiffsExistsPath(alt)) return flash_filesystem::readFile(alt);
  return "";
}

bool writeFile(const Ref &ref, const String &content) {
  if (ref.volume == Volume::SD) {
#if SD_ENABLED
    if (!sd_interface::ready()) return false;
    return sd_interface::writeFile(ref.path, content);
#else
    return false;
#endif
  }
  if (!ensureSpiffsParents(ref.path)) return false;
  File f = SPIFFS.open(ref.path, FILE_WRITE);
  if (!f) {
    String alt = ref.path.startsWith("/") ? ref.path.substring(1) : String("/") + ref.path;
    if (!ensureSpiffsParents(alt)) return false;
    f = SPIFFS.open(alt, FILE_WRITE);
  }
  if (!f) return false;
  size_t n = f.print(content);
  f.close();
  return n == content.length();
}

bool appendFile(const Ref &ref, const String &content) {
  if (ref.volume == Volume::SD) {
#if SD_ENABLED
    if (!sd_interface::ready()) return false;
    return sd_interface::appendFile(ref.path, content);
#else
    return false;
#endif
  }
  return flash_filesystem::append(ref.path, content);
}

File openRead(const Ref &ref) {
  if (ref.volume == Volume::SD) {
#if SD_ENABLED
    if (!sd_interface::ready()) return File();
    return sd_interface::openRead(ref.path);
#else
    return File();
#endif
  }
  return SPIFFS.open(ref.path, FILE_READ);
}

bool resolveScript(const String &name, Ref &out) {
  if (!parseRef(name, out)) return false;
  if (exists(out)) return true;

  if (out.volume == Volume::SPIFFS) {
    Ref alt;
    alt.volume = Volume::SD;
    alt.path = sdPath(name);
    alt.display = "sd:" + basenameOnly(name);
    if (sdReady() && exists(alt)) {
      out = alt;
      return true;
    }
  } else {
    Ref alt;
    alt.volume = Volume::SPIFFS;
    alt.path = spiffsPath(name);
    alt.display = basenameOnly(name);
    if (exists(alt)) {
      out = alt;
      return true;
    }
  }
  return false;
}

String listSpiffsScriptsJson() {
  String json = "[";
  File root = SPIFFS.open("/");
  File file = root.openNextFile();
  bool first = true;
  while (file) {
    if (!file.isDirectory()) {
      String filename = String(file.name());
      if (filename.startsWith("/")) filename = filename.substring(1);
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

void appendSpiffsDir(const String &dirPath, String &json, bool &first) {
  File dir = SPIFFS.open(dirPath);
  if (!dir || !dir.isDirectory()) return;
  File entry = dir.openNextFile();
  while (entry) {
    String path = String(entry.name());
    String rel = scriptRelPath(dirPath, path);

    if (isScriptFile(rel)) {
      if (!first) json += ",";
      first = false;
      json += "\"" + rel + "\"";
    } else if (entry.isDirectory()) {
      appendSpiffsDir(path, json, first);
    } else {
      File probe = SPIFFS.open(path);
      if (probe && probe.isDirectory()) {
        probe.close();
        appendSpiffsDir(path, json, first);
      } else if (probe) {
        probe.close();
      }
    }
    entry = dir.openNextFile();
  }
}

String listAllScriptsJson(bool includeSd) {
  String json = "[";
  bool first = true;
  File root = SPIFFS.open("/");
  if (root && root.isDirectory()) {
    File f = root.openNextFile();
    while (f) {
      String rel = String(f.name());
      if (rel.startsWith("/")) rel = rel.substring(1);
      if (!f.isDirectory() && isScriptFile(rel) && rel.indexOf('/') < 0) {
        if (!first) json += ",";
        first = false;
        json += "\"" + rel + "\"";
      }
      f = root.openNextFile();
    }
  }
  static const char *DIRS[] = {
      "/examples", "/demos", "/windows", "/linux",
      "/macos", "/advanced", "/scripts", nullptr};
  for (int i = 0; DIRS[i]; ++i) {
    appendSpiffsDir(DIRS[i], json, first);
  }

#if SD_ENABLED
  if (includeSd && sd_interface::ready()) {
    String sdList = sd_interface::listScriptsJson();
    if (sdList.length() > 2) {
      String inner = sdList.substring(1, sdList.length() - 1);
      if (inner.length()) {
        if (!first) json += ",";
        json += inner;
      }
    }
  }
#endif

  json += "]";
  return json;
}

String infoJson() {
  String j = "{";
  j += "\"spiffs\":{\"total\":" + String(flash_filesystem::size());
  j += ",\"used\":" + String(flash_filesystem::usedBytes());
  j += ",\"free\":" + String(flash_filesystem::freeBytes()) + "}";
  j += ",\"sd\":{\"ready\":";
  j += sdReady() ? "true" : "false";
#if SD_ENABLED
  if (sdReady()) {
    j += ",\"total\":" + String(sd_interface::totalBytes());
    j += ",\"used\":" + String(sd_interface::usedBytes());
    j += ",\"free\":" + String(sd_interface::freeBytes());
  }
#endif
  j += "}}";
  return j;
}

bool copyToSpiffs(const Ref &fromSd, const String &spiffsName) {
#if !SD_ENABLED
  (void)fromSd;
  (void)spiffsName;
  return false;
#else
  if (fromSd.volume != Volume::SD || !sd_interface::ready()) return false;
  String content = sd_interface::readFile(fromSd.path);
  Ref dest;
  dest.volume = Volume::SPIFFS;
  dest.path = spiffsPath(spiffsName);
  dest.display = basenameOnly(spiffsName);
  return writeFile(dest, content);
#endif
}

bool copyToSd(const String &spiffsName, const Ref &toSd) {
#if !SD_ENABLED
  (void)spiffsName;
  (void)toSd;
  return false;
#else
  if (toSd.volume != Volume::SD || !sd_interface::ready()) return false;
  String content = flash_filesystem::readFile(spiffsPath(spiffsName));
  return sd_interface::writeFile(toSd.path, content);
#endif
}

}
