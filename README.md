# KallistiKEY

A Bad USB built around the ESP32-S3-WROOM-1, with WiFi, native USB and a microSD slot for payloads. It's shaped like a small USB-A stick, and the design is done in KiCad 9.

![KallistiKEY fully assembled](docs/images/assembled.png)

## The Apple of Discord

In the Greek myth, Eris wasn't invited to a wedding on Olympus, so she showed up anyway and threw a golden apple into the middle of the feast. The apple was inscribed with one word: *Kallisti*, "to the fairest". Every goddess at the party thought it meant her, and the argument over who deserved it eventually led to the Trojan War. One object, dropped somewhere it technically wasn't welcome, started a chain of events much bigger than itself.

That's the idea behind the name. A Bad USB looks like an ordinary drive. Someone plugs it in expecting storage, and instead it starts typing on its own. It's a gift that isn't really a gift, aimed at whoever's vain enough, or careless enough, to plug it in. The board's silkscreen carries the actual inscription, ΤΗΙ ΚΑΛΛΙΣΤΗΙ, and underneath it a line from Sophocles' *Ajax*: ΕΧΘΡΩΝ ΑΔΩΡΑ ΔΩΡΑ ΚΟΥΚ ΟΝΗΣΙΜΑ, "gifts of enemies are no gifts, and bring no benefit." Eris doesn't have a tool kit in the myths, but if she did, this is probably closer to it than anything shaped like a rubber duck.

## Preview

| Front view | Back view |
|---|---|
| ![Front view](docs/images/front.png) | ![Back view](docs/images/back.png) |

*Replace these with renders or photos of the assembled board.*

## Features

- Plugs into a USB-A port and can type keystrokes on its own, the same core idea as a rubber ducky
- Native USB through the ESP32-S3's built-in USB peripheral, no separate USB-to-serial chip needed
- Built-in WiFi, so the board isn't limited to whatever's already on it when it was flashed
- microSD slot for storing payload scripts, so scripts can be swapped without reflashing firmware
- Reset and boot buttons for flashing and recovery
- TX/RX activity LEDs for a quick visual check that it's alive

Planned, once the firmware side catches up with the hardware:

- OTA firmware updates over WiFi
- A small web interface and access point for uploading and running scripts from a browser
- Autorun, so a chosen script fires automatically on plug-in with no interaction needed

None of the firmware items above exist yet. The hardware is designed to support them, and cifertech's [EvilDuck](https://github.com/cifertech/EvilDuck) was a useful reference for what's reasonable to aim for on an ESP32-S3, nothing here is copied from it.

## Hardware summary

| Property | Detail |
|---|---|
| MCU | ESP32-S3-WROOM-1 |
| Connectivity | WiFi, Bluetooth LE |
| USB | Native USB (no USB-to-serial chip) |
| Connector | USB-A plug, on-board |
| ESD protection | USBLC6-2SC6 |
| Regulator | AP2112K-3.3, 5 V to 3.3 V |
| Storage | microSD, SPI mode |
| Buttons | Reset, Boot |
| Indicators | TX / RX activity LEDs |
| Board | 2-layer, 20.2 x 51.55 mm |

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

### Software requirements

- Arduino IDE or ESP-IDF, with ESP32-S3 board support installed
- `esptool.py` for flashing over USB
- A serial monitor for reading the UART output during development

## Device modes

Planned behavior for the firmware. Not implemented yet.

| Mode | Description |
|---|---|
| Keyboard only | Acts purely as a USB HID keyboard and runs a script from the SD card. No storage is exposed to the host. |
| Storage only | Acts as a plain USB mass storage device, so scripts can be copied onto the SD card directly from a computer. No keystrokes are sent. |
| Combined | Exposes storage and keyboard behavior together, so scripts can be edited while the board is connected and still run from the same session. |

## Schematic

![Schematic](docs/images/schematic.png)

## PCB layout

| Front layout | Back layout |
|---|---|
| ![Front layout](docs/images/front-layout.png) | ![Back layout](docs/images/back-layout.png) |

## Repository layout

```
KallistiKEY/
├── README.md
├── LICENSE
├── hardware/
│   ├── esp32_bad-usb.kicad_pro
│   ├── esp32_bad-usb.kicad_sch
│   ├── esp32_bad-usb.kicad_pcb
│   ├── libraries/            # custom symbols and footprints
│   └── fabrication/
│       └── BAD_USB_gerbers.zip
├── software/                 # firmware, empty for now
└── docs/
    ├── schematic.pdf
    ├── bom/
    │   └── esp32_bad-usb.csv
    └── images/
        ├── front.png
        ├── back.png
        ├── schematic.png
        ├── front-layout.png
        └── back-layout.png
```

The `software` folder is a placeholder. There's no firmware in this repo yet, this project is still hardware-first at this stage.

## Opening the design

Open `hardware/esp32_bad-usb.kicad_pro` in KiCad 9.0 or later. The microSD footprint comes from a custom library, so keep the `hardware/libraries/` folder next to the project file.

## Responsible use

This is meant for learning, for testing your own devices, and for security research you're actually authorized to do. Don't point it at systems or networks you don't own or don't have permission to test. What you do with it is on you.

## License

The design files and documentation in this repository are released under the MIT License, see [`LICENSE`](LICENSE) for more info.
