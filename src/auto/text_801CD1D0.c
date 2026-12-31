// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

u8 fn_8022F514(s32 player);
u8 fn_80303750(s32 player);

BOOL fn_801CD1D0(s32 player) {
    BOOL result = FALSE;

    if (!fn_8022F514(player) && fn_80303750(player)) {
        result = TRUE;
    }
    return result;
}
