// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0xBF8];
    /* 0x0BF8 */ s32 unk_0xBF8; /* upper limit of unk_0xBFC */
    /* 0x0BFC */ s32 unk_0xBFC;
    /* 0x0C00 */ u8 unk_0xC00[0xD60 - 0xC00];
    /* 0x0D60 */ s32 unk_0xD60; /* index of the player this one follows, or negative */
} UnkPlayer;

void fn_8023764C(s32 index, s32 arg1);

void fn_80241804(UnkPlayer* player, s32 arg1) {
    if (player->unk_0xD60 >= 0) {
        fn_8023764C(player->unk_0xD60, arg1);
    } else if (arg1 < 0) {
        player->unk_0xBFC = 0;
    } else if (arg1 >= player->unk_0xBF8) {
        player->unk_0xBFC = player->unk_0xBF8;
    } else {
        player->unk_0xBFC = arg1;
    }
}
