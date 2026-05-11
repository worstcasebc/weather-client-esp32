#include <Arduino.h>
#include <HTTPClient.h>
#include <WiFiClient.h>
#include "config.h"
#include "EPD_7in3e.h"
#include "image_streamer.h"

bool stream_image_to_display() {
    HTTPClient http;
    http.setTimeout(HTTP_TIMEOUT_MS);
    if (!http.begin(IMAGE_URL)) {
        Serial.println("[http] begin failed");
        return false;
    }
    http.addHeader("Accept", "application/octet-stream");

    int code = http.GET();
    if (code != 200) {
        Serial.printf("[http] HTTP %d\n", code);
        http.end();
        return false;
    }

    int contentLen = http.getSize();
    if (contentLen >= 0 && contentLen != (int)IMAGE_SIZE) {
        Serial.printf("[http] WARN content-length=%d expected=%u\n",
                      contentLen, (unsigned)IMAGE_SIZE);
    }

    WiFiClient* stream = http.getStreamPtr();
    static uint8_t buf[HTTP_CHUNK_SIZE];

    EPD_7IN3E_StreamBegin();

    size_t total = 0;
    uint32_t lastProgress = millis();
    while (http.connected() && total < IMAGE_SIZE) {
        size_t avail = stream->available();
        if (avail == 0) {
            if (millis() - lastProgress > HTTP_TIMEOUT_MS) {
                Serial.println("[http] stall timeout");
                http.end();
                return false;
            }
            delay(2);
            continue;
        }
        size_t toRead = avail > sizeof(buf) ? sizeof(buf) : avail;
        if (toRead > IMAGE_SIZE - total) toRead = IMAGE_SIZE - total;
        int n = stream->readBytes(buf, toRead);
        if (n <= 0) { delay(2); continue; }
        EPD_7IN3E_StreamWrite(buf, (size_t)n);
        total += (size_t)n;
        lastProgress = millis();
    }

    http.end();

    if (total != IMAGE_SIZE) {
        Serial.printf("[http] short read total=%u expected=%u\n",
                      (unsigned)total, (unsigned)IMAGE_SIZE);
        return false;
    }
    EPD_7IN3E_StreamEnd();
    Serial.println("[http] image streamed ok");
    return true;
}
