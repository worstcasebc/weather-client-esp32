#pragma once

// WiFi
#define WIFI_SSID       "YOUR_WIFI_SSID"
#define WIFI_PASSWORD   "YOUR_WIFI_PASSWORD"
#define WIFI_TIMEOUT_MS 15000

// Render-Server (lokal im LAN)
#define IMAGE_URL          "http://192.168.x.x:8080/image.bin"
#define HTTP_TIMEOUT_MS    20000
#define HTTP_CHUNK_SIZE    1024  // Bytes pro SPI-Burst

// Display-Pins (NodeMCU ESP-32S)
#define PIN_CS    5
#define PIN_DC   17
#define PIN_RST  16
#define PIN_BUSY  4

// Display
#define EPD_WIDTH   800
#define EPD_HEIGHT  480
#define IMAGE_SIZE  (EPD_WIDTH * EPD_HEIGHT / 2)  // 4bpp → 192000 Bytes

// Sleep — 1 Stunde
#define SLEEP_SECONDS    3600ULL
#define SLEEP_US         (SLEEP_SECONDS * 1000000ULL)

// Sleep bei Fehlern (kürzer, damit nicht eine Stunde Stillstand)
#define ERROR_SLEEP_SECONDS  300ULL
#define ERROR_SLEEP_US       (ERROR_SLEEP_SECONDS * 1000000ULL)
