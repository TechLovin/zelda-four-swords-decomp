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

typedef struct UnkActor {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ s32 mLayer;
    /* 0x08 */ u8 unk_0x08[0x4];
    /* 0x0C */ Vec3f mPos;
    /* 0x18 */ u8 unk_0x18[0x90 - 0x18];
    /* 0x90 */ u32 mParams;
} UnkActor;

UnkScene* fn_802D6A9C(void);
void* fn_801F856C(void); /* actor manager */
UnkActor* fn_801F666C(void* manager, s32 id);
s32 fn_801F78F4(void* manager, u32 name, s32 prevId); /* next actor id with that name, -1 if none */

static inline const UnkBox* getLayerBox(s32 layer) {
    UnkScene* scene = fn_802D6A9C();

    return layer < 8 ? &scene->unk_0xCC : &scene->unk_0xDC;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}
