// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkRect {
    /* 0x0 */ f32 mLeft;
    /* 0x4 */ f32 mTop;
    /* 0x8 */ f32 mRight;
    /* 0xC */ f32 mBottom;
} UnkRect;

typedef struct UnkActor_80376C50 {
    /* 0x000 */ u8 pad_0x00[0xC];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ u8 pad_0x14[0x3C - 0x14];
    /* 0x03C */ f32 unk_0x3C;
    /* 0x040 */ f32 unk_0x40;
    /* 0x044 */ f32 unk_0x44;
    /* 0x048 */ u8 pad_0x48[0x60 - 0x48];
    /* 0x060 */ UnkRect unk_0x60;
    /* 0x070 */ u8 pad_0x70[0x80 - 0x70];
    /* 0x080 */ UnkRect unk_0x80;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 pad_0x94[0x230 - 0x94];
    /* 0x230 */ u32 unk_0x230;
} UnkActor_80376C50;

extern const f32 lbl_80542F60;

void fn_80376C50(UnkActor_80376C50* self) {
    u32 params;
    f32 halfWidth;
    f32 halfHeight;

    self->unk_0x3C = lbl_80542F60;
    self->unk_0x40 = lbl_80542F60;
    self->unk_0x44 = lbl_80542F60;

    params = self->mParams;
    halfWidth = ((params & 0xFF) + 1) * 8;
    halfHeight = (((params >> 8) & 0xFF) + 1) * 8;

    if ((params >> 16) & 1) {
        self->mPosX += halfWidth;
        self->mPosY += halfHeight;
    } else {
        self->mPosX = halfWidth + (f32)((s32)self->mPosX / 16 * 16);
        self->mPosY = halfHeight + (f32)((s32)self->mPosY / 16 * 16);
    }
    self->unk_0x60.mLeft = -halfWidth;
    self->unk_0x60.mTop = -halfHeight;
    self->unk_0x60.mRight = halfWidth;
    self->unk_0x60.mBottom = halfHeight;
    self->unk_0x80.mLeft = -halfWidth;
    self->unk_0x80.mTop = -halfHeight;
    self->unk_0x80.mRight = halfWidth;
    self->unk_0x80.mBottom = halfHeight;
    self->unk_0x230 = self->mParams >> 27;
}
