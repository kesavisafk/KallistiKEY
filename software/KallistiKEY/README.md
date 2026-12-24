# KallistiKEY Firmware

KallistiKEY is an ESP32-S3 firmware implementation for a USB HID and removable-storage device. It combines a Wi-Fi access point, a browser-based control panel, microSD-backed USB mass storage, internal SPIFFS resources, and a script interpreter.

> **Attribution:** KallistiKEY is a modified derivative of [CiferTech/EvilDuck](https://github.com/cifertech/EvilDuck). It also includes keyboard-layout material based on [SpacehuhnTech/WiFiDuck](https://github.com/SpacehuhnTech/WiFiDuck) and the bundled [three.js](https://threejs.org/) library.

## Project layout

```text
KallistiKEY/
├── KallistiKEY.ino          # Arduino sketch entry point
├── README.md                # Firmware-only documentation
├── src/                     # Firmware modules and headers
│   ├── board_config.h       # Board and peripheral configuration
│   ├── payload_engine.*     # Script execution engine
│   ├── command_dispatch.*   # HID command processing
│   ├── usb_*.{cpp,h}        # USB HID, mode management, and MSC
│   ├── file_storage.*       # SPIFFS/SD storage abstraction
│   ├── control_server.*     # Wi-Fi AP and HTTP/WebSocket server
│   ├── resource_store.*     # Embedded-resource installation
│   ├── bundled_resources.h  # Generated resource bundle; do not edit manually
│   └── locale/              # Keyboard-layout tables
├── data/                    # Canonical web assets and bundled examples
├── docs/                    # Device, payload, security, and USB guides
└── tools/                   # Resource generator and developer utilities
```

## Build with Arduino IDE

1. Open `KallistiKEY.ino` from this folder. Keep the sketch folder named `KallistiKEY` so it matches the `.ino` filename.
2. Select **ESP32S3 Dev Module**, **USB-OTG (TinyUSB)**, **USB CDC On Boot: Disabled**, and **USB Firmware MSC On Boot: Disabled**. KallistiKEY registers its own SD-backed MSC interface.
3. Select **Huge APP** for the current 4 MB ESP32-S3 project configuration, then confirm that the application and SPIFFS sizes shown by your installed ESP32 board package are suitable. See [`docs/USB_CONFIGURATION.md`](docs/USB_CONFIGURATION.md) and [`docs/DEVICE_MODEL_ASSETS.md`](docs/DEVICE_MODEL_ASSETS.md).
4. After changing anything under `data/`, regenerate the embedded bundle before compiling:

   ```sh
   python tools/build_resource_bundle.py
   ```

   This regenerates `src/bundled_resources.h`.

The Arduino build compiles the sketch entry point and the firmware modules under `src/`.

## Runtime storage

- `data/` is the canonical source tree for web assets and bundled examples.
- `src/bundled_resources.h` is generated from every regular file under `data/`.
- On first boot or after a bundle update, the firmware installs the bundled files into internal SPIFFS.
- The physical microSD card is separate and is used for user files and optional USB MSC exposure.
- The bundle generator enforces the SPIFFS relative-path length limit documented in [`docs/DEVICE_MODEL_ASSETS.md`](docs/DEVICE_MODEL_ASSETS.md).

## Web control panel

The local access-point interface provides:

- **Dashboard:** device and connection status, plus the 3D device viewer.
- **Scripts:** root-level script management, including upload, edit, save, run, and delete operations.
- **Library:** bundled example payloads organized by category.
- **Settings:** access-point, autorun, and device-interface settings supported by the firmware.
- **Logs:** execution and activity history.
- **Terminal:** browser-based command interface.

Available actions depend on the current storage state, USB mode, and firmware configuration. The physical SD card remains separate from bundled SPIFFS resources.

## Keyboard layouts

The firmware includes keyboard-layout tables under `src/locale/`. The optional `tools/update_keyboard_layouts.ps1` utility downloads additional layout headers from [SpacehuhnTech/WiFiDuck](https://github.com/SpacehuhnTech/WiFiDuck).

## Development

Edit firmware modules under `src/`, browser assets and bundled examples under `data/`, and developer utilities under `tools/`. Keep generated `src/bundled_resources.h` in sync by running the resource generator after modifying `data/`.

After adding, removing, or editing any file under `data/`, run:

```sh
python tools/build_resource_bundle.py
```

Do not edit `src/bundled_resources.h` manually; regenerate it from the canonical `data/` directory.

## USB and power troubleshooting

Use USB-OTG (TinyUSB), with USB CDC On Boot and USB Firmware MSC On Boot disabled. KallistiKEY registers its own HID and SD-backed MSC interfaces. With CDC On Boot disabled, serial diagnostics require a UART connection or USB-to-UART adapter.

A `BROWNOUT` reset means the supply voltage has fallen below the ESP32-S3's brownout threshold. Check the USB cable and 5 V input, the 3.3 V regulator, ground return, SD-card power branch, and local decoupling under Wi-Fi load. Do not disable brownout detection to hide an unstable supply. See [`docs/USB_CONFIGURATION.md`](docs/USB_CONFIGURATION.md).

## Responsible use

Use keyboard payloads only on computers you own or are authorized to test. Review every payload before running it, particularly scripts that interact with operating-system tools or modify files.