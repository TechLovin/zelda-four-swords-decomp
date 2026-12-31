// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0xB7A];
    /* 0x0B7A */ u8 unk_0xB7A;
    /* 0x0B7B */ u8 unk_0xB7B[0xD60 - 0xB7B];
    /* 0x0D60 */ s32 unk_0xD60; /* index of the player this one follows, or negative */
} UnkPlayer;

s32 fn_80236E3C(s32 index);

s32 fn_802414DC(UnkPlayer* player) {
    if (player->unk_0xD60 >= 0) {
        return fn_80236E3C(player->unk_0xD60);
    }
    return player->unk_0xB7A;
}
