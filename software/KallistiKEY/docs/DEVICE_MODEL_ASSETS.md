# Interactive 3D viewer and bundled data

The dashboard's 3D viewer assets, web interface, logo, and bundled script examples live in `data/`. This directory is the canonical source for resources installed into the ESP32-S3's internal SPIFFS filesystem.

The resource generator embeds every regular file under `data/` into the generated header `src/bundled_resources.h`. On boot, `src/resource_store.cpp` installs those resources into SPIFFS. The process does not copy bundled resources onto the physical SD card, and a separate ESP32 Sketch Data Upload step is not required.

## 3D viewer resources

The model and viewer libraries remain gzip-compressed in `data/`:

- `data/three.min.js.gz` supplies Three.js.
- `data/kallisti_model.js.gz` supplies the KallistiKEY 3D model.
- `data/viewer.js.gz` supplies the interactive viewer.
- `data/kallistikey-mark.png` supplies the interface mark.
- `data/index.html` is the main browser interface.

The browser requests `/three.min.js`, `/kallisti_model.js`, and `/viewer.js`. The control server serves the corresponding files from SPIFFS (`/three.min.js.gz`, `/kallisti_model.js.gz`, and `/viewer.js.gz`) with the appropriate gzip response header. The logo is served from `/kallistikey-mark.png`.

## Regenerating the embedded bundle

After adding, removing, or editing any file under `data/`, run this command from the project root:

```sh
python tools/build_resource_bundle.py
```

The generator updates `src/bundled_resources.h`. Do not edit that generated header manually. It also checks that each relative path under `data/` is no longer than 30 UTF-8 bytes, leaving room for the terminating characters required by the SPIFFS filename limit.

The generated bundle hash is used by the firmware to detect a changed resource bundle. On the next boot, matching bundled resources are refreshed in internal SPIFFS. User-created files outside the bundled paths are intended to remain untouched.

## Flash and filesystem sizing

The current source bundle contains approximately 481,036 bytes of files before SPIFFS filesystem overhead. The compiled application also needs room in the selected app partition. The project configuration uses the **Huge APP** partition option for a 4 MB ESP32-S3 build, but partition sizes can vary with the installed ESP32 board package and local partition CSV files.

Before flashing, verify the selected partition table provides enough space for both the compiled application and the bundled SPIFFS resources, including filesystem overhead and room for user-created scripts. A local `partitions.csv` in the sketch folder may override the Arduino IDE menu selection. Remove or update a stale local partition file if it does not match the intended layout.

The firmware checks available SPIFFS space before installing the resource bundle and reports an installation error over Serial if the files do not fit.
