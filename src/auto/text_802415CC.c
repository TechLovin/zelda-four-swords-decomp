// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0xC10];
    /* 0x0C10 */ s32 unk_0xC10;
    /* 0x0C14 */ s32 unk_0xC14;
    /* 0x0C18 */ u8 unk_0xC18[0xD60 - 0xC18];
    /* 0x0D60 */ s32 unk_0xD60; /* index of the player this one follows, or negative */
} UnkPlayer;

s32 fn_8023725C(s32 index);

s32 fn_802415CC(UnkPlayer* player) {
    if (player->unk_0xD60 >= 0) {
        return fn_8023725C(player->unk_0xD60);
    }
    if (player->unk_0xC10 == 0) {
        return 0;
    }
    return player->unk_0xC14;
}
