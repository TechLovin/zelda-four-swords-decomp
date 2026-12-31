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

typedef struct UnkActor {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ s32 mLayer;
    /* 0x08 */ u8 unk_0x08[0x4];
    /* 0x0C */ Vec3f mPos;
} UnkActor;

extern const f32 lbl_8053EFC4; /* 0.0f */
extern const f32 lbl_8053EFC8; /* 1.0f */

UnkScene* fn_802D6A9C(void);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

#pragma gen_fsel on

static inline f32 maxf(f32 a, f32 b) {
    return a >= b ? a : b;
}

void fn_801CE010(UnkActor* self, Vec3f* result) {
    s32 layer = self->mLayer;
    UnkScene* scene = fn_802D6A9C();
    const UnkBox* box;

    if (layer < 8) {
        box = &scene->unk_0xCC;
    } else {
        box = &scene->unk_0xDC;
    }
    Vec3f_set(result, self->mPos.x, self->mPos.y - self->mPos.z, lbl_8053EFC4);
    result->y = maxf(lbl_8053EFC8 + box->top, result->y);
}
