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

static inline u8 roundToU8(f32 value) {
    return value + (value > lbl_8053F6FC ? lbl_8053F6F4 : lbl_8053F6F8);
}

static inline u8 minU8(u8 value, u8 max) {
    return value > max ? max : value;
}

static inline void UnkTimer_updateDigits(UnkTimer* timer) {
    if (timer->unk_0x0 == 0) {
        timer->seconds = minU8(timer->frames / 60, 119);
        timer->hundredths = minU8(roundToU8(lbl_8053F6F0 * (timer->frames % 60 * 100)), 99);
    }
}

void fn_801ED458(UnkTimer* timer, u8 arg1) {
    if (timer->unk_0x0 == 0) {
        timer->frames++;
        if (timer->frames >= 7200) {
            timer->unk_0x0 = 1;
            timer->frames = 7200;
            timer->seconds = 119;
            timer->hundredths = 99;
        } else if (timer->unk_0x0 == 0) {
            UnkTimer_updateDigits(timer);
            if (timer->hundredths % 10 != 9) {
                timer->hundredths += arg1 % 2;
            }
        }
    }
}
