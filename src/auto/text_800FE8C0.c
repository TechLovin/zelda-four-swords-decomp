/* Functions from 0x800FE8C0 to 0x800FEB78, found by decomp-toolkit. */
#include "common.h"

#pragma exceptions on

typedef struct UnkAnim {
    /* 0x00 */ s32 mAnim;
    /* 0x04 */ s32 mPrevAnim;
    /* 0x08 */ s32 mFrame;
    /* 0x0C */ s8 mDirection;
    /* 0x0D */ u8 mIndex;
    /* 0x10 */ s32 mTimer;
    /* 0x14 */ u32 mFlags;
} UnkAnim; // size: 0x18

// Starts the animation from its first step when it changed.
static inline void UnkAnim_checkChange(UnkAnim* self) {
    s32 anim = self->mAnim;

    if (anim != self->mPrevAnim) {
        self->mPrevAnim = anim;
        self->mTimer = 0;
        self->mIndex = 0;
        self->mFlags &= ~0x20;
    }
}

void fn_800FE8C0(UnkAnim* self) {
    // First frame of each animation by direction, and how long each step lasts.
    // A duration list ends with 0xFF (start again) or 0xFE (stay on the last step).
    static const s32 lbl_80463AA0[4] = { 0x3C, 0x3D, 0x3E, 0x3F };
    static const u8 lbl_8053C0E0[] = { 10, 0xFF };

    static const s32 lbl_80463AB0[4] = { 0, 8, 0x10, 0x18 };
    static const u8 lbl_80463AC0[] = { 3, 3, 3, 3, 3, 3, 3, 3, 0xFF };

    static const s32 lbl_80463ACC[4] = { 0x20, 0x27, 0x2E, 0x35 };
    static const u8 lbl_8053C0E4[] = { 1, 1, 1, 2, 1, 1, 1, 0xFE };

    static const s32 lbl_80463ADC[4] = { 0x252, 0x256, 0x25A, 0x25E };
    static const u8 lbl_8053C0EC[] = { 1, 4, 1, 2, 0xFE };

    static const s32 lbl_80463AEC[4] = { 0xF1, 0xF9, 0x101, 0x109 };
    static const u8 lbl_80463AFC[] = { 3, 6, 6, 3, 3, 3, 6, 80, 3, 0xFE };
    static const u8 lbl_80463B08[] = { 0, 1, 2, 3, 4, 5, 6, 7, 0 };

    static const s32 lbl_80463B14[4] = { 0xA7, 0xAB, 0xAF, 0xB3 };
    static const u8 lbl_8053C0F4[] = { 4, 4, 4, 30, 0xFE };

    static const u8 lbl_80463B24[4][12] = {
        { 8, 9, 10, 0, 1, 2, 3, 4, 5, 6, 7, 11 },
        { 12, 13, 14, 4, 5, 6, 7, 0, 1, 2, 3, 15 },
        { 16, 17, 18, 2, 3, 4, 5, 6, 7, 0, 1, 19 },
        { 20, 21, 22, 6, 7, 0, 1, 2, 3, 4, 5, 23 },
    };
    static const u8 lbl_80463B54[] = { 4, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0xFE };

    static const u8 lbl_8053C0FC[] = { 10, 6, 10, 6, 0xFF };
    static const u8 lbl_8053C104[] = { 0, 1, 2, 1 };

    static const u8 lbl_8053C108[] = { 12, 2, 60, 0xFE };

    static const s32 lbl_80463B64[4] = { 0x6F, 0x77, 0x7F, 0x87 };
    static const u8 lbl_8053C10C[] = { 25, 0xFE };

    const u8* durations;

    if (self->mAnim != self->mPrevAnim) {
        self->mPrevAnim = self->mAnim;
        self->mTimer = 0;
        self->mIndex = 0;
        self->mFlags &= ~0x20;
    }

    durations = NULL;
    switch (self->mAnim) {
    case 0:
        self->mFrame = lbl_80463AA0[self->mDirection];
        durations = &lbl_8053C0E0[self->mIndex];
        self->mFrame += self->mIndex;
        break;
    case 1:
        self->mFrame = lbl_80463AB0[self->mDirection];
        durations = &lbl_80463AC0[self->mIndex];
        self->mFrame += self->mIndex;
        break;
    case 2:
        self->mFrame = lbl_80463ACC[self->mDirection];
        durations = &lbl_8053C0E4[self->mIndex];
        self->mFrame += self->mIndex;
        break;
    case 3:
        self->mFrame = lbl_80463ADC[self->mDirection];
        durations = &lbl_8053C0EC[self->mIndex];
        self->mFrame += self->mIndex;
        break;
    case 4:
        self->mFrame = lbl_80463AEC[self->mDirection];
        durations = &lbl_80463AFC[self->mIndex];
        self->mFrame += lbl_80463B08[self->mIndex];
        break;
    case 5:
        self->mFrame = lbl_80463B14[self->mDirection];
        durations = &lbl_8053C0F4[self->mIndex];
        self->mFrame += self->mIndex;
        break;
    case 6:
        self->mFrame = lbl_80463B24[self->mDirection][self->mIndex] + 0x8F;
        durations = &lbl_80463B54[self->mIndex];
        break;
    case 7:
        self->mFrame = 0x36A;
        durations = &lbl_8053C0FC[self->mIndex];
        self->mFrame += lbl_8053C104[self->mIndex];
        break;
    case 8:
        self->mFrame = 0xE6;
        durations = &lbl_8053C108[self->mIndex];
        self->mFrame += self->mIndex;
        break;
    case 9:
        self->mFrame = lbl_80463B64[self->mDirection];
        durations = &lbl_8053C10C[self->mIndex];
        self->mFrame += self->mIndex;
        break;
    }

    if (self->mTimer == durations[0]) {
        self->mTimer = 0;
        self->mIndex++;
        if (durations[1] == 0xFF) {
            self->mIndex = 0;
        } else if (durations[1] == 0xFE) {
            self->mIndex--;
            self->mFlags |= 0x20;
        }
    }
    self->mTimer++;
}
