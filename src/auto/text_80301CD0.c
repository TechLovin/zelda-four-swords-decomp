// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
extern u8 lbl_8053ACE8[4];
extern u8 lbl_8053ACEC[4];
extern u8 lbl_8053ACF0[4];
s32 fn_8022F340(s32 index);
BOOL fn_80301CD0(s32 index) {
    s32 remapped = fn_8022F340(index);

    if (lbl_8053ACE8[remapped] != 0 &&
        (lbl_8053ACEC[remapped] < 2 || (lbl_8053ACEC[remapped] == 2 && lbl_8053ACF0[remapped] < 0x10))) {
        return TRUE;
    }
    return FALSE;
}
