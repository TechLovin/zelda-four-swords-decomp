// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8011EBF0 {
    /* 0x000 */ u8 unk_0x0[0x90];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x94[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u8 unk_0x238[0x4];
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ u8 unk_0x240[0x4];
    /* 0x244 */ s32 unk_0x244[4];
} UnkActor_8011EBF0;

void fn_801F3668(UnkActor_8011EBF0* self);
