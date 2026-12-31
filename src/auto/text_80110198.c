// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80110198 {
    /* 0x000 */ u8 pad_0x0[0x230];
    /* 0x230 */ u8 unk_0x230;
    /* 0x231 */ u8 pad_0x231[0x2FC - 0x231];
    /* 0x2FC */ s32 unk_0x2FC;
} UnkStruct_80110198;
