// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0xC04];
    /* 0x0C04 */ s32 unk_0xC04;
    /* 0x0C08 */ u8 unk_0xC08[0xD60 - 0xC08];
    /* 0x0D60 */ s32 unk_0xD60; /* index of the player this one follows, or negative */
} UnkPlayer;

s32 fn_80236228(s32 index);

s32 fn_80241920(UnkPlayer* player) {
    s32 value;

    if (player->unk_0xD60 >= 0) {
        return fn_80236228(player->unk_0xD60);
    }
    value = player->unk_0xC04;
    return value >= 0 ? value : 0;
}
