// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkRect {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 w;
    /* 0xC */ f32 h;
} UnkRect;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x5FC];
    /* 0x05FC */ UnkRect unk_0x5FC[80];
    /* 0x0AFC */ u8 unk_0xAFC[0xDB0 - 0xAFC];
    /* 0x0DB0 */ s32 unk_0xDB0[80];
    /* 0x0EF0 */ u8 unk_0xEF0[0x1030 - 0xEF0];
    /* 0x1030 */ s32 unk_0x1030[80];
} UnkPlayer;

u8 fn_80249068(UnkPlayer* player);
