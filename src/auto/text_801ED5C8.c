// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkTimer {
    /* 0x0 */ u8 unk_0x0;
    /* 0x4 */ s32 frames;
    /* 0x8 */ u8 seconds;
    /* 0x9 */ u8 hundredths;
} UnkTimer; // size 0xC

extern const f32 lbl_8053F6F0; /* 1.0f / 60.0f */
extern const f32 lbl_8053F6F4; /* 0.5f */
extern const f32 lbl_8053F6F8; /* -0.5f */
extern const f32 lbl_8053F6FC; /* 0.0f */
extern const f32 lbl_8053F708; /* 1.0f */
extern const f32 lbl_8053F70C; /* 100.0f */

static inline u8 roundToU8(f32 value) {
    return value + (value > lbl_8053F6FC ? lbl_8053F6F4 : lbl_8053F6F8);
}

static inline u8 minU8(u8 value, u8 max) {
    return value > max ? max : value;
}

void fn_801ED5C8(UnkTimer* timer, f32 fraction) {
    if (lbl_8053F708 != fraction) {
        u8 running = TRUE;
        u8 hundredths;

        timer->frames--;
        if (timer->unk_0x0 == 0) {
            timer->seconds = minU8(timer->frames / 60, 119);
            timer->hundredths = minU8(roundToU8(lbl_8053F6F0 * (timer->frames % 60 * 100)), 99);
        }

        if (fraction > lbl_8053F708) {
            fraction = lbl_8053F708;
        } else if (fraction < lbl_8053F6FC) {
            fraction = lbl_8053F6FC;
        }

        hundredths = timer->hundredths;
        timer->hundredths = hundredths + roundToU8(lbl_8053F6F0 * (lbl_8053F70C * fraction));
        if (timer->hundredths > 99) {
            timer->hundredths -= 100;
            timer->seconds++;
            if (timer->seconds > 119) {
                timer->unk_0x0 = 1;
                timer->frames = 7200;
                timer->seconds = 119;
                timer->hundredths = 99;
                running = FALSE;
            }
        }

        if (running) {
            timer->frames++;
        }
    }
    timer->unk_0x0 = 1;
}
