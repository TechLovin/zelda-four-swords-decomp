// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern const s8 lbl_8053FAB8[4][2];
#pragma exceptions on
f32 fn_80210B34(s32 index) {
    return lbl_8053FAB8[index][0];
}
