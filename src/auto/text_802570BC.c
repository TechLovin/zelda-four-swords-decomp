// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

typedef struct UnkVec2 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkVec2; // size 0x8

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x000[0x3B4];
    /* 0x3B4 */ s32 mLayer;
    /* 0x3B8 */ u8 unk_0x3B8[0x550 - 0x3B8];
    /* 0x550 */ UnkBox unk_0x550[3];
    /* 0x580 */ UnkBox unk_0x580;
    /* 0x590 */ u8 unk_0x590[0x5A0 - 0x590];
    /* 0x5A0 */ UnkBox unk_0x5A0;
    /* 0x5B0 */ u8 unk_0x5B0[0xB1C - 0x5B0];
    /* 0xB1C */ s32 unk_0xB1C[3]; // unk_0x550 is active when >= 0
    /* 0xB28 */ s32 unk_0xB28;    // same for unk_0x580
    /* 0xB2C */ u8 unk_0xB2C[0xB3C - 0xB2C];
    /* 0xB3C */ s32 unk_0xB3C; // same for unk_0x5A0
    /* 0xB40 */ u8 unk_0xB40[0xB5C - 0xB40];
    /* 0xB5C */ s32 unk_0xB5C[3]; // layers of unk_0x550
    /* 0xB68 */ u8 unk_0xB68[0xB70 - 0xB68];
    /* 0xB70 */ s32 unk_0xB70; // layer of unk_0x5A0
} UnkPlayer;

extern const f32 lbl_805400C0; /* 0.5f */

u8 fn_802413E8(UnkPlayer* player);
u8 fn_80249068(UnkPlayer* player);

static inline u8 UnkBox_intersects(const UnkBox* a, const UnkBox* b) {
    UnkBox box;
    u8 result;

    box.left = a->left;
    box.top = a->top;
    box.right = a->right;
    box.bottom = a->bottom;

    if (box.left <= b->left) {
        box.left = b->left;
    }
    if (box.top <= b->top) {
        box.top = b->top;
    }
    if (box.right >= b->right) {
        box.right = b->right;
    }
    if (box.bottom >= b->bottom) {
        box.bottom = b->bottom;
    }
    result = FALSE;
    if (box.right >= box.left && box.bottom >= box.top) {
        result = TRUE;
    }
    return result;
}
