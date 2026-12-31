// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    u8 unk_0x0[0xBC0];
    s32 unk_0xBC0;
    u8 unk_0xBC4[0xD60 - 0xBC4];
    s32 unk_0xD60; /* index of the player this one follows, or negative */
} UnkPlayer;

s32 fn_8023BEA8(s32 index);

