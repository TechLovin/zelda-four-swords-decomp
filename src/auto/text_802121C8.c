// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_802121C8 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ f32 mPos[2];
    /* 0x014 */ u8 unk_0x014[0x230 - 0x14];
    /* 0x230 */ u32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x38C - 0x234];
    /* 0x38C */ s32 mWarpId;
} UnkActor_802121C8;

extern const f32 lbl_8053FB20; /* 256.0f */

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F76F0(void* manager, u32 type, s32 arg2, const f32* pos, s32 excludeId);
