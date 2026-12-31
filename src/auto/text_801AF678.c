// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor801AF678 {
    /* 0x000 */ u8 pad_0x000[0x234];
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u8 pad_0x238[0x240 - 0x238];
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 pad_0x244[0x24C - 0x244];
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 pad_0x250[0x254 - 0x250];
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C;
} UnkActor801AF678;

void fn_801AF7D0(UnkActor801AF678* self, s32 state);
