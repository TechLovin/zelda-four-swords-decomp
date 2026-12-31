// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on
extern void* lbl_8053AAF8;
s32 fn_80138A30(void* arg0);
s32 fn_80236228(s32 player);
u8 fn_8023F264(s32 player);
s32 fn_801CCDA4(void) {
    s32 count;
    s32 player;
    s32 tied;
    s32 lowest;
    s32 i;

    tied = 0x7FFFFFFF;
    player = -1;
    lowest = 0x7FFFFFFF;
    count = fn_80138A30(lbl_8053AAF8);
    for (i = 0; i < count; i++) {
        if (fn_8023F264(i)) {
            s32 value = fn_80236228(i);
            if (value < lowest) {
                lowest = value;
                player = i;
            } else if (value == lowest) {
                tied = lowest;
            }
        }
    }
    if (tied == lowest) {
        player = -1;
    }
    return player;
}
