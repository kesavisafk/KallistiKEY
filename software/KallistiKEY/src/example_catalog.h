#pragma once
#include <Arduino.h>

namespace example_catalog {
  void installIfNeeded();
  String listJson();
  String listSpiffsOnlyJson();
  String listCombinedJson();
  bool readFirmware(const String &name, String &out);
  bool readExample(const String &name, String &out);
}
