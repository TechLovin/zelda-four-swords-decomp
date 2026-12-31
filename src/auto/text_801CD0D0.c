// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC;
    /* 0xDC */ UnkBox unk_0xDC;
} UnkScene;

UnkScene* fn_802D6A9C(void);

void fn_801CD0D0(const Vec3f* pos, Vec3f* result) {
    const UnkBox* to = &fn_802D6A9C()->unk_0xCC;
    const UnkBox* from = &fn_802D6A9C()->unk_0xDC;
    f32 x = to->left + (pos->x - from->left);
    f32 y = to->top + (pos->y - from->top);
    f32 z = pos->z;

    result->x = x;
    result->y = y;
    result->z = z;
}
