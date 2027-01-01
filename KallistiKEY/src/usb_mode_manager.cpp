#include "usb_mode_manager.h"
#include "usb_mass_storage.h"
#include "execution_history.h"
#include "diagnostics.h"
#include "sd_interface.h"

static bool hidOn = true;
static bool storageOn = false;

namespace usb_mode_manager {

void begin() {
  hidOn = true;
  storageOn = false;
  setHidStorage();
}

bool hidEnabled() { return hidOn; }
bool storageEnabled() { return storageOn; }

void setHid(bool on) { hidOn = on; }

void setStorage(bool on) {
  if (on && !sd_interface::ready()) {
    execution_history::warn("USB storage unavailable: SD interface is disabled or no card is mounted");
    return;
  }
  if (on && !usb_mass_storage::available()) {
    execution_history::warn("USB storage unavailable: MSC was not registered at boot");
    return;
  }
  if (on == storageOn) return;
  storageOn = on;
  usb_mass_storage::setMediaPresent(storageOn);
  if (storageOn) {
    if (usb_mass_storage::active()) execution_history::info("USB storage enabled");
    else execution_history::warn("USB storage failed (MSC not registered -- check SD card at boot)");
  } else {
    execution_history::info("USB storage disabled");
  }
}

void setOff() {
  setStorage(false);
  hidOn = false;
}

void setHidOnly() {
  setStorage(false);
  hidOn = true;
}

void setStorageOnly() {
  hidOn = false;
  setStorage(true);
}

void setHidStorage() {
  hidOn = true;
  setStorage(true);
}

bool applyFromString(const String &modes) {
  String m = modes;
  m.toUpperCase();
  if (m.indexOf("OFF") >= 0) { setOff(); return true; }
  bool wantHid = m.indexOf("HID") >= 0 || m.indexOf("KEYBOARD") >= 0;
  bool wantSt = m.indexOf("STORAGE") >= 0 || m.indexOf("MSC") >= 0 || m.indexOf("DISK") >= 0;
  if (!wantHid && !wantSt) wantHid = true;
  hidOn = wantHid;
  setStorage(wantSt);
  return true;
}

}
