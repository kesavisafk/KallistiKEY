![KallistiKEY banner](docs/images/KALLISTIKEY_banner.png)

<p align="center">
  <a href="https://github.com/kesavisafk/KallistiKEY"><img src="https://img.shields.io/badge/kesavisafk-KallistiKEY-5FAF5F?logo=github&logoColor=white&labelColor=555555" alt="Repo"></a>&nbsp;
  <a href="https://github.com/kesavisafk/KallistiKEY/stargazers"><img src="https://img.shields.io/github/stars/kesavisafk/KallistiKEY?style=social" alt="Stars"></a>&nbsp;
  <a href="https://github.com/kesavisafk/KallistiKEY/forks"><img src="https://img.shields.io/github/forks/kesavisafk/KallistiKEY?style=social" alt="Forks"></a>&nbsp;
  <img src="https://img.shields.io/badge/ESP32--S3-WiFi%20%2B%20USB%20HID-5FAF5F?logo=espressif&logoColor=white&labelColor=555555" alt="Hardware">&nbsp;
    <a href="https://github.com/kesavisafk/KallistiKEY/blob/HEAD/LICENSE"><img src="https://img.shields.io/badge/license-MIT-5FAF5F?labelColor=555555" alt="License"></a>&nbsp;
</p>

<p align="center">
  <a href="https://www.instagram.com/kesaaavvv/"><img src="https://img.shields.io/badge/Instagram-5FAF5F?logo=instagram&logoColor=white" alt="Instagram"></a>&nbsp;
  <a href="https://www.linkedin.com/in/kesav-krishna-51134837b/"><img src="https://img.shields.io/badge/LinkedIn-5FAF5F?logo=data:image/svg%2bxml;base64,PHN2ZyB4bWxucz0iaHR0cDovL3d3dy53My5vcmcvMjAwMC9zdmciIHZpZXdCb3g9IjAgMCAyNCAyNCI%2BPHBhdGggZmlsbD0iI2ZmZiIgZmlsbC1ydWxlPSJldmVub2RkIiBkPSJNMiAwaDIwcTIgMCAyIDJ2MjBxMCAyLTIgMkgycS0yIDAtMi0yVjJxMC0yIDItMnpNMy41IDl2MTJoNFY5ek01LjUgM2EyLjMgMi4zIDAgMSAwIC4wMSAwek0xMCA5djEyaDR2LTZjMC0zIDMtMyAzIDB2Nmg0di03YzAtNi01LTYtNy0zVjl6Ii8%2BPC9zdmc%2B" alt="LinkedIn"></a>&nbsp;
    <a href="https://mail.google.com/mail/?view=cm&fs=1&to=kesav07k@gmail.com"><img src="https://img.shields.io/badge/Email-5FAF5F?logo=gmail&logoColor=white" alt="Email"></a>
</p>

## Support

KallistiKEY is a  passion project I build and maintain in my own time. If you've enjoyed using it or learned something from it, consider starring the repo or buying me a coffee. Your support goes toward new boards, components and future updates. Thank you :)))

<p align="center">
  <a href="https://buymeacoffee.com/kesavisafk"><img src="https://img.buymeacoffee.com/button-api/?text=Buy%20me%20a%20coffee&emoji=&slug=kesavisafk&button_colour=58a55c&font_colour=000000&font_family=Bree&outline_colour=000000&coffee_colour=FFDD00" alt="Buy me a coffee" height="50"></a>
</p>

# KallistiKEY

