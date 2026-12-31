// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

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
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x198 - 0x18];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x4];
    /* 0x1A0 */ u32 unk_0x1A0; /* four-character id */
    /* 0x1A4 */ u8 unk_0x1A4[0x2C4 - 0x1A4];
    /* 0x2C4 */ Vec2f unk_0x2C4;
} UnkActor;

extern const f32 lbl_8053F4A4; /* 30.0f */

void* fn_801F856C(void); /* actor manager */
void fn_801F7AB8(void* manager, u32 type, s32 id);
UnkScene* fn_802D6A9C(void);

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

void fn_801E2004(UnkActor* self) {
    s32 layer;
    UnkScene* scene;
    const UnkBox* box;

    fn_801F7AB8(fn_801F856C(), self->unk_0x1A0, self->unk_0x198);
    layer = self->mLayer;
    scene = fn_802D6A9C();
    if (layer < 8) {
        box = &scene->unk_0xCC;
    } else {
        box = &scene->unk_0xDC;
    }
    self->mPos.x = box->left - lbl_8053F4A4;
    Vec2f_set(&self->unk_0x2C4, self->mPos.x, self->mPos.y);
}
