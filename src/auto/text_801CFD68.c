// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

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
    /* 0xCC */ UnkBox unk_0xCC; /* layers 0-7 */
    /* 0xDC */ UnkBox unk_0xDC; /* layers 8 and up */
} UnkScene;

typedef struct UnkActor UnkActor;

typedef struct UnkActorVtable {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ u8 (*unk_0x4C)(UnkActor* self, s32 layer, const Vec3f* pos); /* is the position blocked? */
} UnkActorVtable;

struct UnkActor {
    /* 0x00 */ UnkActorVtable* vtable;
    /* 0x04 */ s32 mLayer;
    /* 0x08 */ u8 unk_0x08[0xC - 0x8];
    /* 0x0C */ Vec3f mPos;
    /* 0x18 */ u8 unk_0x18[0x80 - 0x18];
    /* 0x80 */ UnkBox unk_0x80;
};

extern const f32 lbl_8053EFC4; // 0.0f
extern const f32 lbl_8053EFDC; // 8.0f
extern const f32 lbl_8053EFE4; // 0.5f
extern const f32 lbl_8053EFF8; // 0.125f

UnkScene* fn_802D6A9C(void);

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

static inline UnkBox* getBox(s32 layer) {
    UnkScene* scene = fn_802D6A9C();

    if (layer < 8) {
        return &scene->unk_0xCC;
    }
    return &scene->unk_0xDC;
}

static inline u8 UnkBox_containsBox(const UnkBox* box, f32 left, f32 top, f32 right, f32 bottom) {
    u8 result = FALSE;

    if (left >= box->left && top >= box->top && right < box->right && bottom < box->bottom) {
        result = TRUE;
    }
    return result;
}
