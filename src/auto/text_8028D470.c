// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPos {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkPos;

u16 fn_8022461C(UnkPos* pos, s32 layer);
u8 fn_801F15BC(void* self, s32 layer, UnkPos* pos);
u8 fn_8028D470(void* self, s32 layer, UnkPos* pos) {
    s32 type = fn_8022461C(pos, layer);

    if (type == 13) {
        return FALSE;
    }
    return fn_801F15BC(self, layer, pos);
}
