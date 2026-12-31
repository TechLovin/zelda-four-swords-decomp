// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPos {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} UnkPos; // size 0xC

typedef struct UnkStruct_8035533C {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x2B8 - 0x234];
    /* 0x2B8 */ s32 unk_0x2B8; // countdown, set to 0x78 by fn_801F132C
} UnkStruct_8035533C;

u8 fn_801F132C(void* self, s32 layer, UnkPos* pos, s32* timer);
u8 fn_801F15BC(void* self, s32 layer, UnkPos* pos);
u16 fn_8022461C(UnkPos* pos, s32 layer); /* the tile type at a position */

u8 fn_8035533C(UnkStruct_8035533C* self, s32 layer, UnkPos* pos) {
    if (self->unk_0x230 == 0) {
        s32 type = fn_8022461C(pos, layer);

        if (type == 0x27 || type == 3) {
            return FALSE;
        }

        /* half tiles: only one side of the 16x16 tile blocks */
        if (type == 4 || type == 0x28 || type == 0x2C) {
            if (((s32)pos->y & 0xF) >= 8) {
                return FALSE;
            }
        } else if (type == 5 || type == 0x29 || type == 0x2D) {
            if (((s32)pos->y & 0xF) < 8) {
                return FALSE;
            }
        } else if (type == 6 || type == 0x2A || type == 0x2E) {
            if (((s32)pos->x & 0xF) >= 8) {
                return FALSE;
            }
        } else if (type == 7 || type == 0x2B || type == 0x2F) {
            if (((s32)pos->x & 0xF) < 8) {
                return FALSE;
            }
        }
        return fn_801F15BC(self, layer, pos);
    }
    return fn_801F132C(self, layer, pos, &self->unk_0x2B8);
}
