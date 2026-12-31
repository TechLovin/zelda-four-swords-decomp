// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
extern u8 lbl_8053AEBD;
BOOL fn_80427DD4(void* self, s32 x, s32 y, s32 width, s32 height);
BOOL fn_80427D2C(void* self, s32 x, s32 y, s32 width, s32 height) {
    if (lbl_8053AEBD) {
        return FALSE;
    }
    return fn_80427DD4(self, x, y, width, height);
}
