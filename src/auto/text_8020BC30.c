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
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x104];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x12B];
    /* 0x248 */ s32 unk_0x248;
} UnkActor;

extern const f32 lbl_8053F9D4; /* 32.0f */

UnkScene* fn_802D6A9C(void);

static inline const UnkBox* getLayerBox(s32 layer) {
    UnkScene* scene = fn_802D6A9C();

    if (layer < 8) {
        return &scene->unk_0xCC;
    } else {
        return &scene->unk_0xDC;
    }
}

/* Clears unk_0x11C once the actor is more than 32 units outside its layer's box */
void fn_8020BC30(UnkActor* self) {
    const UnkBox* box;

    switch (self->unk_0x248) {
        case 0:
        case 1:
            break;
        case 2:
            box = getLayerBox(self->mLayer);
            if (self->mPos.x < box->left - lbl_8053F9D4 || self->mPos.y < box->top - lbl_8053F9D4 ||
                self->mPos.x > lbl_8053F9D4 + box->right || self->mPos.y > lbl_8053F9D4 + box->bottom) {
                self->unk_0x11C = 0;
            }
            break;
    }
}
