// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    u8 unk_0x0[4];
    s32 unk_0x4;
} UnkPlayer;

s32 fn_8022EA0C(s32 index);

static inline s32 getPlayerIndex(const UnkPlayer* player) {
    return player->unk_0x4;
}

s32 fn_8024064C(UnkPlayer* player) {
    return fn_8022EA0C(player->unk_0x4);
}
