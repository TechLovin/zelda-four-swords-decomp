// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
s32 fn_8023DE58(s32 player);
BOOL fn_801CD290(s32 value) {
    BOOL found = FALSE;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (value == fn_8023DE58(i)) {
            found = TRUE;
            break;
        }
    }
    return found;
}
