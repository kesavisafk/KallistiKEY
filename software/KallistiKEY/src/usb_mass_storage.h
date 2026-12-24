#pragma once

namespace usb_mass_storage {
  // Register the MSC USB interface and prepare the SD-backed disk image.
  // Call this ONCE from setup(), BEFORE USB.begin() runs (i.e. before
  // usb_hid_device::begin(), which calls USB.begin() internally). TinyUSB
  // finalizes the USB descriptor set the moment USB.begin() runs, so any
  // class not registered before that point never appears to the host --
  // this is why storage used to never show up: MSC.begin() was only being
  // called later, from attackmode, long after USB.begin() had already run.
  bool registerOnly();
  bool available();

  // Show/hide the virtual disk to the host without touching USB enumeration.
  // This is how attackmode now turns "storage" on/off at runtime.
  void setMediaPresent(bool present);

  bool active();
}
