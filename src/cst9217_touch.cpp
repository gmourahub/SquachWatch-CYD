// SquachWatch-CYD — the CST9217 over I2C. See cst9217_touch.h.
#include "cst9217_touch.h"
#if defined(WS_AMOLED_175)
#include <Arduino.h>
#include <Wire.h>
#include "st77922_qspi.h"

namespace Cst9217 {

static_assert(WIN_W == St77922::PANEL_W && WIN_H == St77922::PANEL_H && WIN_X == St77922::WINDOW_X &&
              WIN_Y == St77922::WINDOW_Y && GLASS == St77922::GLASS_W && GLASS == St77922::GLASS_H,
              "the touch window is not the one the panel draws in");

static const uint16_t REG_REPORT = 0xD000, REG_INFO_MODE = 0xD101, REG_CHECK = 0xD1FC, REG_CHIP = 0xD204;
static const uint32_t HOLD_MS = 60;     // a finger outlives this much silence between reports

static bool s_up = false;

static bool readRegs(uint16_t reg, uint8_t* out, size_t n) {
    Wire.beginTransmission(ADDR);
    Wire.write((uint8_t)(reg >> 8));
    Wire.write((uint8_t)reg);
    if (Wire.endTransmission() != 0) return false;
    if (Wire.requestFrom((uint16_t)ADDR, n) != n) return false;
    for (size_t i = 0; i < n; i++) out[i] = (uint8_t)Wire.read();
    return true;
}

void begin(int sda, int scl, int rst) {
    Wire.begin(sda, scl, 100000);
    pinMode(rst, OUTPUT);
    digitalWrite(rst, LOW);
    delay(10);
    digitalWrite(rst, HIGH);
    delay(30);
    Wire.beginTransmission(ADDR);
    Wire.write((uint8_t)(REG_INFO_MODE >> 8));
    Wire.write((uint8_t)REG_INFO_MODE);
    if (Wire.endTransmission() != 0) return;
    delay(10);
    uint8_t check[4], chip[4];
    if (!readRegs(REG_CHECK, check, sizeof check) || !readRegs(REG_CHIP, chip, sizeof chip)) return;
    const uint16_t id = (uint16_t)((chip[3] << 8) | chip[2]);
    s_up = check[3] == 0xCA && check[2] == 0xCA && id == 0x9217;
    Serial.printf("[touch] CST9217: chip %04X, check %02X%02X\n", id, check[3], check[2]);
}

bool probe() { return s_up; }

bool read(uint16_t& x, uint16_t& y) {
    static uint32_t s_nextTry = 0, s_seenAt = 0;
    static uint16_t s_x = 0, s_y = 0;
    static bool     s_down = false;
    if (!s_up) return false;
    const uint32_t now = millis();
    if ((int32_t)(now - s_nextTry) >= 0) {
        uint8_t r[REPORT_LEN];
        if (readRegs(REG_REPORT, r, sizeof r)) {
            s_nextTry = now;   // keeps up with millis(): 25 days behind, the test above turns false
            // The chip holds a report until it is acknowledged.
            Wire.beginTransmission(ADDR);
            Wire.write((uint8_t)(REG_REPORT >> 8));
            Wire.write((uint8_t)REG_REPORT);
            Wire.write(ACK);
            Wire.endTransmission();
            if (decode(r, s_x, s_y)) { s_down = true; s_seenAt = now; }
        } else {
            s_nextTry = now + 50;   // the Wire library logs every refusal
        }
    }
    if (s_down && now - s_seenAt > HOLD_MS) s_down = false;
    x = s_x; y = s_y;
    return s_down;
}

}  // namespace Cst9217
#endif  // WS_AMOLED_175
