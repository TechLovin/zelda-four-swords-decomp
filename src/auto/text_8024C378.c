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
    /* 0xDC */ UnkBox unk_0xDC;
} UnkScene;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x0014[0x3B4 - 0x14];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x03B8[0x1268 - 0x3B8];
    /* 0x1268 */ Vec3f unk_0x1268; // mPos moved into the box of layers 0-7
} UnkPlayer;

UnkScene* fn_802D6A9C(void);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static inline void Vec3f_addXY(Vec3f* self, f32 x, f32 y) {
    self->x += x;
    self->y += y;
}

static inline Vec3f* Vec3f_setMoved(Vec3f* dst, const Vec3f* src, f32 x, f32 y) {
    Vec3f_copy(dst, src);
    Vec3f_addXY(dst, x, y);
    return dst;
}

Vec3f* fn_8024C378(UnkPlayer* self) {
    if (self->mLayer == 8) {
        UnkScene* scene = fn_802D6A9C();
        f32 toLeft = scene->unk_0xCC.left;
        f32 toTop = scene->unk_0xCC.top;
        s32 layer = self->mLayer;
        const UnkBox* box;
        f32 fromLeft;
        f32 fromTop;

        scene = fn_802D6A9C();
        if (layer < 8) {
            box = &scene->unk_0xCC;
        } else {
            box = &scene->unk_0xDC;
        }
        fromLeft = box->left;
        fromTop = box->top;
        Vec3f_copy(&self->unk_0x1268, &self->mPos);
        self->unk_0x1268.x += toLeft - fromLeft;
        self->unk_0x1268.y += toTop - fromTop;
        return &self->unk_0x1268;
    }
    return &self->mPos;
}
