// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPos {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkPos;

u16 fn_8022461C(UnkPos* pos, s32 layer);

BOOL fn_8017BBA8(void* unused, s32 layer, UnkPos* pos) {
    s32 type = fn_8022461C(pos, layer);

    if (type != 59 && type != 0 && type != 2 && type != 3) {
        return TRUE;
    }
    return FALSE;
}
