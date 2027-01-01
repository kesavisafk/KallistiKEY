# KallistiKEY security-learning examples

The security and file-handling learning payloads are stored directly under `data/examples/` and are embedded into internal SPIFFS with the rest of the resource bundle.

| Payload | Purpose |
|---|---|
| `data/examples/security_audit.txt` | Read-only snapshot of Windows Firewall and Defender status. |
| `data/examples/network_audit.txt` | Read-only snapshot of the local network profile and IP configuration. |
| `data/examples/drive_demo.txt` | Creates a harmless sample file, copies it from Desktop to Documents, and opens the user's own Google Drive. The user manually selects and uploads the sample. It does not search for, collect, or transmit personal files. |

These examples are intended for demonstrations and security learning. Review a payload before execution and use it only on systems you own or have explicit permission to test.
