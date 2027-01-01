#pragma once

#include <Arduino.h>

namespace hid_keymap {
  bool isModifierName(const String &token, uint8_t &modMask);
  bool tokenToHid(const String &token, uint8_t &hidCode);
  void pressLineTokens(const String &line);
}
