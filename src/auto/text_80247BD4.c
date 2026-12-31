// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x48C];
    /* 0x048C */ s32 unk_0x48C;
    /* 0x0490 */ u8 unk_0x490[0xD60 - 0x490];
    /* 0x0D60 */ s32 unk_0xD60; /* index of the player this one follows, or negative */
} UnkPlayer;

s32 fn_8023C36C(s32 index);

s32 fn_80247BD4(UnkPlayer* player) {
    if (player->unk_0xD60 >= 0) {
        return fn_8023C36C(player->unk_0xD60);
    }
    return player->unk_0x48C;
}
