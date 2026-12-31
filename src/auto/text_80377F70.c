// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_80377F70 {
    /* 0x00 */ u8 pad_0x00[0xC];
    /* 0x0C */ f32 mPosX;
    /* 0x10 */ f32 mPosY;
    /* 0x14 */ u8 pad_0x14[0x60 - 0x14];
    /* 0x60 */ f32 mLeft;
    /* 0x64 */ f32 mTop;
    /* 0x68 */ f32 mRight;
    /* 0x6C */ f32 mBottom;
    /* 0x70 */ u8 pad_0x70[0x90 - 0x70];
    /* 0x90 */ u32 mParams;
} UnkActor_80377F70;

void fn_80377F70(UnkActor_80377F70* self) {
    u32 params = self->mParams;
    f32 halfWidth = ((params & 0xFF) + 1) * 8;
    f32 halfHeight = (((params >> 8) & 0xFF) + 1) * 8;

    if ((params >> 16) & 1) {
        self->mPosX += halfWidth;
        self->mPosY += halfHeight;
    } else {
        self->mPosX = halfWidth + (f32)((s32)self->mPosX / 16 * 16);
        self->mPosY = halfHeight + (f32)((s32)self->mPosY / 16 * 16);
    }
    self->mLeft = -halfWidth;
    self->mTop = -halfHeight;
    self->mRight = halfWidth;
    self->mBottom = halfHeight;
}
