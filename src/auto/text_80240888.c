// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    u8 unk_0x0[0xD60];
    s32 unk_0xD60; /* index of the player this one follows, or negative */
    u8 unk_0xD64[0x1224 - 0xD64];
    s32 unk_0x1224;
} UnkPlayer;

s32 fn_80234004(s32 index);

s32 fn_80240888(UnkPlayer* player) {
    if (player->unk_0xD60 >= 0) {
        return fn_80234004(player->unk_0xD60);
    }
    return player->unk_0x1224;
}
