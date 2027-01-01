#!/usr/bin/env python3
from __future__ import annotations

import hashlib
from pathlib import Path

PROJECT = Path(__file__).resolve().parents[1]
DATA = PROJECT / "data"
OUTPUT = PROJECT / "src" / "bundled_resources.h"
BYTES_PER_LINE = 16
MAX_SPIFFS_RELATIVE_PATH_BYTES = 30

def main() -> None:
    files = sorted(p for p in DATA.rglob("*") if p.is_file())
    if not files:
        raise SystemExit(f"No files found under {DATA}")

    overlong = [
        (path.relative_to(DATA).as_posix(), len(path.relative_to(DATA).as_posix().encode("utf-8")))
        for path in files
        if len(path.relative_to(DATA).as_posix().encode("utf-8")) > MAX_SPIFFS_RELATIVE_PATH_BYTES
    ]
    if overlong:
        details = ", ".join(f"{path} ({length} bytes)" for path, length in overlong)
        raise SystemExit(
            f"SPIFFS paths must be at most {MAX_SPIFFS_RELATIVE_PATH_BYTES} bytes: {details}"
        )

    digest = hashlib.sha256()
    for path in files:
        relative = path.relative_to(DATA).as_posix()
        payload = path.read_bytes()
        digest.update(relative.encode("utf-8"))
        digest.update(b"\0")
        digest.update(payload)
        digest.update(b"\0")
    version = digest.hexdigest()

    OUTPUT.parent.mkdir(parents=True, exist_ok=True)

    lines = [
        "#pragma once",
        "#include <stddef.h>",
        "#include <stdint.h>",
        "#include <pgmspace.h>",
        "",
        "namespace resource_store {",
        "namespace bundled {",
        "struct Asset { const char *path; const uint8_t *bytes; size_t length; };",
        "",
    ]
    table_entries: list[str] = []
    total_bytes = 0

    for index, path in enumerate(files):
        relative = path.relative_to(DATA).as_posix()
        payload = path.read_bytes()
        total_bytes += len(payload)
        symbol = f"kAsset{index:03d}"
        lines.append(f"static const uint8_t {symbol}[] PROGMEM = {{")
        for offset in range(0, len(payload), BYTES_PER_LINE):
            chunk = payload[offset : offset + BYTES_PER_LINE]
            lines.append("  " + ", ".join(f"0x{byte:02X}" for byte in chunk) + ",")
        lines.append("};")
        lines.append("")
        table_entries.append(
            f'  {{"{relative}", {symbol}, sizeof({symbol})}},'
        )

    lines.extend(
        [
            "static const Asset kAssets[] = {",
            *table_entries,
            "};",
            "static const size_t kAssetCount = sizeof(kAssets) / sizeof(kAssets[0]);",
            f'static const char kDataVersion[] = "{version}";',
            "}",
            "}",
            "",
        ]
    )
    OUTPUT.write_text("\n".join(lines), encoding="utf-8")
    print(f"Embedded {len(files)} files ({total_bytes:,} bytes) into {OUTPUT.name}")
    print(f"Bundle version: {version}")
    print(f"Generated header size: {OUTPUT.stat().st_size:,} bytes")

if __name__ == "__main__":
    main()
