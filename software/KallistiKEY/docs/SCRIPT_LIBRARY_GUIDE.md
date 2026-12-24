# KallistiKEY script library

## Purpose and storage

The `data/` directory is the single source of truth for bundled examples. The resource generator embeds these files into the firmware, and `src/resource_store.cpp` installs them into internal SPIFFS on boot. The bundled scripts are not copied to the physical SD card.

The physical SD card is separate storage for user files. It can also be exposed over USB through KallistiKEY's SD-backed mass-storage interface when the SD card and MSC interface are available.

## Bundled folder layout

```text
data/
├── advanced/   # Variables, conditions, loops, file I/O, and USB-mode examples
├── demos/      # Basic keyboard, timing, locale, and LED demonstrations
├── windows/    # Windows desktop and authorized security-learning examples
├── rickroll.txt
└── index.html and web/3D viewer assets
```

Text payloads in the bundled example folders use `.txt` or `.duck` extensions. The Library interface presents the bundled examples in organized groups. The Scripts interface lists runnable files exposed by the firmware's script-list endpoint; storage paths are retained by the firmware when a file is opened, run, or deleted.

Keep bundled relative paths at 30 UTF-8 bytes or fewer. The resource generator checks this limit so SPIFFS can open the installed files reliably.

## Build and update bundled examples

1. Edit or add the required example under `data/`.
2. From the project root, regenerate the resource header:

   ```sh
   python tools/build_resource_bundle.py
   ```

3. Confirm the generated `src/bundled_resources.h` is updated.
4. Compile and upload the sketch from Arduino IDE.
5. After boot, connect to the device's Wi-Fi access point and refresh the web interface.

The generator includes every regular file under `data/`, including compressed viewer assets and the logo. It does not write to the physical SD card. Do not edit `src/bundled_resources.h` by hand; regenerate it from the canonical files in `data/`.

## Arduino IDE and partition settings

For the current 4 MB ESP32-S3 project configuration, use:

- Board: **ESP32S3 Dev Module**
- Flash Size: **4 MB**
- USB Mode: **USB-OTG (TinyUSB)**
- USB CDC On Boot: **Disabled**
- USB Firmware MSC On Boot: **Disabled**
- Partition Scheme: **Huge APP**

Check the actual application and SPIFFS partition sizes supplied by the installed ESP32 board package. The source bundle currently contains approximately 481,036 bytes before filesystem overhead; SPIFFS also needs room for metadata and user-created files. A local `partitions.csv` in the sketch directory can override the IDE menu selection, so remove or update stale custom partition files.

The Huge APP layout trades filesystem space for a larger application partition. If either the compiled firmware or the bundled filesystem resources do not fit, select or create a partition table that provides enough room for both. The firmware reports a SPIFFS-capacity failure over Serial if bundled resources cannot be installed.

## SD card and USB storage

USB mass storage exposes the physical SD card as removable media. The firmware does not automatically place bundled web resources or example scripts on that card. Explicit SD upload and script-storage features remain separate. Use an empty card when you want the host to see an empty drive; the firmware does not format or erase the card as part of normal startup.

Avoid writing to the SD card from both the USB host and firmware simultaneously. Safely eject the drive from the host before using firmware-side SD file operations.

## Authorization

Run keyboard demonstrations only on computers you own or are authorized to test. Review each payload before running it, especially scripts that open system tools or write files.
