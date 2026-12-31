// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    u8 unk_0x0[0xC18];
    s32 unk_0xC18;
    u8 unk_0xC1C[0xD60 - 0xC1C];
    s32 unk_0xD60; /* index of the player this one follows, or negative */
} UnkPlayer;

s32 fn_80237060(s32 index);

s32 fn_80241544(UnkPlayer* player) {
    if (player->unk_0xD60 >= 0) {
        return fn_80237060(player->unk_0xD60);
    }
    return player->unk_0xC18;
}
