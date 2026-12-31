// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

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
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ u32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x5D8 - 0x234];
    /* 0x5D8 */ s32 unk_0x5D8;
    /* 0x5DC */ u8 unk_0x5DC[0x5E0 - 0x5DC];
    /* 0x5E0 */ f32 unk_0x5E0; /* left */
    /* 0x5E4 */ f32 unk_0x5E4; /* top */
    /* 0x5E8 */ u8 unk_0x5E8;  /* width, in units of 16 */
    /* 0x5E9 */ u8 unk_0x5E9;  /* height, in units of 16 */
} UnkActor;

UnkScene* fn_802D6A9C(void);

static inline void UnkBox_set(UnkBox* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}
