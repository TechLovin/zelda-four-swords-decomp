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

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x230 - 0x18];
    /* 0x230 */ u32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x264 - 0x234];
    /* 0x264 */ Vec3f unk_0x264;
} UnkActor;

extern const f32 lbl_8053F4D0; /* 8.0f */
extern const f32 lbl_8053F4D4;
extern const f32 lbl_8053F4D8;
extern const f32 lbl_8053F4DC;
extern const f32 lbl_8053F4E0;

UnkScene* fn_802D6A9C(void);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

BOOL fn_801E2540(UnkActor* self) {
    s32 layer;
    UnkScene* scene;
    const UnkBox* box;
    f32 bottom;
    f32 top;
    BOOL moved = FALSE;

    if (!(self->unk_0x230 & 0x1000)) {
        layer = self->mLayer;
        scene = fn_802D6A9C();
        if (layer < 8) {
            box = &scene->unk_0xCC;
        } else {
            box = &scene->unk_0xDC;
        }
        bottom = box->bottom - lbl_8053F4D0;
        if (self->mPos.y > bottom) {
            self->mPos.y = bottom;
            moved = TRUE;
            Vec3f_set(&self->unk_0x264, lbl_8053F4D4, lbl_8053F4D8, lbl_8053F4D4);
        } else {
            top = lbl_8053F4DC + box->top;
            if (self->mPos.y < top) {
                self->mPos.y = top;
                moved = TRUE;
                Vec3f_set(&self->unk_0x264, lbl_8053F4D4, lbl_8053F4E0, lbl_8053F4D4);
            }
        }
    }
    return moved;
}
