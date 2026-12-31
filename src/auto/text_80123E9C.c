// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPos {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkPos;

extern const u16 lbl_80464D84[8]; /* tile types that skip the default position check */

u16 fn_8022461C(UnkPos* pos, s32 layer); /* the tile type at a position */
BOOL fn_801F15BC(void* self, s32 layer, UnkPos* pos);

BOOL fn_80123E9C(void* self, s32 layer, UnkPos* pos) {
    u16 type = fn_8022461C(pos, layer);
    s32 i;

    for (i = 0; i < 8; i++) {
        if (type == lbl_80464D84[i]) {
            return FALSE;
        }
    }

    return fn_801F15BC(self, layer, pos);
}
