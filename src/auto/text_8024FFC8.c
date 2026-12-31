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
    s32 value = player->unk_0xDA4;
    s32 result = -1;

    if (value >= 0) {
        result = value;
    }
    return result;
}

u8 fn_8024FFC8(UnkPlayer* player, s32 arg1) {
    if (fn_8024FEFC(player) && arg1 == getUnkDA4(player)) {
        return TRUE;
    }
    return FALSE;
}