KallistiKEY is a custom ESP32-S3 USB HID and removable-storage device — a compact USB-A device that can act as a keyboard, expose its microSD card over USB, and provide a Wi-Fi access point with a browser-based control panel for managing scripts. The project is conceptually inspired by [CiferTech's EvilDuck](https://github.com/cifertech/EvilDuck) and the broader BadUSB/USB HID payload-device concept. EvilDuck is a reference for the idea and project direction; KallistiKEY's hardware and core firmware are developed as this project's own implementation, not taken from EvilDuck's source tree.

![KallistiKEY fully assembled](docs/images/BAD_USB.png)

## The Apple of Discord

In the Greek myth, Eris wasn't invited to a wedding on Olympus, so she showed up anyway and threw a golden apple into the middle of the feast. The apple was inscribed with one word: *Kallisti*, "to the fairest". Every goddess at the party thought it meant her, and the argument over who deserved it eventually led to the Trojan War. One object, dropped somewhere it technically wasn't welcome, started a chain of events much bigger than itself.

That's the idea behind the name. A Bad USB looks like an ordinary drive. Someone plugs it in expecting storage, and instead it can start typing on its own. It's a gift that isn't really a gift, aimed at whoever's vain enough, or careless enough, to plug it in. The board's silkscreen carries the actual inscription, ΤΗΙ ΚΑΛΛΙΣΤΗΙ, and underneath it a line from Sophocles' *Ajax*: ΕΧΘΡΩΝ ΑΔΩΡΑ ΔΩΡΑ ΚΟΥΚ ΟΝΗΣΙΜΑ, "gifts of enemies are no gifts, and bring no benefit." Eris doesn't have a tool kit in the myths, but if she did, this is probably closer to it than anything shaped like a rubber duck.

## Preview

| Front view | Back view |
|---|---|
| ![Front view](docs/images/front.png) | ![Back view](docs/images/back.png) |

## Features

### Hardware

- ESP32-S3-WROOM-1 with native USB support.
- On-board USB-A connector; no separate USB-to-serial bridge is used for the native USB data connection.
- microSD socket connected in SPI mode for removable payload storage.
- USB ESD protection and a 5 V-to-3.3 V regulator.
- Reset and Boot buttons for normal reset and download-mode entry.
- TX/RX activity LEDs.
- Compact 2-layer PCB, measuring approximately 20.2 × 51.55 mm.

### Firmware

The firmware has grown beyond the original hardware-first prototype. It currently provides:

- USB HID keyboard support using the ESP32-S3 USB-OTG/TinyUSB stack.
- SD-backed USB mass-storage support, allowing the microSD card to be exposed to a connected computer when the storage interface is available.
- A Wi-Fi access point and local browser-based control panel.
- Dashboard, Scripts, Library, Settings, Logs, and Terminal views.
- Script upload, editing, saving, running, and deletion through the browser interface, with SPIFFS and SD storage handled separately.
- A payload interpreter with keyboard commands, delays, key combinations, variables, conditional and loop features, file operations, locale selection, and USB-mode commands.
- Configurable autorun selection and delay, access-point settings, optional web-interface password, and status-LED settings.
- Bundled web resources and example payloads installed into internal SPIFFS at startup; user files on the physical SD card remain separate.
- Serial diagnostics and reset-reason reporting for development and troubleshooting.

See [`software/KallistiKEY/README.md`](software/KallistiKEY/README.md) for firmware architecture, Arduino IDE configuration, build steps, storage details, and troubleshooting.

## Hardware summary

| Property | Detail |
|---|---|
| MCU | ESP32-S3-WROOM-1 |
| Connectivity | Wi-Fi |
| USB | Native USB (no USB-to-serial chip) |
| Connector | USB-A plug, on-board |
| ESD protection | USBLC6-2SC6 |
| Regulator | AP2112K-3.3, 5 V to 3.3 V |
| Storage | microSD, SPI mode |
| Buttons | Reset, Boot |
| Indicators | TX / RX activity LEDs |
| Board | 2-layer, 20.2 × 51.55 mm |

## Wiring

| Signal | ESP32-S3 pin | Notes |
|---|---|---|
| USB D- | GPIO19 | Native USB |
| USB D+ | GPIO20 | Native USB |
| SD card CS | GPIO10 | SPI |
| SD card MOSI | GPIO11 | SPI |
| SD card SCK | GPIO12 | SPI |
| SD card MISO | GPIO13 | SPI |
| Boot button | IO0 | Pulled up, hold on power-up to enter download mode |
| Reset button | EN | Pulled up |
| UART TX | TXD0 | Also drives the TX LED |
| UART RX | RXD0 | Also drives the RX LED |

## Device modes

KallistiKEY's firmware supports combinations of HID keyboard and SD-backed USB mass-storage behavior. Storage availability depends on the SD card being mounted and the MSC interface being registered at boot. If an SD card is available, KallistiKEY boots in **HID + Storage** mode, exposing both the USB keyboard (HID) and mass storage (MSC) interfaces. Without an SD card, it boots in **HID only** mode.

| Mode | Description |
|---|---|
| HID only | Exposes keyboard functionality without making the SD card available as USB mass storage. |
| Storage only | Exposes the SD card as USB mass storage while HID output is disabled. |
| HID + Storage | Enables keyboard and SD-backed storage interfaces together when both are available. |

The web interface and serial command interface can be used to manage supported settings and modes. See the firmware documentation for limitations and setup details.

## Schematic

![Schematic](docs/images/schematic.png)

Full schematics are available in the [`/hardware`](hardware) folder and BOM in [`/docs`](docs) folder.

## Repository layout

```text
KallistiKEY/
├── README.md                         # Whole-project overview (hardware + software)
├── LICENSE                           # KallistiKEY project license
├── hardware/
│   ├── schematic.pdf
│   └── fabrication/                  # Fabrication outputs, if included
├── software/
│   └── KallistiKEY/                  # Firmware project and firmware README
│       ├── KallistiKEY.ino
│       ├── README.md                 # Firmware-only documentation
│       ├── src/
│       ├── data/
│       ├── docs/
│       └── tools/
└── docs/
    ├── bom/
    │   └── esp32_bad-usb.csv
    └── images/
        ├── render_3D.png
        ├── front.png
        ├── back.png
        ├── schematic.png
        ├── BAD_USB.png
        └── KALLISTIKEY_banner.png
```

The repository-level `README.md` describes the complete project. The separate `software/KallistiKEY/README.md` documents only the firmware package. The schematic and PCB images above are provided as documentation and visual references.

## Software requirements

- Arduino IDE with Espressif ESP32 board support (Arduino-ESP32 3.x).
- ESP32-S3 board configuration set to **USB-OTG (TinyUSB)**.
- **USB CDC On Boot** and **USB Firmware MSC On Boot** disabled; KallistiKEY registers its own HID and SD-backed MSC interfaces.
- A USB-to-UART adapter or suitable UART connection for serial debugging when CDC On Boot is disabled.

## Responsible use

This project is intended for learning, testing devices you own, and security research you are authorized to perform. Review payloads before running them, and do not use the device on systems or networks without permission.

## License

KallistiKEY's original project materials are distributed under the terms in the repository's [`LICENSE`](LICENSE) file.
