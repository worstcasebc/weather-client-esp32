# esp32 — Wetter-Display-Firmware

PlatformIO-Firmware für den NodeMCU ESP-32S, der ein Waveshare 7.3" Spectra-6 e-Paper als Wetter-Display ansteuert. Der ESP32 wacht stündlich aus dem Deep Sleep auf, lädt ein vorgerendertes 192-KB-Rohbild vom [`raspberry/`-Render-Server](../raspberry/README.md) und schiebt es chunk-weise via SPI ins Display.

```
   ┌──────────────────────────┐  /image.bin   ┌───────────────────────┐
   │  ESP32-Firmware          │ ◄──HTTP─────  │  raspberry/ Render-   │
   │  - wakeup (Timer)        │               │  Server (Docker)      │
   │  - WiFi connect          │               └───────────────────────┘
   │  - HTTP-Streaming        │
   │  - SPI → e-Paper         │
   │  - Deep Sleep 1 h        │
   └──────────────────────────┘
                │ SPI 4 MHz
                ▼
   ┌──────────────────────────┐
   │  Waveshare 7.3" e-Paper  │
   │  Spectra 6 · 800×480 px  │
   └──────────────────────────┘
```

## Hardware

NodeMCU ESP-32S mit Waveshare 7.3" e-Paper HAT (E), Spectra 6, 800×480 Pixel, 6 Farben.

| Driver-HAT-Pin | Funktion       | ESP32 GPIO | NodeMCU-Label |
|----------------|----------------|------------|---------------|
| VCC            | Versorgung     | 3.3V       | 3V3           |
| GND            | Masse          | GND        | GND           |
| DIN            | SPI MOSI       | GPIO 23    | MOSI          |
| CLK            | SPI Clock      | GPIO 18    | CLK           |
| CS             | Chip Select    | GPIO 5     | D5            |
| DC             | Data/Command   | GPIO 17    | TX2           |
| RST            | Reset          | GPIO 16    | RX2           |
| BUSY           | Busy-Signal    | GPIO 4     | D4            |

**Wichtig:** Ausschließlich 3.3 V verwenden. Die ESP32-GPIO-Pins sind nicht 5-V-tolerant.

## Quellbaum

```
esp32/
├── platformio.ini             # Board: nodemcu-32s, Framework: arduino
└── src/
    ├── main.cpp               # Glue: wakeup → wifi → http → display → deep sleep
    ├── config.h               # Pins, WiFi-Credentials, Server-URL, Sleep-Dauer
    ├── wifi_connect.h/.cpp    # WiFi-Verbindung mit Timeout
    ├── image_streamer.h/.cpp  # HTTP-GET → chunk-weise EPD_7IN3E_StreamWrite()
    ├── EPD_7in3e.h            # Waveshare-Library (Header)
    └── EPD_7in3e.cpp          # Waveshare-Library (Implementierung)
```

`EPD_7in3e.h/.cpp` ist eine ESP32-portierte Variante des Waveshare-RPi-C-Treibers. Sie wird bereits in einem anderen Projekt produktiv eingesetzt und ist für dieses Projekt unverändert übernommen.

## Verhalten zur Laufzeit

```
[wakeup] (Timer, 1 h)
   │
   ▼
EPD_7IN3E_InitPins(...) + EPD_7IN3E_Init()
   │
   ▼
wifi_connect()              ─── Timeout 15 s ──► deep_sleep(5 min, "wifi-fail")
   │ ok
   ▼
stream_image_to_display()   ─── HTTP-Fehler ───► deep_sleep(5 min, "http-fail")
   │ ok
   ▼
deep_sleep(1 h, "ok")
```

- **Kein 192-KB-RAM-Buffer:** das Bild wird in `HTTP_CHUNK_SIZE`-Bytes-Häppchen aus dem TCP-Stream gelesen und sofort an `EPD_7IN3E_StreamWrite()` übergeben. Der ESP32 hat etwa 300 KB freien RAM, davon belegt der WiFi-Stack ~100 KB — das gesamte Bild auf einmal zu puffern wäre nicht zuverlässig.
- **BUSY-Pin:** Das Warten auf den BUSY-Pin nach jedem Display-Befehl ist in der `EPD_7in3e`-Library gekapselt. Wer eigene Display-Aufrufe ergänzt, muss das BUSY-Handling übernehmen.
- **Last-Image-Persistenz:** Schlägt entweder WiFi oder HTTP fehl, geht der ESP32 mit kürzerem Sleep (5 min) wieder schlafen, ohne das Display zu überschreiben. Das letzte erfolgreich übertragene Bild bleibt also stehen.

