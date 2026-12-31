// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0x8];
    /* 0x008 */ Vec3f unk_0x8; // position
    /* 0x014 */ u8 unk_0x14[0xBDC - 0x14];
    /* 0xBDC */ u8 unk_0xBDC;
    /* 0xBDD */ u8 unk_0xBDD[0xCB0 - 0xBDD];
    /* 0xCB0 */ Vec3f unk_0xCB0;
    /* 0xCBC */ u8 unk_0xCBC[0xCF2 - 0xCBC];
    /* 0xCF2 */ u8 unk_0xCF2;
} UnkPlayer;

extern const f32 lbl_805405A8;

u8 fn_80290070(UnkPlayer* player, s32 arg1, Vec3f* arg2, Vec3f* arg3, s32 arg4);
