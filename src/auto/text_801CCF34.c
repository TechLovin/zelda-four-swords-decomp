// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

s32 fn_8022F3DC(s32 player); /* leader of a player, -1 if none */
u8 fn_8022F514(s32 player);
s32 fn_80236228(s32 player);
s32 fn_801CCF34(s32 player) {
    if (fn_8022F514(player)) {
        player = fn_8022F3DC(player);
    }
    return fn_80236228(player);
}
