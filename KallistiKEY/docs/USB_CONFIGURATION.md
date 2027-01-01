# KallistiKEY USB configuration (ESP32-S3 / Arduino-ESP32 3.x)

KallistiKEY uses the ESP32-S3 USB-OTG controller with Arduino TinyUSB to provide its composite USB HID keyboard and SD-backed USB mass-storage interface.

## Arduino IDE settings

Use these settings for the current 4 MB ESP32-S3 project configuration:

- **Board:** ESP32S3 Dev Module
- **Flash Size:** 4 MB
- **USB Mode:** USB-OTG (TinyUSB)
- **USB CDC On Boot:** Disabled
- **USB Firmware MSC On Boot:** Disabled; KallistiKEY registers its own SD-backed MSC interface
- **Partition Scheme:** Huge APP, subject to confirming that the installed board package's app and SPIFFS partition sizes suit the compiled firmware and resource bundle

The matching build macros are:

- `ARDUINO_USB_MODE=0`
- `ARDUINO_USB_CDC_ON_BOOT=0`
- `ARDUINO_USB_MSC_ON_BOOT=0`

Do not select **Hardware CDC and JTAG** for this firmware's TinyUSB HID/MSC composite device. The sketch contains compile-time checks for the USB mode and CDC-on-boot settings.

## Serial debugging

With USB-OTG TinyUSB selected and CDC On Boot disabled, `Serial` maps to UART0. Serial debug output therefore requires a UART0 connection or a USB-to-UART bridge; it is not provided as a CDC serial interface on the same native USB connection used for HID and MSC.

## Startup and reset diagnostics

The firmware initializes the Wi-Fi access point before starting TinyUSB. The `/status` endpoint reports the most recent reset reason. If it reports `BROWNOUT`, investigate the 5 V USB source, cable, 3.3 V regulator, power distribution, and local decoupling. Do not disable brownout detection to mask a supply problem.

USB-OTG and USB-Serial/JTAG share the ESP32-S3's native USB PHY. Select USB-OTG consistently and avoid changing USB controller ownership during runtime. The firmware registers its HID and MSC interfaces before starting the TinyUSB device stack.

## SD card ownership

The physical microSD card is reserved for USB mass storage. At startup, KallistiKEY initializes the SD interface and reads the card's sector geometry so it can register the custom MSC device. USB MSC callbacks transfer raw sectors using `SD.readRAW()` and `SD.writeRAW()`.

KallistiKEY does not use the SD filesystem for file-level operations. It does not list, open, read, create, write, import, export, run, rename, or delete SD files. This restriction applies whether MSC is currently exposed or hidden. The web Scripts and Library views, Script Editor, autorun, and terminal file commands operate on SPIFFS only. Terminal SD commands and SD-prefixed file paths are rejected with a message directing the user to USB mass storage.

Use the connected host computer to manage the SD card's files. Avoid accessing the same card through another device or interface while it is exposed over MSC. Hiding MSC does not enable firmware-side SD file management.

## Partition considerations

The Huge APP option allocates more flash to the application at the expense of filesystem space. Verify the exact partition layout provided by the installed ESP32 board package and ensure the compiled application and the resource bundle both fit. A local `partitions.csv` in the sketch directory can override the menu-selected partition table.
