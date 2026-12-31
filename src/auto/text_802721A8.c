// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* Same object as in text_80241544.c. */
typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x000[0x492];
    /* 0x492 */ u8 unk_0x492;
    /* 0x493 */ u8 unk_0x493[0xBF4 - 0x493];
    /* 0xBF4 */ s32 unk_0xBF4;
    /* 0xBF8 */ u8 unk_0xBF8[0xCAE - 0xBF8];
    /* 0xCAE */ u8 unk_0xCAE;
} UnkPlayer;

s32 fn_80241544(UnkPlayer* player);

s32 fn_802721A8(UnkPlayer* player) {
    player->unk_0xCAE = 1;
    if (player->unk_0x492 == 1) {
        return 4;
    }
    if (player->unk_0xBF4 <= 0) {
        return 0;
    }
    if (fn_80241544(player) >= 2) {
        return player->unk_0xBF4 + 2;
    }
    return player->unk_0xBF4;
}
