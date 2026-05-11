/*****************************************************************************
* | File        :   EPD_7in3e.h
* | Author      :   Waveshare team (ESP32-Portierung: dieses Projekt)
* | Function    :   7.3inch e-Paper (E) Spectra-6 Treiber, ESP32-Arduino
* -----------------------------------------------------------------------------
* Original-Init/Befehlssequenz von Waveshare (RPi-C-Version) unverändert
* übernommen. Hardware-Abstraktion (DEV_*) auf Arduino-ESP32 portiert.
******************************************************************************/
#ifndef __EPD_7IN3E_H_
#define __EPD_7IN3E_H_

#include <Arduino.h>

typedef uint8_t  UBYTE;
typedef uint16_t UWORD;

// Display-Auflösung
#define EPD_7IN3E_WIDTH       800
#define EPD_7IN3E_HEIGHT      480

/**********************************
Farbindex (Hardware-Werte Spectra 6)
**********************************/
#define EPD_7IN3E_BLACK   0x0
#define EPD_7IN3E_WHITE   0x1
#define EPD_7IN3E_YELLOW  0x2
#define EPD_7IN3E_RED     0x3
// 0x4 = ORANGE, vom Hersteller reserviert
#define EPD_7IN3E_BLUE    0x5
#define EPD_7IN3E_GREEN   0x6

// Pin-Konfiguration & SPI initialisieren. Muss vor EPD_7IN3E_Init() laufen.
void EPD_7IN3E_InitPins(int cs, int dc, int rst, int busy);

void EPD_7IN3E_Init(void);
void EPD_7IN3E_Clear(UBYTE color);
void EPD_7IN3E_Show7Block(void);
void EPD_7IN3E_Show(void);
void EPD_7IN3E_Display(UBYTE *Image);
void EPD_7IN3E_DisplayPart(const UBYTE *Image, UWORD xstart, UWORD ystart, UWORD image_width, UWORD image_heigh);
void EPD_7IN3E_Sleep(void);

// Streaming-API: Bild byteweise direkt zum Display senden, ohne 192-KB-Puffer.
void EPD_7IN3E_StreamBegin(void);                 // Sendet 0x10 (DATA_START)
void EPD_7IN3E_StreamWrite(const UBYTE* buf, size_t len);
void EPD_7IN3E_StreamEnd(void);                   // TurnOnDisplay-Sequenz

#endif
