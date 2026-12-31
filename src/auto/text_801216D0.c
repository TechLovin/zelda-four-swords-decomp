// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

u8 fn_8022D75C(s32 index);
u8 fn_8023E98C(s32 index);
s32 fn_8023ECF0(s32 index);
u8 fn_8023ED8C(s32 index);
s32 fn_801216D0(void* self, s32 arg1) {
    s32 i;

    if (!fn_8023E98C(arg1)) {
        return -1;
    }
    for (i = 0; i < 4; i++) {
        if (fn_8023ED8C(i) && arg1 == fn_8023ECF0(i) && fn_8022D75C(i)) {
            return i;
        }
    }
    return -1;
}
