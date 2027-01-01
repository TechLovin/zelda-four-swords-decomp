// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkActor_803226EC {
    /* 0x000 */ u8 unk_0x000[0x94];
    /* 0x094 */ u16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0x230 - 0x96];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mFrameTimer;
    /* 0x24C */ s32 mStepsLeft;
    /* 0x250 */ u8 unk_0x250[0x260 - 0x250];
    /* 0x260 */ s32 mStartDelay;
    /* 0x264 */ s32 mFrame;
    /* 0x268 */ s32 mStep;
    /* 0x26C */ u8 unk_0x26C[0x288 - 0x26C];
    /* 0x288 */ s32 unk_0x288; /* row of lbl_80471784 */
    /* 0x28C */ u8 unk_0x28C[0x2A6 - 0x28C];
    /* 0x2A6 */ u8 mIsStarting;
    /* 0x2A7 */ u8 unk_0x2A7[0x2B4 - 0x2A7];
    /* 0x2B4 */ s32 mTargetStep;
} UnkActor_803226EC;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern s32 lbl_80471760[]; /* frame durations while slowing down */
extern s32 lbl_80471784[][7]; /* frame sequences */
extern const f32 lbl_80541AEC; /* 1.0f */
extern const f32 lbl_80541B38;

void fn_801F0E34(UnkActor_803226EC* actor, u32 soundId, s32 arg2);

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

void fn_803226EC(UnkActor_803226EC* self) {
    if (self->mState == 0 || self->mState == 5 || self->mState == 6 || self->mState == 7 || self->mState == 8 ||
        self->unk_0x094 == 2) {
        if (self->mFrameTimer <= 0) {
            self->mFrame ^= 1;
            self->mFrameTimer = 10;
        }
    } else if (self->mState == 2) {
        if (self->mIsStarting == 1) {
            if (self->mStartDelay > 0) {
                if (self->mFrameTimer <= 0) {
                    self->mFrame ^= 1;
                    self->mFrameTimer = 10;
                }
                self->mStartDelay--;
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
        } else if (self->mFrameTimer <= 0) {
            if (self->mStepsLeft > 7) {
                self->mFrameTimer = 5;
            } else {
                if (self->mStepsLeft < 0) {
                    self->mStepsLeft = 0;
                }
                self->mFrameTimer = lbl_80471760[7 - self->mStepsLeft];
            }
            self->mStep++;
            self->mStep %= 7;
            self->mFrame = lbl_80471784[self->unk_0x288][self->mStep];
            fn_801F0E34(self, 0x3006A, 0);
            self->mStepsLeft--;
        }
    }

    if (self->mFrameTimer >= 0) {
        self->mFrameTimer--;
    }
}
