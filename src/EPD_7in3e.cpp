/*****************************************************************************
* | File        :   EPD_7in3e.cpp
* | Function    :   7.3inch e-Paper (E) Spectra-6 Treiber, ESP32-Arduino
* -----------------------------------------------------------------------------
* Original Waveshare-Init-/Befehlssequenz unverändert. Nur die Hardware-
* Abstraktion (DEV_Digital_*, DEV_SPI_*, DEV_Delay_*) wurde gegen Arduino-
* ESP32-Aufrufe getauscht. SPI: VSPI default (CLK=18, MOSI=23), CS via GPIO.
******************************************************************************/
#include "EPD_7in3e.h"
#include <SPI.h>

// HAL-State (Pins werden über EPD_7IN3E_InitPins gesetzt)
static int s_cs   = 5;
static int s_dc   = 17;
static int s_rst  = 16;
static int s_busy = 4;

// SPI mit 4 MHz starten (laut Plan, höher später möglich).
static SPISettings s_spi_settings(4000000, MSBFIRST, SPI_MODE0);

static inline void DEV_Digital_Write(int pin, int val) { digitalWrite(pin, val ? HIGH : LOW); }
static inline int  DEV_Digital_Read(int pin)           { return digitalRead(pin); }
static inline void DEV_Delay_ms(unsigned int ms)       { delay(ms); }

static inline void DEV_SPI_WriteByte(UBYTE b) {
    SPI.beginTransaction(s_spi_settings);
    SPI.transfer(b);
    SPI.endTransaction();
}

void EPD_7IN3E_InitPins(int cs, int dc, int rst, int busy) {
    s_cs = cs; s_dc = dc; s_rst = rst; s_busy = busy;
    pinMode(s_cs,  OUTPUT);
    pinMode(s_dc,  OUTPUT);
    pinMode(s_rst, OUTPUT);
    pinMode(s_busy, INPUT);
    digitalWrite(s_cs, HIGH);
    digitalWrite(s_dc, LOW);
    digitalWrite(s_rst, HIGH);
    SPI.begin(); // VSPI default: SCK=18, MISO=19, MOSI=23
}

static void EPD_7IN3E_Reset(void)
{
    DEV_Digital_Write(s_rst, 1);
    DEV_Delay_ms(20);
    DEV_Digital_Write(s_rst, 0);
    DEV_Delay_ms(2);
    DEV_Digital_Write(s_rst, 1);
    DEV_Delay_ms(20);
}

static void EPD_7IN3E_SendCommand(UBYTE Reg)
{
    DEV_Digital_Write(s_dc, 0);
    DEV_Digital_Write(s_cs, 0);
    DEV_SPI_WriteByte(Reg);
    DEV_Digital_Write(s_cs, 1);
}

static void EPD_7IN3E_SendData(UBYTE Data)
{
    DEV_Digital_Write(s_dc, 1);
    DEV_Digital_Write(s_cs, 0);
    DEV_SPI_WriteByte(Data);
    DEV_Digital_Write(s_cs, 1);
}

// BUSY ist HIGH = idle, LOW = busy beim 7in3e.
static void EPD_7IN3E_ReadBusyH(void)
{
    while (!DEV_Digital_Read(s_busy)) {
        DEV_Delay_ms(1);
    }
}

static void EPD_7IN3E_TurnOnDisplay(void)
{
    EPD_7IN3E_SendCommand(0x04); // POWER_ON
    EPD_7IN3E_ReadBusyH();

    EPD_7IN3E_SendCommand(0x06);
    EPD_7IN3E_SendData(0x6F);
    EPD_7IN3E_SendData(0x1F);
    EPD_7IN3E_SendData(0x17);
    EPD_7IN3E_SendData(0x49);

    EPD_7IN3E_SendCommand(0x12); // DISPLAY_REFRESH
    EPD_7IN3E_SendData(0x00);
    EPD_7IN3E_ReadBusyH();

    EPD_7IN3E_SendCommand(0x02); // POWER_OFF
    EPD_7IN3E_SendData(0x00);
    EPD_7IN3E_ReadBusyH();
}

