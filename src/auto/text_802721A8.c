// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* Same object as in text_80241544.c. */
typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x000[0x492];
    /* 0x492 */ u8 unk_0x492;
    /* 0x493 */ u8 unk_0x493[0xBF4 - 0x493];
    /* 0xBF4 */ s32 unk_0xBF4;
    /* 0xBF8 */ u8 unk_0xBF8[0xCAE - 0xBF8];
    /* 0xCAE */ u8 unk_0xCAE;
} UnkPlayer;

s32 fn_80241544(UnkPlayer* player);

