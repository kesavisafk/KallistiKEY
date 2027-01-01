#include "hid_keymap.h"
#include "usb_hid_device.h"
#include "keyboard_layout.h"
#include "locale/usb_hid_keys.h"

namespace hid_keymap {

bool isModifierName(const String &token, uint8_t &modMask) {
  String up = token;
  up.toUpperCase();
  if (up == "CTRL" || up == "CONTROL") { modMask = KEY_MOD_LCTRL; return true; }
  if (up == "SHIFT") { modMask = KEY_MOD_LSHIFT; return true; }
  if (up == "ALT") { modMask = KEY_MOD_LALT; return true; }
  if (up == "GUI" || up == "WINDOWS" || up == "WIN" || up == "CMD" || up == "COMMAND") {
    modMask = KEY_MOD_LMETA;
    return true;
  }
  if (up == "RIGHTCTRL" || up == "RCTRL") { modMask = KEY_MOD_RCTRL; return true; }
  if (up == "RIGHTSHIFT" || up == "RSHIFT") { modMask = KEY_MOD_RSHIFT; return true; }
  if (up == "RIGHTALT" || up == "RALT") { modMask = KEY_MOD_RALT; return true; }
  if (up == "RIGHTGUI" || up == "RIGHTWINDOWS") { modMask = KEY_MOD_RMETA; return true; }
  return false;
}

bool tokenToHid(const String &token, uint8_t &hidCode) {
  return usb_hid_device::keyNameToHid(token, hidCode);
}

void pressLineTokens(const String &line) {
  uint8_t modifiers = 0;
  uint8_t keys[6] = {};
  uint8_t keyCount = 0;

  int i = 0;
  const int n = line.length();
  while (i < n) {
    while (i < n && line[i] == ' ') ++i;
    if (i >= n) break;
    int j = i;
    while (j < n && line[j] != ' ') ++j;
    String tok = line.substring(i, j);
    i = j;

    uint8_t mod = 0;
    if (isModifierName(tok, mod)) {
      modifiers |= mod;
      continue;
    }
    uint8_t key = 0;
    if (tokenToHid(tok, key)) {
      if (keyCount < 6) keys[keyCount++] = key;
      continue;
    }
    if (modifiers || keyCount) {
      usb_hid_device::pressReport(modifiers, keys, keyCount);
      usb_hid_device::releaseAll();
      modifiers = 0;
      keyCount = 0;
    }
    keyboard_layout::write(tok);
  }

  if (modifiers || keyCount) {
    usb_hid_device::pressReport(modifiers, keys, keyCount);
    usb_hid_device::releaseAll();
  }
}

}
