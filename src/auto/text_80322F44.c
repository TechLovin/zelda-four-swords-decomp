// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F;
    /* 0x80 */ u8 unk_0x80[0xB4 - 0x80];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

/* same object as in text_80323434.c */
typedef struct UnkActor_80322F44 {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x23C - 0x234];
    /* 0x23C */ s32 mPlayer;
    /* 0x240 */ u8 unk_0x240[0x248 - 0x240];
    /* 0x248 */ s32 mFrameTimer;
    /* 0x24C */ s32 mStepsLeft;
    /* 0x250 */ u8 unk_0x250[0x260 - 0x250];
    /* 0x260 */ s32 mStartDelay;
    /* 0x264 */ s32 mFrame;
    /* 0x268 */ s32 mStep;
    /* 0x26C */ u8 unk_0x26C[0x284 - 0x26C];
    /* 0x284 */ s32 unk_0x284;
    /* 0x288 */ s32 unk_0x288; /* row of lbl_80471784 */
    /* 0x28C */ u8 unk_0x28C[0x294 - 0x28C];
    /* 0x294 */ s32 unk_0x294; /* the frame it stops at */
    /* 0x298 */ u8 unk_0x298[0x2A6 - 0x298];
    /* 0x2A6 */ u8 mIsStarting;
    /* 0x2A7 */ u8 unk_0x2A7[0x2AD - 0x2A7];
    /* 0x2AD */ u8 unk_0x2AD;
    /* 0x2AE */ u8 unk_0x2AE[0x2B4 - 0x2AE];
    /* 0x2B4 */ s32 mTargetStep;
} UnkActor_80322F44;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern s32 lbl_80471784[][7]; /* frame sequences */
extern const f32 lbl_80541AEC; /* 1.0f */
extern const f32 lbl_80541B38; /* 7.0f */

u8 fn_8022F514(s32 player);
s32 fn_80236228(s32 player);

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_80541AEC;
}

void fn_80322F44(UnkActor_80322F44* self) {
    s32 max;
    s32 min;
    s32 own;
    s32 i;

    if (self->unk_0x284 == 0) {
        if (lbl_8053AAF8->unk_0x7E == 0) {
            self->unk_0x288 = 0;
        } else if (lbl_8053AAF8->unk_0x7F == 1) {
            own = max = min = fn_80236228(self->mPlayer);
            for (i = 0; i < 4; i++) {
                if (!fn_8022F514(i)) {
                    if (max < fn_80236228(i)) {
                        max = fn_80236228(i);
                    }
                    if (min > fn_80236228(i)) {
                        min = fn_80236228(i);
                    }
                }
            }
            if (max == own) {
                self->unk_0x288 = 1;
            } else if (min == own) {
                self->unk_0x288 = 3;
                if (max - own >= 500) {
                    self->unk_0x2AD = 1;
                }
            } else {
                self->unk_0x288 = 2;
                if (max - own >= 500) {
                    self->unk_0x2AD = 1;
                }
            }
        } else {
            self->unk_0x288 = 4;
        }
    } else if (self->unk_0x284 == 1) {
        self->unk_0x288 = 5;
    } else {
        self->unk_0x288 = 5;
    }

    self->mState = 2;
    if (self->unk_0x284 == 0) {
        self->mTargetStep = (s32)(lbl_80541B38 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) % 7;
    } else if (self->unk_0x284 == 1) {
        self->mTargetStep = (s32)(lbl_80541B38 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) % 7;
    } else {
        self->mTargetStep = self->unk_0x284;
    }
    self->unk_0x294 = lbl_80471784[self->unk_0x288][self->mTargetStep];

    if (lbl_8053AAF8->unk_0x7F == 0) {
        self->mStartDelay = 20;
    } else {
        self->mStepsLeft = (s32)(lbl_80541B38 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) + 40;
        self->mStep = self->mTargetStep - self->mStepsLeft % 7;
        if (self->mStep < 0) {
            self->mStep += 7;
        }
        self->mFrame = lbl_80471784[self->unk_0x288][self->mStep];
        self->mFrameTimer = 5;
        self->mIsStarting = 0;
    }
}
