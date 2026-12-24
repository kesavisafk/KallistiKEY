# KallistiKEY security-learning examples

The Windows security-learning payloads are stored under `data/windows/` and are embedded into internal SPIFFS with the rest of the resource bundle.

| Payload | Purpose |
|---|---|
| `data/windows/01_security_audit.txt` | Read-only snapshot of Windows Firewall and Defender status. |
| `data/windows/02_network_audit.txt` | Read-only snapshot of the local network profile and IP configuration. |
| `data/windows/03_drive_demo.txt` | Creates a harmless sample file, copies it from Desktop to Documents, and opens the user's own Google Drive. The user manually selects and uploads the sample. It does not search for, collect, or transmit personal files. |

These examples are intended for demonstrations and security learning. Review a payload before execution and use it only on systems you own or have explicit permission to test.
