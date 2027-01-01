# KallistiKEY script library

## Purpose and storage

The `data/` directory is the single source of truth for bundled examples. The resource generator embeds these files into the firmware, and `src/resource_store.cpp` installs them into internal SPIFFS on boot. The bundled scripts are not copied to the physical SD card.

The physical SD card is initialized for KallistiKEY's USB mass-storage (MSC) interface. The firmware reads the card's geometry and exposes raw-sector read/write callbacks to the USB host. It does not use the SD filesystem for file-level script or directory operations.

The Scripts tab, Library, Script Editor, autorun, and firmware file commands use internal SPIFFS only. Browser uploads and Script Editor saves go to SPIFFS; the `/script` save endpoint rejects SD storage requests and SD-prefixed filenames. The terminal rejects `sd`, `sd status`, `sdls`, `import`, and `export`, and generic file commands reject `sd:`, `sd/`, and `/sd/` paths. These restrictions apply whether USB MSC is visible or hidden. Firmware startup does not create `/scripts` or `/examples` directories on the SD card.

Autorun accepts a full SPIFFS-relative path (such as `advanced/01_variables.txt`), the actual filename, or the name displayed in the Library. The Library hides a leading numeric prefix followed by an underscore (for example, `advanced/01_variables.txt` is displayed as `variables.txt`), and autorun resolves that displayed name back to the stored filename. When a name is saved, the firmware stores the resolved full SPIFFS path. If two scripts share the same displayed name, use the full stored path to select the intended script. Autorun never reads scripts from the physical SD card.

## Bundled folder layout

```text
data/
├── index.html              # Main browser interface
├── kallistikey-mark.png    # Interface mark
├── three.min.js.gz         # Three.js runtime
├── kallisti_model.js.gz    # KallistiKEY 3D model
├── viewer.js.gz            # 3D viewer code
├── examples/               # User uploads plus security, network, drive, and Rickroll examples
├── advanced/               # Variables, conditions, loops, file I/O, and USB-mode examples
├── demos/                  # Basic keyboard, timing, locale, and keycode demonstrations
└── windows/                # Windows desktop examples
```

Text payloads in the example folders use `.txt` or `.duck` extensions. The Library interface presents SPIFFS files from `examples/`, `advanced/`, `demos/`, and `windows/` in organized groups; the visible filename omits a leading numeric prefix such as `01_`, while the stored path remains unchanged. The Scripts interface lists these four approved root-level SPIFFS filenames when present: `payload.txt`, `disable_windows_defender.txt`, `enable_windows_defender.txt`, and `attackmode.txt`. It also lists every direct `.txt` or `.duck` file in SPIFFS `examples/`, including bundled `rickroll.txt`, `security_audit.txt`, `network_audit.txt`, and `drive_demo.txt`. SD-card files are never listed in either interface. Other root files and files in unrelated directories are excluded. Script paths refer to SPIFFS only.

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
6. Upload new user scripts from the Scripts tab; they are placed in internal SPIFFS under `/examples/` and appear in both Scripts and Library.

The generator includes every regular file under `data/`, including compressed viewer assets and the logo. It does not write to the physical SD card. Do not edit `src/bundled_resources.h` by hand; regenerate it from the canonical files in `data/`.

## Arduino IDE and partition settings

For the current 4 MB ESP32-S3 project configuration, use:

- Board: **ESP32S3 Dev Module**
- Flash Size: **4 MB**
- USB Mode: **USB-OTG (TinyUSB)**
- USB CDC On Boot: **Disabled**
- USB Firmware MSC On Boot: **Disabled**
- Partition Scheme: **Huge APP**

Check the actual application and SPIFFS partition sizes supplied by the installed ESP32 board package. The source bundle currently contains approximately 479,135 bytes before filesystem overhead; SPIFFS also needs room for metadata and user-created files. A local `partitions.csv` in the sketch directory can override the IDE menu selection, so remove or update stale custom partition files.

The Huge APP layout trades filesystem space for a larger application partition. If either the compiled firmware or the bundled filesystem resources do not fit, select or create a partition table that provides enough room for both. The firmware reports a SPIFFS-capacity failure over Serial if bundled resources cannot be installed.

## SD card and USB storage

USB mass storage exposes the physical SD card as removable media. Use the host computer's file manager to create folders and copy, edit, or delete files on the card. KallistiKEY initializes the card and obtains its geometry for MSC, then services USB read/write requests with raw-sector callbacks. It does not browse or manipulate the SD filesystem at the file level.

The firmware does not use the SD card as a payload or script library. SD-backed script listing, loading, execution, deletion, import/export, and terminal file operations are disabled in V22.6. This remains true when the MSC interface is hidden or disabled. Firmware startup does not create application folders, format the card, or intentionally alter its existing files.

## Authorization

Run keyboard demonstrations only on computers you own or are authorized to test. Review each payload before running it, especially scripts that open system tools or write files.


## Script Editor storage

The Script Editor loads and saves scripts exclusively in internal SPIFFS. There is no SD-card save selector in the web interface, and the firmware rejects SD-targeted load/save paths. To use a script that is stored on the physical SD card, copy it to SPIFFS through the Script Editor or Scripts upload workflow; alternatively, manage the SD card directly from the host computer over USB mass storage. KallistiKEY does not execute scripts from the SD card.
