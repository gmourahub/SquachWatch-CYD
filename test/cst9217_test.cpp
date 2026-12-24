// SquachWatch-CYD — the CST9217's touch report, off the device.
//
// A mirrored axis or a wrong border puts every tap somewhere plausible and
// wrong, so the glass-to-window arithmetic is pinned here.
#include "test_util.h"
#include "cst9217_touch.h"
#include <cstring>

using namespace Cst9217;

// A one-finger report for a point on the glass as the eye sees it.
static void report(uint8_t* r, int gx, int gy) {
    const int rx = GLASS - 1 - gx, ry = GLASS - 1 - gy;
    memset(r, 0, REPORT_LEN);
    r[0] = 0x06;
    r[1] = (uint8_t)(rx >> 4);
    r[2] = (uint8_t)(ry >> 4);
    r[3] = (uint8_t)(((rx & 0x0F) << 4) | (ry & 0x0F));
    r[5] = 1;
    r[6] = ACK;
}

static bool lands(int gx, int gy, int wantX, int wantY) {
    uint8_t r[REPORT_LEN];
    uint16_t x = 999, y = 999;
    report(r, gx, gy);
    return decode(r, x, y) && x == wantX && y == wantY;
}

static bool refused(const uint8_t* r) {
    uint16_t x, y;
    return !decode(r, x, y);
}

int main() {
    ck("window's top left",     lands(WIN_X, WIN_Y, 0, 0));
    ck("window's top right",    lands(WIN_X + 239, WIN_Y, 239, 0));
    ck("window's bottom left",  lands(WIN_X, WIN_Y + 319, 0, 319));
    ck("window's bottom right", lands(WIN_X + 239, WIN_Y + 319, 239, 319));
    ck("the middle",            lands(232, 232, 120, 160));

    uint8_t r[REPORT_LEN];
    report(r, WIN_X - 1, 232);         ck("border, left",   refused(r));
    report(r, WIN_X + WIN_W, 232);     ck("border, right",  refused(r));
    report(r, 232, WIN_Y - 1);         ck("border, top",    refused(r));
    report(r, 232, WIN_Y + WIN_H);     ck("border, bottom", refused(r));

    report(r, 232, 232); r[0] = 0x00;  ck("finger up",       refused(r));
    report(r, 232, 232); r[5] = 0;     ck("no fingers",      refused(r));
    report(r, 232, 232); r[5] = 3;     ck("too many fingers", refused(r));
    report(r, 232, 232); r[6] = 0x00;  ck("not acknowledged", refused(r));
    memset(r, 0xFF, sizeof r);         ck("a dead bus",      refused(r));
    return report();
}
