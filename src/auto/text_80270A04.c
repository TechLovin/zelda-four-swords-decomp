// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
s32 fn_80241864(void* self);
BOOL fn_80270A04(void* self) {
    BOOL result = FALSE;
    if (fn_80241864(self) <= 0 && *((u8*)self + 0xCFC) != 0) {
        result = TRUE;
    }
    return result;
}
