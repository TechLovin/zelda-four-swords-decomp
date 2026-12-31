// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0xC08];
    /* 0x0C08 */ s32 unk_0xC08;
    /* 0x0C0C */ u8 unk_0xC0C[0x154];
    /* 0x0D60 */ s32 unk_0xD60; /* index of another player, negative if none */
    /* 0x0D64 */ u8 unk_0xD64[0x49D];
    /* 0x1201 */ u8 unk_0x1201;
    /* 0x1202 */ u8 unk_0x1202;
} UnkPlayer;

s32 fn_80237488(s32 index, s32 arg1);
