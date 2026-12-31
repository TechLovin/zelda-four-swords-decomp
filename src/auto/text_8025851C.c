// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect;

typedef struct UnkTarget_8025851C {
    /* 0x00 */ u8 unk_0x0[0x4];
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ u8 unk_0x8[0x4];
    /* 0x0C */ f32 mPosX;
    /* 0x10 */ f32 mPosY;
    /* 0x14 */ u8 unk_0x14[0x4C];
    /* 0x60 */ UnkRect mRect;
} UnkTarget_8025851C;

typedef struct UnkActor_8025851C {
    /* 0x000 */ u8 unk_0x0[0x510];
    /* 0x510 */ UnkRect mTargetRects[3];
    /* 0x540 */ u8 unk_0x540[0x5CC];
    /* 0xB0C */ s32 mTargetIds[3];
    /* 0xB18 */ u8 unk_0xB18[0x34];
    /* 0xB4C */ s32 unk_0xB4C[3];
} UnkActor_8025851C;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
