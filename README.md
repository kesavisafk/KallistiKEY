# KallistiKEY

A tiny USB-A dongle built around the **ESP32-S3-WROOM-1**, with WiFi, native USB and a microSD slot for payloads. It plugs straight into a computer, and it's designed in KiCad 9.

The name comes from the golden apple Eris threw into the wedding feast, inscribed *Kallisti*, "to the fairest". It's a gift that starts a war. The silkscreen carries a line from Sophocles' *Ajax*: **ΕΧΘΡΩΝ ΑΔΩΡΑ ΔΩΡΑ ΚΟΥΚ ΟΝΗΣΙΜΑ**, "gifts of enemies are no gifts, and bring no benefit".

<!-- Add a 3D render of the board here, for example: -->
<!-- ![Board render](docs/images/render_top.png) -->

## Features

- ESP32-S3-WROOM-1 module (WiFi + Bluetooth LE)
- Native USB through the ESP32-S3's built-in USB (GPIO19 / GPIO20), so no separate USB-serial chip is needed
- USB-A plug on the board edge, with ESD protection (USBLC6-2SC6) on the data lines
- 3.3 V from the USB 5 V rail through an AP2112K-3.3 regulator (600 mA)
- microSD card slot, connected over SPI
- RST and BOOT buttons for resetting and entering download mode
- TX and RX activity LEDs, plus TX/RX test pads for UART debugging
- 2-layer board, 20.2 × 51.55 mm, 1.6 mm thick

## Hardware overview

| Block | Part |
|---|---|
| MCU | ESP32-S3-WROOM-1 |
| USB connector | CNC Tech 1001-011-01101 (USB-A, horizontal) |
| ESD protection | USBLC6-2SC6 |
| Regulator | AP2112K-3.3 (5 V → 3.3 V) |
| Storage | microSD receptacle, push-push (self-eject) |
| Buttons | 2 × Omron B3U-1000P (RST and BOOT) |

### Pin usage

| Function | ESP32-S3 pin |
|---|---|
| USB D- / D+ | GPIO19 / GPIO20 |
| SD card CS | GPIO10 |
| SD card MOSI | GPIO11 |
| SD card SCK | GPIO12 |
| SD card MISO | GPIO13 |
| Boot button | IO0 |
| Reset button | EN |
| UART TX / RX (LEDs and test pads) | TXD0 / RXD0 |

The SD card runs in SPI mode, with 10 kΩ pull-ups on MISO, MOSI and CS. The RST and BOOT buttons have pull-ups and filter capacitors.

## Bill of materials

The full list is in [`hardware/bom/esp32_bad-usb.csv`](hardware/bom/esp32_bad-usb.csv).

| Designator | Value | Footprint | Qty |
|---|---|---|---|
| U1 | ESP32-S3-WROOM-1 | RF_Module:ESP32-S3-WROOM-1 | 1 |
| U2 | USBLC6-2SC6 | SOT-23-6 | 1 |
| U3 | AP2112K-3.3 | SOT-23-5 | 1 |
| J1 | USB-A plug | USB_A_CNCTech_1001-011-01101_Horizontal | 1 |
| J3 | microSD receptacle | microSD-Receptacle-SelfEject | 1 |
| SW1, SW2 | Tactile switch | SW_SPST_B3U-1000P | 2 |
| D1, D2 | LED | LED_0201_0603Metric | 2 |
| R1, R2 | 1 kΩ | 0805 | 2 |
| R3, R5, R6, R7, R8 | 10 kΩ | 0805 | 5 |
| R4 | 100 Ω | 0805 | 1 |
| C1, C2, C5 | 1 µF | 0805 | 3 |
| C3, C8 | 10 µF | 0805 | 2 |
| C4, C6, C7 | 0.1 µF | 0805 | 3 |

## Getting started

### Flashing

1. Hold the **BOOT** button.
2. Plug the board into your computer, or tap **RST** while holding BOOT.
3. Release BOOT. The ESP32-S3 appears as a USB device in download mode.
4. Flash it with `esptool.py`, ESP-IDF or the Arduino IDE. Use the ESP32-S3 target and select the board's USB port.

The TX and RX pads give you a UART connection if you need it.

### Opening the design

Open `hardware/esp32_bad-usb.kicad_pro` in **KiCad 9.0** or later. The project uses a custom library for the microSD footprint, so keep the `hardware/libraries/` folder alongside it.

### Ordering the board

Upload `hardware/fabrication/BAD_USB_gerbers.zip` to your PCB fab. Settings:

- 2 layers, 1.6 mm thickness
- Board size 20.2 × 51.55 mm
- Minimum trace/space 0.15 mm, minimum drill 0.3 mm
- Pick a surface finish when ordering (HASL or ENIG)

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
│   ├── bom/
│   │   └── esp32_bad-usb.csv
│   └── fabrication/
│       └── BAD_USB_gerbers.zip
└── docs/
    ├── schematic.pdf
    └── images/               # renders and screenshots
```

## Status and to-do

- [ ] Move vias off the small SMD pads (they're currently inside some of them)
- [ ] Pull the bottom ground pour back from the module's antenna area
- [ ] Raise the thin silkscreen outlines to 0.15 mm or more
- [ ] Add firmware and flashing examples
- [ ] Decide whether to switch the LEDs from 0201 to 0603

## Responsible use

This project is for learning, security research and testing on systems you own or have explicit permission to test. Don't use it against devices or networks without authorisation. You're responsible for how you use it.

## License

Choose a license for the hardware, such as CERN-OHL-P or MIT, and add the matching `LICENSE` file.

## Credits

Designed by kesavisafk. The `Kallisti` inscription and the Greek line on the silkscreen come from the Judgement of Paris myth and Sophocles' *Ajax*.
