// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0xDA4];
    /* 0xDA4 */ s32 unk_0xDA4;
} UnkPlayer;

u8 fn_8024FEFC(UnkPlayer* player);
