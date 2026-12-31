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

void fn_801CD150(const Vec3f* src, Vec3f* dst) {
    UnkScene* from = fn_802D6A9C();
    UnkScene* to = fn_802D6A9C();
    f32 x = to->unk_0xDC.left + (src->x - from->unk_0xCC.left);
    f32 y = to->unk_0xDC.top + (src->y - from->unk_0xCC.top);
    f32 z = src->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}
