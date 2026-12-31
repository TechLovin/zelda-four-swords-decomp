// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern void* lbl_8053AAF8;
s32 fn_80138A30(void* arg0);
u8 fn_80230188(s32 player);
#pragma exceptions on
BOOL fn_801CCF7C(void) {
    s32 count = fn_80138A30(lbl_8053AAF8);
    s32 i;

    for (i = 0; i < count; i++) {
        if (!fn_80230188(i)) {
            return FALSE;
        }
    }
    return TRUE;
}
#pragma exceptions reset