## Konfiguration (`src/config.h`)

| Define                | Default                                  | Bedeutung                                          |
|-----------------------|------------------------------------------|----------------------------------------------------|
| `WIFI_SSID`           | `"..."`                                  | WLAN-SSID                                          |
| `WIFI_PASSWORD`       | `"..."`                                  | WLAN-Passwort                                      |
| `WIFI_TIMEOUT_MS`     | `15000`                                  | Timeout für WiFi-Verbindungsaufbau                  |
| `IMAGE_URL`           | `http://<your_ip>>:8080/image.bin`       | URL des Render-Servers im LAN                      |
| `HTTP_TIMEOUT_MS`     | `20000`                                  | Timeout pro HTTP-Stall                              |
| `HTTP_CHUNK_SIZE`     | `1024`                                   | Bytes pro SPI-Burst — RAM-Buffer-Größe              |
| `PIN_CS / DC / RST / BUSY` | `5 / 17 / 16 / 4`                   | Pin-Zuordnung (siehe Hardware-Tabelle)              |
| `EPD_WIDTH × HEIGHT`  | `800 × 480`                              | Display-Auflösung                                  |
| `IMAGE_SIZE`          | `192000`                                 | erwartete Bytes pro Bild (4 bpp)                    |
| `SLEEP_SECONDS`       | `3600`                                   | Deep-Sleep-Dauer im Erfolgsfall                     |
| `ERROR_SLEEP_SECONDS` | `300`                                    | Deep-Sleep-Dauer bei Fehler                         |

**Server-IP:** muss mit der LAN-IP des Hosts übereinstimmen, auf dem `weather-server-rpi` läuft. Bei IP-Wechsel ist ein erneutes Flashen nötig — eine OTA-Update-Möglichkeit ist bewusst nicht enthalten.

## Build, Flash, Monitor

PlatformIO Core ist Voraussetzung. Installation z.B. via `brew install platformio` oder `pipx install platformio`.

```bash
cd weather-client-esp32
pio run -e nodemcu-32s              # nur kompilieren
pio run -e nodemcu-32s -t upload    # bauen + flashen
pio device monitor -b 115200        # serielle Ausgabe
```

Im Erfolgsfall ist im Monitor zu sehen:

```
[main] wakeup
[wifi] connecting to <SSID>
[wifi] ok ip=192.168.x.y rssi=-XX
[http] image streamed ok
[main] sleep 3600s (ok)
```

Anschließend ist das ESP32 für 1 h im Deep Sleep (Stromaufnahme ca. 10–20 µA, sofern die NodeMCU-Power-LED entfernt/hochohmig ist; mit LED zieht das Board ~2 mA).

## Speicher-/Flash-Bedarf

Aktueller Build (Arduino-Core, ohne SSL):

- RAM: ~15 % von 320 KB
- Flash: ~71 % von 1.25 MB

Genug Reserve für Erweiterungen wie HTTPS oder OTA. Wer HTTPS aktiviert, muss `IMAGE_URL` auf `https://…` ändern und zusätzlich Trust-Store-Bytes auf dem Flash mit einplanen.

## Sicherheit

WiFi-Credentials stehen im Klartext in `src/config.h`. Falls die Quellen veröffentlicht werden, vorher entweder durch Build-Flags ersetzen oder `config.h` aus dem Repo nehmen (z.B. via `.gitignore` und `config.h.example`). Ein API-Token o.Ä. ist nicht nötig, da Open-Meteo keinen Key braucht und der Server nur im LAN läuft.

## Bilddatenformat

Erwartet wird genau das Format, das der `weather-server-rpi` liefert (siehe dortiges `README.md` § _Bilddatenformat_): 800 × 480 px, 4 bpp, High-Nibble = linker Pixel, **192 000 Bytes** ohne Header. Die Streaming-Logik bricht ab und schläft kurz, falls die Byte-Anzahl nicht erreicht wird — das Display behält dann das vorherige Bild bei.
