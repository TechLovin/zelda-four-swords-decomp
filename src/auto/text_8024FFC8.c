// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0xDA4];
    /* 0xDA4 */ s32 unk_0xDA4;
} UnkPlayer;

u8 fn_8024FEFC(UnkPlayer* player);

static inline s32 getUnkDA4(UnkPlayer* player) {
    s32 value = -1;

    if (player->unk_0xDA4 >= 0) {
        value = player->unk_0xDA4;
    }
    return value;
}

u8 fn_8024FFC8(UnkPlayer* player, s32 arg1) {
    if (fn_8024FEFC(player)) {
        s32 value = -1;

        if (player->unk_0xDA4 >= 0) {
            value = player->unk_0xDA4;
        }
        if (arg1 == value) {
            return TRUE;
        }
    }
    return FALSE;
}
