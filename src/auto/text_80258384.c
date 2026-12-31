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

typedef struct UnkTarget_80258384 {
    /* 0x00 */ u8 unk_0x0[0x4];
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ u8 unk_0x8[0x4];
    /* 0x0C */ f32 mPosX;
    /* 0x10 */ f32 mPosY;
    /* 0x14 */ u8 unk_0x14[0x4C];
    /* 0x60 */ UnkRect mRect;
} UnkTarget_80258384;

typedef struct UnkActor_80258384 {
    /* 0x000 */ u8 unk_0x0[0x550];
    /* 0x550 */ UnkRect mTargetRects[3];
    /* 0x580 */ u8 unk_0x580[0x59C];
    /* 0xB1C */ s32 mTargetIds[3];
    /* 0xB28 */ u8 unk_0xB28[0x34];
    /* 0xB5C */ s32 unk_0xB5C[3];
} UnkActor_80258384;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
