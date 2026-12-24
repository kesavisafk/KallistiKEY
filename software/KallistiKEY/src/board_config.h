#pragma once

#ifndef WIFI_SSID
#define WIFI_SSID "KallistiKEY"
#endif

#ifndef WIFI_PASSWORD
#define WIFI_PASSWORD "change-me-123"
#endif

#define SPIFFS_BASE_PATH "/"
#define DUCKSCRIPT_MAX_LINE_LEN 512
#define DEBUG_SERIAL_BAUD 115200

// ===== Status LED =====
// KallistiKEY has TX/RX activity LEDs tied to UART0 (TXD0/RXD0), not a
// controllable WS2812 or RGB status LED. Disable KallistiKEY board LED logic.
#define LED_ENABLED 0
#define LED_TYPE_NEOPIXEL 0
#define LED_PIN 1
#define LED_NUM_PIXELS 1
#define LED_BRIGHTNESS 40
#define LED_PIN_R 25
#define LED_PIN_G 26
#define LED_PIN_B 27
#define LED_ANODE 0

// ===== microSD (SPI) — set SD_ENABLED 1 when wired =====
#define SD_ENABLED 1
#define SD_CS   10
#define SD_MOSI 11
#define SD_MISO 13
#define SD_SCK  12
#define SD_SPI_FREQ_HZ 10000000
