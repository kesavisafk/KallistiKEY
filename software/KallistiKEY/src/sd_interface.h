#pragma once

#include <Arduino.h>

namespace sd_interface {
  bool begin();
  bool ready();
  bool detected();
  bool enabled();
  void setEnabled(bool on);
}