void EPD_7IN3E_Init(void)
{
    EPD_7IN3E_Reset();
    EPD_7IN3E_ReadBusyH();
    DEV_Delay_ms(30);

    EPD_7IN3E_SendCommand(0xAA); // CMDH
    EPD_7IN3E_SendData(0x49);
    EPD_7IN3E_SendData(0x55);
    EPD_7IN3E_SendData(0x20);
    EPD_7IN3E_SendData(0x08);
    EPD_7IN3E_SendData(0x09);
    EPD_7IN3E_SendData(0x18);

    EPD_7IN3E_SendCommand(0x01);
    EPD_7IN3E_SendData(0x3F);

    EPD_7IN3E_SendCommand(0x00);
    EPD_7IN3E_SendData(0x5F);
    EPD_7IN3E_SendData(0x69);

    EPD_7IN3E_SendCommand(0x03);
    EPD_7IN3E_SendData(0x00);
    EPD_7IN3E_SendData(0x54);
    EPD_7IN3E_SendData(0x00);
    EPD_7IN3E_SendData(0x44);

    EPD_7IN3E_SendCommand(0x05);
    EPD_7IN3E_SendData(0x40);
    EPD_7IN3E_SendData(0x1F);
    EPD_7IN3E_SendData(0x1F);
    EPD_7IN3E_SendData(0x2C);

    EPD_7IN3E_SendCommand(0x06);
    EPD_7IN3E_SendData(0x6F);
    EPD_7IN3E_SendData(0x1F);
    EPD_7IN3E_SendData(0x17);
    EPD_7IN3E_SendData(0x49);

    EPD_7IN3E_SendCommand(0x08);
    EPD_7IN3E_SendData(0x6F);
    EPD_7IN3E_SendData(0x1F);
    EPD_7IN3E_SendData(0x1F);
    EPD_7IN3E_SendData(0x22);

    EPD_7IN3E_SendCommand(0x30);
    EPD_7IN3E_SendData(0x03);

    EPD_7IN3E_SendCommand(0x50);
    EPD_7IN3E_SendData(0x3F);

    EPD_7IN3E_SendCommand(0x60);
    EPD_7IN3E_SendData(0x02);
    EPD_7IN3E_SendData(0x00);

    EPD_7IN3E_SendCommand(0x61);
    EPD_7IN3E_SendData(0x03);
    EPD_7IN3E_SendData(0x20);
    EPD_7IN3E_SendData(0x01);
    EPD_7IN3E_SendData(0xE0);

    EPD_7IN3E_SendCommand(0x84);
    EPD_7IN3E_SendData(0x01);

    EPD_7IN3E_SendCommand(0xE3);
    EPD_7IN3E_SendData(0x2F);

    EPD_7IN3E_SendCommand(0x04); // PWR on
    EPD_7IN3E_ReadBusyH();
}

void EPD_7IN3E_Clear(UBYTE color)
{
    UWORD Width  = (EPD_7IN3E_WIDTH % 2 == 0) ? (EPD_7IN3E_WIDTH / 2) : (EPD_7IN3E_WIDTH / 2 + 1);
    UWORD Height = EPD_7IN3E_HEIGHT;

    EPD_7IN3E_SendCommand(0x10);
    for (UWORD j = 0; j < Height; j++) {
        for (UWORD i = 0; i < Width; i++) {
            EPD_7IN3E_SendData((color << 4) | color);
        }
    }
    EPD_7IN3E_TurnOnDisplay();
}

void EPD_7IN3E_Show7Block(void)
{
    unsigned char const Color_seven[6] =
        {EPD_7IN3E_BLACK, EPD_7IN3E_YELLOW, EPD_7IN3E_RED, EPD_7IN3E_BLUE, EPD_7IN3E_GREEN, EPD_7IN3E_WHITE};

    EPD_7IN3E_SendCommand(0x10);
    for (unsigned long k = 0; k < 6; k++) {
        for (unsigned long j = 0; j < 20000; j++) {
            EPD_7IN3E_SendData((Color_seven[k] << 4) | Color_seven[k]);
        }
    }
    EPD_7IN3E_TurnOnDisplay();
}

