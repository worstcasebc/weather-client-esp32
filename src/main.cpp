#include <Arduino.h>
#include <esp_sleep.h>
#include <WiFi.h>
#include "config.h"
#include "EPD_7in3e.h"
#include "wifi_connect.h"
#include "image_streamer.h"

static void deep_sleep(uint64_t us, const char* reason) {
    Serial.printf("[main] sleep %llus (%s)\n",
                  (unsigned long long)(us / 1000000ULL), reason);
    Serial.flush();
    WiFi.disconnect(true, true);
    EPD_7IN3E_Sleep();
    esp_sleep_enable_timer_wakeup(us);
    esp_deep_sleep_start();
}

void setup() {
    Serial.begin(115200);
    delay(50);
    Serial.println("\n[main] wakeup");

    EPD_7IN3E_InitPins(PIN_CS, PIN_DC, PIN_RST, PIN_BUSY);
    EPD_7IN3E_Init();

    if (!wifi_connect()) {
        deep_sleep(ERROR_SLEEP_US, "wifi-fail");
    }
    if (!stream_image_to_display()) {
        deep_sleep(ERROR_SLEEP_US, "http-fail");
    }
    deep_sleep(SLEEP_US, "ok");
}

void loop() { /* nicht erreicht */ }
