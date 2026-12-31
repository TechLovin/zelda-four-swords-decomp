// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

extern u32 lbl_80506D38[];

s32 fn_8022F340(s32 index);

void fn_803037D4(s32 index, u32 value) {
    s32 remapped = fn_8022F340(index);

    if (value > lbl_80506D38[remapped]) {
        lbl_80506D38[remapped] = value;
    }
}
