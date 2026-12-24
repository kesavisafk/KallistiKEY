#include "diagnostics.h"
#include "board_config.h"

namespace diagnostics {

void begin() {
  Serial.begin(DEBUG_SERIAL_BAUD);
  delay(200);
}

void info(const String &msg) {
  Serial.println("[I] " + msg);
}

void warn(const String &msg) {
  Serial.println("[W] " + msg);
}

void error(const String &msg) {
  Serial.println("[E] " + msg);
}

}
