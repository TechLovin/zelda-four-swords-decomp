// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
extern u8 fn_8024FEBC(void* self);
extern u8 fn_8024FE78(void* self);
u8 fn_8024FEFC(void* self) {
    u8 result = FALSE;

    if (fn_8024FEBC(self) || fn_8024FE78(self)) {
        result = TRUE;
    }
    return result;
}
