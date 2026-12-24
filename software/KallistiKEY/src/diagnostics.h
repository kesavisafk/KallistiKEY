#pragma once
#include <Arduino.h>

namespace diagnostics {
  void begin();
  void info(const String &msg);
  void warn(const String &msg);
  void error(const String &msg);
}
