/* Functions from 0x800FE8C0 to 0x800FEB78, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkAnim {
    /* 0x00 */ s32 mAnim;
    /* 0x04 */ s32 mPrevAnim;
    /* 0x08 */ s32 mFrame;
    /* 0x0C */ s8 mDirection;
    /* 0x0D */ u8 mIndex;
    /* 0x10 */ s32 mTimer;
    /* 0x14 */ u32 mFlags;
} UnkAnim; // size: 0x18

// First frame of each animation by direction, and how long each step lasts.
// A duration list ends with 0xFF (start again) or 0xFE (stay on the last step).
const s32 lbl_80463AA0[4] = { 0x3C, 0x3D, 0x3E, 0x3F };
const u8 lbl_8053C0E0[] = { 10, 0xFF };

const s32 lbl_80463AB0[4] = { 0, 8, 0x10, 0x18 };
const u8 lbl_80463AC0[] = { 3, 3, 3, 3, 3, 3, 3, 3, 0xFF };

const s32 lbl_80463ACC[4] = { 0x20, 0x27, 0x2E, 0x35 };
const u8 lbl_8053C0E4[] = { 1, 1, 1, 2, 1, 1, 1, 0xFE };

const s32 lbl_80463ADC[4] = { 0x252, 0x256, 0x25A, 0x25E };
const u8 lbl_8053C0EC[] = { 1, 4, 1, 2, 0xFE };

const s32 lbl_80463AEC[4] = { 0xF1, 0xF9, 0x101, 0x109 };
const u8 lbl_80463AFC[] = { 3, 6, 6, 3, 3, 3, 6, 80, 3, 0xFE };
const u8 lbl_80463B08[] = { 0, 1, 2, 3, 4, 5, 6, 7, 0 };

const s32 lbl_80463B14[4] = { 0xA7, 0xAB, 0xAF, 0xB3 };
const u8 lbl_8053C0F4[] = { 4, 4, 4, 30, 0xFE };

const u8 lbl_80463B24[4][12] = {
    { 8, 9, 10, 0, 1, 2, 3, 4, 5, 6, 7, 11 },
    { 12, 13, 14, 4, 5, 6, 7, 0, 1, 2, 3, 15 },
    { 16, 17, 18, 2, 3, 4, 5, 6, 7, 0, 1, 19 },
    { 20, 21, 22, 6, 7, 0, 1, 2, 3, 4, 5, 23 },
};
const u8 lbl_80463B54[] = { 4, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0xFE };

const u8 lbl_8053C0FC[] = { 10, 6, 10, 6, 0xFF };
const u8 lbl_8053C104[] = { 0, 1, 2, 1 };

const u8 lbl_8053C108[] = { 12, 2, 60, 0xFE };

const s32 lbl_80463B64[4] = { 0x6F, 0x77, 0x7F, 0x87 };
const u8 lbl_8053C10C[] = { 25, 0xFE };
