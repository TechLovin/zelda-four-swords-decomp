// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x000[0xBFC];
    /* 0xBFC */ s32 unk_0xBFC;
    /* 0xC00 */ u8 unk_0xC00;
    /* 0xC01 */ u8 unk_0xC01[0x15F];
    /* 0xD60 */ s32 unk_0xD60;
} UnkPlayer;

s32 fn_80237774(s32 player);

s32 fn_8024189C(UnkPlayer* player) {
    if (player->unk_0xD60 >= 0) {
        return fn_80237774(player->unk_0xD60);
    }
    if (player->unk_0xC00) {
        return 0;
    }
    return player->unk_0xBFC;
}
