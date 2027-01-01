#pragma once

#include <Arduino.h>

namespace resource_store {

bool installToSpiffs();

bool markScriptDeleted(const String &relativePath);
bool isScriptDeleted(const String &relativePath);

// Resolve Library display names whose numeric filename prefix is hidden in the UI.
// Examples: "variables.txt" -> "advanced/01_variables.txt".
bool resolveBundledScriptAlias(const String &requestedName, String &relativePath);

}
