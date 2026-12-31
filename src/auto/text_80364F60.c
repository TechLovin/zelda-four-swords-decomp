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
