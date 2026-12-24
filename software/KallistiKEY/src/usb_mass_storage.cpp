#include "usb_mass_storage.h"
#include "board_config.h"
#include "diagnostics.h"

#if SD_ENABLED && defined(CONFIG_TINYUSB_MSC_ENABLED) && CONFIG_TINYUSB_MSC_ENABLED

#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#include "USB.h"
#include "USBMSC.h"

static USBMSC MSC;
static bool mscRegistered = false;
static bool mediaOn = false;
static uint32_t cardSectors = 0;
static uint32_t cardSectorSize = 512;

// USB host accesses the real SD card through raw sector operations.
// Do not use SD filesystem APIs while mediaOn is true: the host and
// firmware must not access the same filesystem at the same time.
static int32_t onRead(uint32_t lba, uint32_t offset, void *buffer, uint32_t bufsize) {
  (void)offset;
  if (!SD.cardType() || cardSectorSize == 0 || (bufsize % cardSectorSize) != 0) return -1;
  uint32_t sectors = bufsize / cardSectorSize;
  if (lba >= cardSectors || sectors > cardSectors - lba) return -1;
  uint8_t *dst = static_cast<uint8_t *>(buffer);
  for (uint32_t i = 0; i < sectors; ++i) {
    if (!SD.readRAW(dst + (i * cardSectorSize), lba + i)) return -1;
  }
  return static_cast<int32_t>(bufsize);
}

static int32_t onWrite(uint32_t lba, uint32_t offset, uint8_t *buffer, uint32_t bufsize) {
  (void)offset;
  if (!SD.cardType() || cardSectorSize == 0 || (bufsize % cardSectorSize) != 0) return -1;
  uint32_t sectors = bufsize / cardSectorSize;
  if (lba >= cardSectors || sectors > cardSectors - lba) return -1;
  for (uint32_t i = 0; i < sectors; ++i) {
    if (!SD.writeRAW(buffer + (i * cardSectorSize), lba + i)) return -1;
  }
  return static_cast<int32_t>(bufsize);
}

static bool onStartStop(uint8_t power_condition, bool start, bool load_eject) {
  (void)power_condition;
  (void)start;
  (void)load_eject;
  // The raw SD card is always present while registered. Avoid remounting
  // it here because USB host operations bypass the Arduino filesystem.
  return true;
}

namespace usb_mass_storage {

bool registerOnly() {
  if (mscRegistered) return true;
  if (!SD.cardType()) {
    diagnostics::error("MSC: no SD card detected; call registerOnly() after file_storage::begin() mounts SD");
    return false;
  }

  cardSectorSize = SD.sectorSize();
  cardSectors = SD.numSectors();
  if (cardSectorSize != 512 || cardSectors == 0) {
    diagnostics::error("MSC: SD reported invalid sector geometry");
    return false;
  }

  MSC.vendorID("Kallist");
  MSC.productID("KEY SD");
  MSC.productRevision("1.0");
  MSC.onRead(onRead);
  MSC.onWrite(onWrite);
  MSC.onStartStop(onStartStop);
  MSC.mediaPresent(false); // registered before USB.begin; enable via ATTACKMODE STORAGE
  if (!MSC.begin(cardSectors, cardSectorSize)) {
    diagnostics::error("MSC begin failed");
    return false;
  }

  mscRegistered = true;
  diagnostics::info("USB MSC registered: physical SD card (" + String(cardSectors) + " sectors, " + String(cardSectorSize) + " bytes/sector)");
  diagnostics::warn("When USB STORAGE is enabled, do not access SD files from firmware/scripts concurrently");
  return true;
}

void setMediaPresent(bool present) {
  if (!mscRegistered) {
    diagnostics::warn("MSC: can't toggle storage, interface was never registered (no SD card at boot?)");
    return;
  }
  mediaOn = present;
  MSC.mediaPresent(present);
  diagnostics::info(present ? "Physical SD card exposed over USB MSC" : "USB MSC media hidden");
}

bool active() { return mscRegistered && mediaOn; }
bool available() { return mscRegistered; }

}

#else

namespace usb_mass_storage {

bool registerOnly() {
#if SD_ENABLED
  diagnostics::warn("USB MSC disabled -- enable TinyUSB MSC in board menu (Tools > USB Mode)");
#else
  diagnostics::warn("USB MSC not available (SD disabled)");
#endif
  return false;
}

void setMediaPresent(bool) {}
bool active() { return false; }
bool available() { return false; }

}

#endif
