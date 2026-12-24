// SquachWatch-CYD — TFT_eSPI "user setup" for the Waveshare
// ESP32-S3-Touch-AMOLED-1.75. As on the Freenove 3.5" (see
// freenove_s3_35_user_setup.h for the whole story) TFT_eSPI is a TYPE only:
// the CO5300 is on a QSPI bus that st77922_qspi.cpp owns, and none of the
// pins below are ever touched.
//
// Pulled in via -include in platformio.ini's [env:ws-amoled-175].
#pragma once

#define USER_SETUP_INFO "SquachWatch-CYD / Waveshare ESP32-S3-Touch-AMOLED-1.75 / CO5300 over QSPI"

// A driver has to be named for the library to compile; nothing is sent to it.
#define ST7789_DRIVER
#define TFT_WIDTH   240   // the app's window, not the 466x466 glass
#define TFT_HEIGHT  320

#define TFT_MISO  -1
#define TFT_MOSI  -1
#define TFT_SCLK  -1
#define TFT_CS    -1
#define TFT_DC    -1
#define TFT_RST   -1

// The same fonts every other CYD build loads, and no more.
#define LOAD_GLCD
#define LOAD_FONT2
#define LOAD_FONT4
#define SMOOTH_FONT

// Unused: the panel's own clock is SQW_QSPI_HZ.
#define SPI_FREQUENCY         20000000
#define SPI_READ_FREQUENCY    20000000
