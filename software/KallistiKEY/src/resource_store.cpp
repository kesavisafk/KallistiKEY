#include "resource_store.h"

#include <Arduino.h>
#include <FS.h>
#include <SPIFFS.h>
#include <pgmspace.h>
#include <stdio.h>
#include <string.h>

#include "diagnostics.h"
#include "bundled_resources.h"

namespace resource_store {
namespace {

const char kVersionPath[] = "/.bundled_data_version";

bool isScriptAsset(const bundled::Asset &asset) {
  const char *dot = strrchr(asset.path, '.');
  return dot && (strcmp(dot, ".txt") == 0 || strcmp(dot, ".duck") == 0);
}

String assetPath(const bundled::Asset &asset) {
  return String("/") + asset.path;
}

// The Linux/macOS demo folders are no longer shipped in the bundle because
// the current Library UI intentionally hides those categories. Remove only
// the original, unmodified bundled copies from existing SPIFFS installs.
// User-edited files at the same paths are preserved.
struct RetiredAssetFingerprint {
  const char *path;
  size_t length;
  uint32_t fnv1a;
};

static const RetiredAssetFingerprint kRetiredAssets[] = {
    {"linux/01_terminal.txt", 160, 0xF230F59B},
    {"linux/02_nano_editor.txt", 215, 0x8370993D},
    {"linux/03_firefox.txt", 88, 0x5A3CFB91},
    {"linux/04_tmux_new.txt", 130, 0xBC9806CD},
    {"macos/01_terminal.txt", 138, 0x55E1938B},
    {"macos/02_safari.txt", 87, 0xF47B835B},
    {"macos/03_lock_screen.txt", 77, 0x01B1FC50},
    {"macos/04_textedit.txt", 123, 0xB1CB866F},
};

bool matchesRetiredAsset(const String &path, size_t expectedLength,
                         uint32_t expectedHash) {
  File file = SPIFFS.open(path, FILE_READ);
  if (!file) return false;
  if (file.size() != expectedLength) {
    file.close();
    return false;
  }

  uint32_t hash = 2166136261u;
  while (file.available()) {
    hash ^= static_cast<uint8_t>(file.read());
    hash *= 16777619u;
  }
  file.close();
  return hash == expectedHash;
}

void removeRetiredBundledAssets() {
  for (size_t i = 0; i < sizeof(kRetiredAssets) / sizeof(kRetiredAssets[0]); ++i) {
    const RetiredAssetFingerprint &asset = kRetiredAssets[i];
    const String path = String("/") + asset.path;
    if (!SPIFFS.exists(path)) continue;
    if (matchesRetiredAsset(path, asset.length, asset.fnv1a) && SPIFFS.remove(path)) {
      diagnostics::info(String("Removed retired bundled example: ") + path);
    }
  }
}

String normalizedRelativePath(const String &input) {
  String path = input;
  while (path.startsWith("/")) path.remove(0, 1);
  return path;
}

String deletionMarkerPath(const String &relativePath) {
  // FNV-1a keeps the marker filename short enough for SPIFFS path limits.
  const String path = normalizedRelativePath(relativePath);
  uint32_t hash = 2166136261u;
  for (size_t i = 0; i < path.length(); ++i) {
    hash ^= static_cast<uint8_t>(path[i]);
    hash *= 16777619u;
  }
  char suffix[9];
  snprintf(suffix, sizeof(suffix), "%08lX", static_cast<unsigned long>(hash));
  return String("/.deleted_") + suffix;
}

bool ensureParentDirectories(const String &filePath) {
  const int slash = filePath.lastIndexOf('/');
  if (slash <= 0) return true;
  const String directory = filePath.substring(0, slash);
  if (SPIFFS.exists(directory)) return true;
  if (!ensureParentDirectories(directory)) return false;
  return SPIFFS.mkdir(directory);
}

bool existingSize(const String &path, size_t &size) {
  File file = SPIFFS.open(path, FILE_READ);
  if (!file) return false;
  size = file.size();
  file.close();
  return true;
}

bool writeAsset(const bundled::Asset &asset) {
  const String path = assetPath(asset);
  if (!ensureParentDirectories(path)) {
    diagnostics::error(String("Could not create SPIFFS directory for ") + path);
    return false;
  }

  File file = SPIFFS.open(path, FILE_WRITE);
  if (!file) {
    diagnostics::error(String("Could not open bundled SPIFFS file ") + path);
    return false;
  }

  uint8_t buffer[512];
  size_t offset = 0;
  while (offset < asset.length) {
    size_t count = asset.length - offset;
    if (count > sizeof(buffer)) count = sizeof(buffer);
    memcpy_P(buffer, asset.bytes + offset, count);
    if (file.write(buffer, count) != count) {
      file.close();
      SPIFFS.remove(path);
      diagnostics::error(String("Short write while installing ") + path);
      return false;
    }
    offset += count;
  }
  file.close();

  size_t writtenSize = 0;
  if (!existingSize(path, writtenSize) || writtenSize != asset.length) {
    SPIFFS.remove(path);
    diagnostics::error(String("Bundled SPIFFS file failed size check: ") + path);
    return false;
  }
  return true;
}

String installedVersion() {
  File file = SPIFFS.open(kVersionPath, FILE_READ);
  if (!file) return "";
  String version = file.readString();
  file.close();
  version.trim();
  return version;
}

bool writeVersionMarker() {
  File file = SPIFFS.open(kVersionPath, FILE_WRITE);
  if (!file) return false;
  const size_t written = file.print(bundled::kDataVersion);
  file.close();
  return written == strlen(bundled::kDataVersion);
}

bool scriptDeletedForCurrentBundle(const String &relativePath) {
  const String markerPath = deletionMarkerPath(relativePath);
  File marker = SPIFFS.open(markerPath, FILE_READ);
  if (!marker) return false;
  String version = marker.readString();
  marker.close();
  version.trim();
  if (version == String(bundled::kDataVersion)) return true;

  // Firmware data changed since the deletion. Retire the stale marker so the
  // refreshed bundled script can be installed again.
  SPIFFS.remove(markerPath);
  return false;
}

}  // namespace

bool markScriptDeleted(const String &relativePath) {
  const String path = normalizedRelativePath(relativePath);
  if (!path.endsWith(".txt") && !path.endsWith(".duck")) return false;
  const String markerPath = deletionMarkerPath(path);
  File marker = SPIFFS.open(markerPath, FILE_WRITE);
  if (!marker) return false;
  const size_t written = marker.print(bundled::kDataVersion);
  marker.close();
  return written == strlen(bundled::kDataVersion);
}

bool isScriptDeleted(const String &relativePath) {
  const String path = normalizedRelativePath(relativePath);
  if (!path.endsWith(".txt") && !path.endsWith(".duck")) return false;
  return scriptDeletedForCurrentBundle(path);
}

bool installToSpiffs() {
  const size_t total = SPIFFS.totalBytes();
  if (total == 0) {
    diagnostics::error("Cannot install bundled data: SPIFFS is not mounted");
    return false;
  }

  const bool refreshBundle = installedVersion() != String(bundled::kDataVersion);
  size_t requiredBytes = 0;
  size_t reclaimableBytes = 0;

  for (size_t i = 0; i < bundled::kAssetCount; ++i) {
    const bundled::Asset &asset = bundled::kAssets[i];
    const String path = assetPath(asset);
    size_t oldSize = 0;
    const bool exists = existingSize(path, oldSize);
    const bool script = isScriptAsset(asset);
    if (script && isScriptDeleted(asset.path)) continue;
    const bool needsWrite = script
        ? (!exists || refreshBundle)
        : (!exists || refreshBundle || oldSize != asset.length);
    if (!needsWrite) continue;
    requiredBytes += asset.length;
    if (exists) reclaimableBytes += oldSize;
  }

  const size_t freeBytes = total - SPIFFS.usedBytes();
  const size_t availableBytes = freeBytes + reclaimableBytes;
  const size_t marginBytes = 8192 + requiredBytes / 20;
  if (requiredBytes && requiredBytes + marginBytes > availableBytes) {
    diagnostics::error("Not enough SPIFFS space for bundled web UI and scripts; choose a larger SPIFFS partition");
    return false;
  }

  if (requiredBytes) diagnostics::info("Installing bundled web UI and scripts into internal SPIFFS...");
  for (size_t i = 0; i < bundled::kAssetCount; ++i) {
    const bundled::Asset &asset = bundled::kAssets[i];
    const String path = assetPath(asset);
    size_t oldSize = 0;
    const bool exists = existingSize(path, oldSize);
    const bool script = isScriptAsset(asset);
    if (script && isScriptDeleted(asset.path)) continue;
    const bool needsWrite = script
        ? (!exists || refreshBundle)
        : (!exists || refreshBundle || oldSize != asset.length);
    if (needsWrite && !writeAsset(asset)) return false;
  }

  if (refreshBundle) removeRetiredBundledAssets();

  if (refreshBundle && !writeVersionMarker()) {
    diagnostics::error("Bundled files were installed but version marker could not be saved");
    return false;
  }
  const bool criticalAssetsPresent = SPIFFS.exists("/kallistikey-mark.png") &&
      SPIFFS.exists("/three.min.js.gz") &&
      SPIFFS.exists("/kallisti_model.js.gz") &&
      SPIFFS.exists("/viewer.js.gz");
  if (!criticalAssetsPresent) {
    diagnostics::error("Bundled asset verification failed: logo or 3D viewer file is missing from SPIFFS");
    return false;
  }
  if (requiredBytes) diagnostics::info("Bundled web UI and scripts are ready in internal SPIFFS");
  else diagnostics::info("Bundled web UI and scripts are already current in internal SPIFFS");
  diagnostics::info(String("Internal SPIFFS used/free bytes: ") +
              String((unsigned long)SPIFFS.usedBytes()) + "/" +
              String((unsigned long)(SPIFFS.totalBytes() - SPIFFS.usedBytes())));
  diagnostics::info("Critical asset check passed: logo, Three.js, model, viewer");
  return true;
}

}  // namespace embedded_data
