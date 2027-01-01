#include "sd_interface.h"
#include "board_config.h"
#include "diagnostics.h"

#if SD_ENABLED
#include <SPI.h>
#include <SD.h>

namespace {
bool mounted = false;
bool interfaceEnabled = true;
}

namespace sd_interface {

bool begin() {
  if (mounted) return true;
  SPI.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);
  if (!SD.begin(SD_CS, SPI, SD_SPI_FREQ_HZ)) {
    diagnostics::error("SD card initialization failed");
    return false;
  }
  mounted = SD.cardType() != CARD_NONE;
  if (mounted) diagnostics::info("SD card initialized for USB mass storage");
  else diagnostics::error("SD card not detected");
  return mounted;
}

bool ready() { return mounted && interfaceEnabled; }
bool detected() { return mounted; }
bool enabled() { return interfaceEnabled; }
void setEnabled(bool on) { interfaceEnabled = on; }

}

#else

namespace sd_interface {
bool begin() { return false; }
bool ready() { return false; }
bool detected() { return false; }
bool enabled() { return false; }
void setEnabled(bool) {}
}

#endif
