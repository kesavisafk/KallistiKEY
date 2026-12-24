#include <Arduino.h>
#include <WiFi.h>
#include <esp_system.h>

// KallistiKEY uses TinyUSB composite HID + MSC interfaces. On ESP32-S3,
// build this project in USB-OTG (TinyUSB) mode, not Hardware CDC/JTAG.
// USB-OTG and USB-Serial/JTAG share the native USB PHY on this chip.
#if !defined(ARDUINO_USB_MODE)
  #error "KallistiKEY requires ESP32-S3 USB-OTG (TinyUSB) mode."
#elif ARDUINO_USB_MODE != 0
  #error "Wrong USB Mode: select Tools > USB Mode > USB-OTG (TinyUSB)."
#endif

#if defined(ARDUINO_USB_CDC_ON_BOOT) && ARDUINO_USB_CDC_ON_BOOT != 0
  #error "For ESP32-S3 TinyUSB HID/MSC, set Tools > USB CDC On Boot > Disabled."
#endif

static const char *resetReasonName(esp_reset_reason_t reason) {
  switch (reason) {
    case ESP_RST_POWERON: return "POWERON";
    case ESP_RST_EXT: return "EXTERNAL";
    case ESP_RST_SW: return "SOFTWARE";
    case ESP_RST_PANIC: return "PANIC";
    case ESP_RST_INT_WDT: return "INT_WATCHDOG";
    case ESP_RST_TASK_WDT: return "TASK_WATCHDOG";
    case ESP_RST_WDT: return "WATCHDOG";
    case ESP_RST_DEEPSLEEP: return "DEEPSLEEP";
    case ESP_RST_BROWNOUT: return "BROWNOUT";
    case ESP_RST_SDIO: return "SDIO";
    default: return "OTHER";
  }
}

#include "src/board_config.h"
#include "src/diagnostics.h"
#include "src/file_storage.h"
#include "src/device_settings.h"
#include "src/control_server.h"
#include "src/payload_engine.h"
#include "src/command_dispatch.h"
#include "src/serial_console.h"
#include "src/usb_hid_device.h"
#include "src/keyboard_layout.h"
#include "src/status_indicator.h"
#include "src/usb_mode_manager.h"
#include "src/example_catalog.h"
#include "src/resource_store.h"
#include "src/usb_mass_storage.h"

static void applyIdleLedColor() {
  if (device_settings::getDisableLed()) {
    status_indicator::setColor(0, 0, 0);
    return;
  }
  uint32_t color = device_settings::getLedColor();
  status_indicator::setColor((color >> 16) & 0xFF, (color >> 8) & 0xFF, color & 0xFF);
}

void setup() {
  diagnostics::begin();
  diagnostics::info("Booting KallistiKEY...");
  diagnostics::info(String("Reset reason: ") + resetReasonName(esp_reset_reason()));

  status_indicator::begin();
  status_indicator::setColor(40, 0, 0);
  delay(120);
  status_indicator::setColor(0, 40, 0);
  delay(120);
  status_indicator::setColor(0, 0, 40);

  // Mount storage and load settings before starting either USB or Wi-Fi.
  file_storage::begin();
  if (!resource_store::installToSpiffs()) {
    diagnostics::error("Bundled data install failed; check the SPIFFS partition size");
  }
  device_settings::load();

  // Register every TinyUSB interface before USB.begin(). The SD-backed MSC
  // interface must exist before the USB device descriptor set is finalized.
  usb_mass_storage::registerOnly();
  keyboard_layout::begin();
  usb_mode_manager::begin();

  example_catalog::installIfNeeded();
  applyIdleLedColor();
  serial_console::begin();

  // Start the AP and HTTP server before exposing the USB device to the host.
  // This lets the Wi-Fi radio finish its initial bring-up before the host sees
  // the composite HID+MSC device, avoiding an apparent second enumeration
  // caused by a reset during the initial AP startup/power transient.
  control_server::begin();
  delay(300);

  // Starts TinyUSB exactly once, after HID and MSC interfaces are registered
  // and after the Wi-Fi AP has started.
  usb_hid_device::begin();

  if (device_settings::autorunEnabled()) {
    String s = device_settings::getAutorun();
    if (s.length()) {
      uint32_t delayMs = device_settings::pickAutorunDelayMs();
      if (delayMs == 0) delayMs = device_settings::getStealthMode() ? 8000 : 3000;
      diagnostics::info("Autorun in " + String(delayMs) + "ms: " + s);
      delay(delayMs);
      payload_engine::run(s);
    }
  }
}

void loop() {
  payload_engine::update();
  command_dispatch::update();
  serial_console::update();
  delay(1);
}
