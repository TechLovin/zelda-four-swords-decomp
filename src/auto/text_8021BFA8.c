/* Functions from 0x8021BFA8 to 0x8021C090, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkAnim_8021BFA8 {
    /* 0x0 */ s32 mFrame;
    /* 0x4 */ s32 mIndex; // index in the frame table
    /* 0x8 */ s32 mTimer;
} UnkAnim_8021BFA8;

extern const u8 lbl_8053FCE0[4]; // frames, looping
extern const u8 lbl_8053FCE4[5]; // frames, stopping at the last one
extern const u8 lbl_8053FCEC[5]; // durations of the lbl_8053FCE4 frames

s32 fn_8021BFA8(UnkAnim_8021BFA8* self) {
    self->mTimer++;
    if (self->mTimer >= lbl_8053FCEC[self->mIndex]) {
        self->mTimer = 0;
        self->mIndex++;
        if (self->mIndex >= sizeof(lbl_8053FCE4) / sizeof(lbl_8053FCE4[0])) {
            self->mIndex--;
        }
    }
    self->mFrame = lbl_8053FCE4[self->mIndex];
    return self->mFrame;
}

void fn_8021C00C(UnkAnim_8021BFA8* self) {
    self->mFrame = 3;
    self->mIndex = 0;
    self->mTimer = 0;
}

s32 fn_8021C024(UnkAnim_8021BFA8* self) {
    self->mTimer++;
    if (self->mTimer >= 7) {
        self->mTimer = 0;
        self->mIndex++;
        if (self->mIndex >= sizeof(lbl_8053FCE0) / sizeof(lbl_8053FCE0[0])) {
            self->mIndex = 0;
        }
    }
    self->mFrame = lbl_8053FCE0[self->mIndex];
    return self->mFrame;
}

void fn_8021C078(UnkAnim_8021BFA8* self) {
    self->mFrame = 12;
    self->mIndex = 0;
    self->mTimer = 0;
}

