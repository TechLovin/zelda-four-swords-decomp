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

BOOL fn_801F6758(const Vec3f* pos, s32 layer, f32 margin) {
    UnkScene* scene = fn_802D6A9C();
    const UnkBox* box;

    if (layer < 8) {
        box = &scene->unk_0xCC;
    } else {
        box = &scene->unk_0xDC;
    }

    if (pos->x <= box->left - margin || pos->x >= box->right + margin || pos->y <= box->top - margin ||
        pos->y >= box->bottom + margin) {
        return TRUE;
    }
    return FALSE;
}
