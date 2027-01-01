#pragma once
#include <Arduino.h>

namespace script_variables {
  void clear();
  bool set(const String &name, const String &value);
  bool get(const String &name, String &out);
  String expand(const String &input);
  bool truthy(const String &name);
}
