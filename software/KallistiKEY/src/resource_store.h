#pragma once

#include <Arduino.h>

namespace resource_store {

// Installs the generated data/ bundle into internal SPIFFS on first boot or
// when its generated content changes. Does not write to the physical SD card.
bool installToSpiffs();

// Record a user deletion of a bundled script so it is not silently restored
// on every boot. A changed bundle version makes the updated example available
// again. Paths may be supplied with or without a leading slash.
bool markScriptDeleted(const String &relativePath);
bool isScriptDeleted(const String &relativePath);

}
