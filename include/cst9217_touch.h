// SquachWatch-CYD — the CST9217 touch controller of the Waveshare
// ESP32-S3-Touch-AMOLED-1.75, on I2C at 0x5A.
//
// Registers and report layout from the driver in Waveshare's own examples
// (SensorLib, TouchDrvCST92xx.cpp). It reports pixels of the 466x466 glass
// with both axes running backwards (their examples: setMirrorXY(true, true)).
// The app only has the 240x320 window in the middle (st77922_qspi.h), so a
// touch on the black border round it is no touch at all.
#pragma once
#include <stddef.h>
#include <stdint.h>

namespace Cst9217 {
    static const uint8_t ADDR = 0x5A;
    // The window: St77922's PANEL_W/H, GLASS_W/H and WINDOW_X/Y, repeated so
    // the host test needs no board. cst9217_touch.cpp asserts they agree.
    static const int16_t GLASS = 466;
    static const int16_t WIN_X = 112, WIN_Y = 72, WIN_W = 240, WIN_H = 320;

    static const size_t  REPORT_LEN = 15;    // two fingers' worth
    static const uint8_t ACK = 0xAB;

    // The first finger of a report, in window pixels. False when it is not a
    // valid report, the finger is up, or it is outside the window.
    inline bool decode(const uint8_t* r, uint16_t& x, uint16_t& y) {
        const uint8_t fingers = r[5] & 0x7F;
        if (r[6] != ACK || fingers < 1 || fingers > 2 || (r[0] & 0x0F) != 0x06) return false;
        const int16_t wx = (int16_t)(GLASS - 1 - ((r[1] << 4) | (r[3] >> 4))   - WIN_X);
        const int16_t wy = (int16_t)(GLASS - 1 - ((r[2] << 4) | (r[3] & 0x0F)) - WIN_Y);
        if (wx < 0 || wx >= WIN_W || wy < 0 || wy >= WIN_H) return false;
        x = (uint16_t)wx; y = (uint16_t)wy;
        return true;
    }

    // Starts I2C on these pins, resets the controller (active low) and asks
    // what it is. Once, from setup().
    void begin(int sda, int scl, int rst);
    // True if a CST9217 answered begin().
    bool probe();
    // True and fills x/y (window pixels, portrait) while a finger is down.
    bool read(uint16_t& x, uint16_t& y);
}
