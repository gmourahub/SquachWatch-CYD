# Waveshare ESP32-S3-Touch-AMOLED-1.75 (`ws-amoled-175`)

A round 1.75" AMOLED, 466×466, on an ESP32-S3R8 with 16 MB of flash and 8 MB
of PSRAM. **BETA: it runs on the board, and is still being tested.** Covers
the standard board (31261) and the -B in its case (31262). The -G (31264) should
run the same build, without its GPS.

The app draws its usual 320×240 in the middle of the circle, with black round
it. That rectangle is 400 pixels corner to corner, so all of it is inside the
466-pixel circle. The picture comes out about 3 × 2.3 cm.

## Build and flash

```
pio run -e ws-amoled-175 -t upload
```

If the upload does not start, hold **BOOT** while plugging in the USB cable,
then try again. Logs come out of the native USB at 115200.

To go back to the maker's firmware, Waveshare keeps the factory image in the
`firmware/` folder of
[its repository](https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.75).

## State

| Part | State |
|---|---|
| Screen and touch | Work on the board |
| Wi-Fi and Bluetooth detection | Work on the board: 2.4 GHz only, like every ESP32-S3 |
| Brightness, the four rotations, SPECTRUM | Written, not checked on the board yet |
| microSD, battery, speaker | Not yet |
| Motion sensor, clock chip, microphones, buttons, GPS (-G) | Not supported |

An AMOLED can burn in under a picture that never changes. Keep BRIGHTNESS
moderate and let the screen dim when it is idle.

## Pins

From Waveshare's schematic. Their `pin_config.h` lists the codec's master clock
as both 16 and 42; the schematic says 42.

| Part | Pins |
|---|---|
| CO5300 display, QSPI at 40 MHz | D0–D3 = 4, 5, 6, 7 · SCLK 38 · CS 12 · RST 39 · TE 13 |
| CST9217 touch, I2C 0x5A | SDA 15 · SCL 14 · INT 11 · RST 40 |
| microSD, SDMMC 1-bit | CLK 2 · CMD 1 · D0 3 · CS/D3 41 |
| ES8311 codec, I2S | MCLK 42 · BCLK 9 · WS 45 · DOUT 8 · DIN 10 · amp enable 46 (high) |
| AXP2101, PCF85063, QMI8658, TCA9554 | The touch's I2C bus |

There is no backlight pin: brightness is the panel's register `0x51`. The
display and touch run from the main 3.3 V rail, so the AXP2101 needs no setup.
