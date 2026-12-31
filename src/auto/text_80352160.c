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

typedef struct UnkStruct_80352160 {
    u8 pad_0x0[0xC];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    u8 pad_0x14[0x60 - 0x14];
    /* 0x060 */ UnkBox unk_0x60;
    u8 pad_0x70[0x90 - 0x70];
    /* 0x090 */ u32 mParam;
    u8 pad_0x94[0x234 - 0x94];
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ UnkBox unk_0x240;
} UnkStruct_80352160;

extern const f32 lbl_80542684; /* 16.0f */
extern const f32 lbl_80542688; /* 0.0f */

static inline void UnkBox_set(UnkBox* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

void fn_80352160(UnkStruct_80352160* self) {
    self->unk_0x234 = self->mParam & 0xFF;
    self->unk_0x23C = (self->mParam >> 22) & 0x1F;
    self->unk_0x238 = 0;
    self->mPosX = lbl_80542684 * ((s32)self->mPosX / 16);
    self->mPosY = lbl_80542684 * ((s32)self->mPosY / 16);
    UnkBox_set(&self->unk_0x60, lbl_80542688, lbl_80542688, ((self->mParam >> 8) & 0x3F) * 8,
               ((self->mParam >> 16) & 0x3F) * 8);
    self->unk_0x240 = self->unk_0x60;
    self->unk_0x240.left += self->mPosX;
    self->unk_0x240.top += self->mPosY;
    self->unk_0x240.right += self->mPosX;
    self->unk_0x240.bottom += self->mPosY;
}
