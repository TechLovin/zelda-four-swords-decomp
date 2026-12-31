// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 pad_0x0[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 pad_0x18[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 pad_0x48[0x238 - 0x48];
    /* 0x238 */ s32 mState;
    /* 0x23C */ u8 pad_0x23C[0x25C - 0x23C];
    /* 0x25C */ s32 mFrameTimer;
    /* 0x260 */ u8 pad_0x260[0x264 - 0x260];
    /* 0x264 */ s32 mFrame;
    /* 0x268 */ s32 mFrameIndex;
    /* 0x26C */ u8 pad_0x26C[0x270 - 0x26C];
    /* 0x270 */ const s8* mFrameDurations; // ends with a negative value
    /* 0x274 */ const s8* mFrames;
} UnkActor;

extern const f32 lbl_80542B0C;
extern const f32 lbl_80542BCC; // 2.76923f
extern const f32 lbl_80542BD0;

s32 fn_801CD664(s32 max); /* random integer in [0, max) */

void fn_80364F60(UnkActor* self) {
    s32 prevFrame;
    s32 frame;

    if (self->mState == 5) {
        return;
    }

    prevFrame = self->mFrame;
    if (self->mFrameTimer == 0) {
        self->mFrameIndex++;
        if (self->mFrameDurations[self->mFrameIndex] < 0) {
            self->mFrameIndex = 0;
        }
        self->mFrameTimer = self->mFrameDurations[self->mFrameIndex];
        self->mFrame = self->mFrames[self->mFrameIndex];
    }

    frame = self->mFrame;
    if (prevFrame != frame && self->mState >= 4 && self->mState <= 7 && frame == 0) {
        self->mFrameTimer += fn_801CD664(5) * 6;
    }

    if (self->mState == 0x1D || self->mState == 0x1E) {
        if (self->mFrameIndex == 2) {
            if (self->mFrameTimer == 12) {
                self->mVelocity.z = lbl_80542BCC;
            } else {
                self->mVelocity.z -= lbl_80542BD0;
            }
            self->mPos.z += self->mVelocity.z;
        } else {
            self->mPos.z = lbl_80542B0C;
            self->mVelocity.z = lbl_80542B0C;
        }
    }
}
