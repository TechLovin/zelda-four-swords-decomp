// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8019EE04 {
    /* 0x000 */ u8 pad_0x000[0xC];
    /* 0x00C */ f32 mPos[3];
    /* 0x018 */ u8 pad_0x018[0x230 - 0x18];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 pad_0x234[0x268 - 0x234];
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ u8 pad_0x26C[0x290 - 0x26C];
    /* 0x290 */ f32 unk_0x290;
} UnkActor_8019EE04;

extern void* lbl_8053AF80;

void fn_80458880(void* self, u32 arg1, s8 arg2);
