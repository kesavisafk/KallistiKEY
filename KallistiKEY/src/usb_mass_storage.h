#pragma once

namespace usb_mass_storage {

  bool registerOnly();
  bool available();

  void setMediaPresent(bool present);

  bool active();
}
