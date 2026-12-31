// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0xD60];
    /* 0x0D60 */ s32 unk_0xD60; /* index of the player this one follows, or negative */
    /* 0x0D64 */ u8 unk_0xD64[0x1202 - 0xD64];
    /* 0x1202 */ u8 unk_0x1202;
} UnkPlayer;

u8 fn_8023BD70(s32 index);

u8 fn_8023FF50(UnkPlayer* player) {
    if (player->unk_0xD60 >= 0) {
        return fn_8023BD70(player->unk_0xD60);
    }
    return player->unk_0x1202;
}
