// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPos {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkPos;

u16 fn_8022461C(UnkPos* pos, s32 layer);

BOOL fn_80350274(void* unused, s32 layer, UnkPos* pos) {
    s32 type = fn_8022461C(pos, layer);

    if (type == 58 || type == 3 || type == 13 || type == 14 || type == 59) {
        return FALSE;
    }
    return TRUE;
}