void EPD_7IN3E_Show(void)
{
    unsigned char const Color_seven[6] =
        {EPD_7IN3E_BLACK, EPD_7IN3E_YELLOW, EPD_7IN3E_RED, EPD_7IN3E_BLUE, EPD_7IN3E_GREEN, EPD_7IN3E_WHITE};

    UWORD Width  = (EPD_7IN3E_WIDTH % 2 == 0) ? (EPD_7IN3E_WIDTH / 2) : (EPD_7IN3E_WIDTH / 2 + 1);
    UWORD Height = EPD_7IN3E_HEIGHT;
    unsigned long k = 0, o = 0;

    EPD_7IN3E_SendCommand(0x10);
    for (UWORD j = 0; j < Height; j++) {
        if ((j > 10) && (j < 50)) {
            for (UWORD i = 0; i < Width; i++) {
                EPD_7IN3E_SendData((Color_seven[0] << 4) | Color_seven[0]);
            }
        } else if (o < Height / 2) {
            for (UWORD i = 0; i < Width; i++) {
                EPD_7IN3E_SendData((Color_seven[0] << 4) | Color_seven[0]);
            }
        } else {
            for (UWORD i = 0; i < Width; i++) {
                EPD_7IN3E_SendData((Color_seven[k] << 4) | Color_seven[k]);
            }
            k++;
            if (k >= 6) k = 0;
        }
        o++;
        if (o >= Height) o = 0;
    }
    EPD_7IN3E_TurnOnDisplay();
}

void EPD_7IN3E_Display(UBYTE *Image)
{
    UWORD Width  = (EPD_7IN3E_WIDTH % 2 == 0) ? (EPD_7IN3E_WIDTH / 2) : (EPD_7IN3E_WIDTH / 2 + 1);
    UWORD Height = EPD_7IN3E_HEIGHT;

    EPD_7IN3E_SendCommand(0x10);
    for (UWORD j = 0; j < Height; j++) {
        for (UWORD i = 0; i < Width; i++) {
            EPD_7IN3E_SendData(Image[i + j * Width]);
        }
    }
    EPD_7IN3E_TurnOnDisplay();
}

void EPD_7IN3E_DisplayPart(const UBYTE *Image, UWORD xstart, UWORD ystart, UWORD image_width, UWORD image_heigh)
{
    UWORD Width  = (EPD_7IN3E_WIDTH % 2 == 0) ? (EPD_7IN3E_WIDTH / 2) : (EPD_7IN3E_WIDTH / 2 + 1);
    UWORD Height = EPD_7IN3E_HEIGHT;

    EPD_7IN3E_SendCommand(0x10);
    for (unsigned long i = 0; i < Height; i++) {
        for (unsigned long j = 0; j < Width; j++) {
            if (i < image_heigh + ystart && i >= ystart && j < (image_width + xstart) / 2 && j >= xstart / 2) {
                EPD_7IN3E_SendData(Image[(j - xstart / 2) + (image_width / 2 * (i - ystart))]);
            } else {
                EPD_7IN3E_SendData(0x11);
            }
        }
    }
    EPD_7IN3E_TurnOnDisplay();
}

void EPD_7IN3E_Sleep(void)
{
    EPD_7IN3E_SendCommand(0x02); // POWER_OFF
    EPD_7IN3E_SendData(0x00);
    EPD_7IN3E_ReadBusyH();

    EPD_7IN3E_SendCommand(0x07); // DEEP_SLEEP
    EPD_7IN3E_SendData(0xA5);
}

// --- Streaming-API für chunk-weisen HTTP-Transfer (Phase 3) ---

void EPD_7IN3E_StreamBegin(void)
{
    EPD_7IN3E_SendCommand(0x10); // DATA_START
}

void EPD_7IN3E_StreamWrite(const UBYTE* buf, size_t len)
{
    for (size_t i = 0; i < len; i++) {
        EPD_7IN3E_SendData(buf[i]);
    }
}

void EPD_7IN3E_StreamEnd(void)
{
    EPD_7IN3E_TurnOnDisplay();
}
