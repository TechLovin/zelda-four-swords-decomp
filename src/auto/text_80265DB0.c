// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0x3B4];
    /* 0x3B4 */ s32 unk_0x3B4;
    /* 0x3B8 */ u8 unk_0x3B8[0x3C4 - 0x3B8];
    /* 0x3C4 */ u16 unk_0x3C4; // animation
    /* 0x3C6 */ u8 unk_0x3C6[0xCA1 - 0x3C6];
    /* 0xCA1 */ u8 mAlpha;
    /* 0xCA2 */ u8 unk_0xCA2[0xD70 - 0xCA2];
    /* 0xD70 */ s32 unk_0xD70; /* 0-3 when valid */
} UnkPlayer;

s32 fn_8023DE58(s32 player);
u8 fn_8025F448(UnkPlayer* player);
