// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPos {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkPos;

typedef struct UnkScene {
    /* 0x000 */ u8 unk_0x0[0x170];
    /* 0x170 */ u8 unk_0x170;
    /* 0x171 */ u8 unk_0x171;
} UnkScene;

u16 fn_8022461C(UnkPos* pos, s32 layer); /* the tile type at a position */
u16 fn_80226850(UnkPos* pos, s32 layer); /* the tile at a position */
UnkScene* fn_802D6A9C(void);

u8 fn_801B27DC(void* self, u32 layer, UnkPos* pos) {
    s32 tileLayer = layer;
    s32 type = fn_8022461C(pos, tileLayer);
    s32 tile = fn_80226850(pos, tileLayer);

    if (tile == 0x230 || tile == 0x231 || tile == 0x234) {
        return FALSE;
    }
    if (type != 0 && type != 4 && type != 5 && type != 6 && type != 7 && type != 2 && type != 3 && type != 0x50 &&
        type != 0xE && type != 0xC && type != 0x27 && type != 0x28 && type != 0x29 && type != 0x2A && type != 0x2B &&
        type != 0x2C && type != 0x2D && type != 0x2E && type != 0x2F && type != 0x20 && type != 0xD && type != 0x39 &&
        type != 0x3A && type != 0x3B && type != 0x4C && type != 0x4D && type != 0x4E && type != 0x4F && type != 0x24) {
        if (type == 0x25) {
            return fn_802D6A9C()->unk_0x171 == 0;
        }
        if (type == 0x26) {
            return fn_802D6A9C()->unk_0x171 == 1;
        }
        if (type != 0x22 || fn_802D6A9C()->unk_0x170 == 1) {
            return TRUE;
        }
    }
    return FALSE;
}
