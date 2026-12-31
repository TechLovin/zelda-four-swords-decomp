// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size: 0x10

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ u8 unk_0x014[0x60 - 0x14];
    /* 0x060 */ UnkRect mRect;
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 mWidth;
    /* 0x248 */ s32 mHeight;
} UnkActor;

extern const f32 lbl_8054123C; /* 8.0f */
extern const f32 lbl_80541240; /* 16.0f */

static inline void UnkRect_set(UnkRect* rect, f32 left, f32 top, f32 right, f32 bottom) {
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}

void fn_802E6BCC(UnkActor* self) {
    self->unk_0x234 = (self->mParams >> 23) & 0x3;
    self->unk_0x238 = (self->mParams >> 22) & 0x1;
    self->unk_0x23C = self->mParams & 0xFFF;
    self->mWidth = ((self->mParams >> 17) & 0x1F) + 1;
    self->mHeight = ((self->mParams >> 12) & 0x1F) + 1;
    self->unk_0x240 = 0;
    self->mPosX += lbl_8054123C;
    self->mPosY += lbl_8054123C;
    UnkRect_set(&self->mRect, -(lbl_80541240 * self->mWidth), -(lbl_80541240 * self->mHeight),
                lbl_80541240 * self->mWidth, lbl_80541240 * self->mHeight);
    self->unk_0x230 = 0;
}
