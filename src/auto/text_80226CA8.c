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
    /* 0xCC */ UnkBox unk_0xCC; // layers 0-7
    /* 0xDC */ UnkBox unk_0xDC; // layers 8 and up
} UnkScene;

UnkScene* fn_802D6A9C(void);

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    dst->z = z;
    *(__vec2x32float__*)&dst->x = xy;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline const UnkBox* UnkScene_getBox(const UnkScene* self, s32 layer) {
    return layer < 8 ? &self->unk_0xCC : &self->unk_0xDC;
}

void fn_80226CA8(s32 tile, s32 layer, Vec3f* pos) {
    Vec3f tilePos;
    UnkBox box;
    s32 tileY;
    s32 tileX;
    f32 x;
    f32 y;

    Vec3f_copy(&tilePos, pos);
    box = *UnkScene_getBox(fn_802D6A9C(), layer);
    tileY = ((tile >> 1) & 0x100) + (tile & 0xF0);
    tileX = (tile & 0x100) + ((tile & 0xF) << 4);
    x = tileX;
    y = tileY;
    Vec3f_set(&tilePos, x + box.left, y + box.top, 0.0f);
    Vec3f_copy(pos, &tilePos);
}
