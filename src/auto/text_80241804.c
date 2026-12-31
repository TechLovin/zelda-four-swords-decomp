// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0xBF8];
    /* 0x0BF8 */ s32 unk_0xBF8; /* upper limit of unk_0xBFC */
    /* 0x0BFC */ s32 unk_0xBFC;
    /* 0x0C00 */ u8 unk_0xC00[0xD60 - 0xC00];
    /* 0x0D60 */ s32 unk_0xD60; /* index of the player this one follows, or negative */
} UnkPlayer;

void fn_8023764C(s32 index, s32 arg1);
