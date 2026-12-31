// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size 0x10

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0xC];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ f32 mPosZ;
    /* 0x018 */ u8 unk_0x18[0x60 - 0x18];
    /* 0x060 */ UnkRect mRect;
    /* 0x070 */ u8 unk_0x70[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x94[0x230 - 0x94];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mType;
    /* 0x238 */ s32 mWidth;
    /* 0x23C */ s32 mHeight;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ u8 unk_0x254[0x25C - 0x254];
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ s32 unk_0x264;
} UnkActor;

static inline void UnkRect_setHalfSize(UnkRect* rect, f32 halfWidth, f32 halfHeight) {
    rect->left = -halfWidth;
    rect->top = -halfHeight;
    rect->right = halfWidth;
    rect->bottom = halfHeight;
}

extern const f32 lbl_80540804; /* 8.0f */
extern const f32 lbl_80540808;
extern const f32 lbl_8054080C;
extern const f32 lbl_80540810;

void fn_802A7978(UnkActor* self) {
    f32 halfWidth;
    f32 halfHeight;

    self->mWidth = ((self->mParams >> 22) & 0x1F) + 1;
    self->mHeight = ((self->mParams >> 17) & 0x1F) + 1;
    self->unk_0x240 = self->mParams & 0x3E0;
    self->mType = self->mParams & 0x1F;
    self->unk_0x264 = (self->mParams >> 12) & 0x1F;
    if (self->unk_0x264 == 0) {
        self->unk_0x264 = -1;
    }
    self->unk_0x25C = self->mParams >> 27;
    if (self->mType == 8 && self->unk_0x240 == 0) {
        self->unk_0x240 = 60;
    }
    self->unk_0x24C = self->unk_0x240;
    self->mPosX += lbl_80540804;
    self->mPosY += lbl_80540804;
    if (self->mType == 2 || self->mType == 3) {
        self->mRect.left = lbl_80540808;
        self->mRect.top = lbl_80540808;
        self->mRect.right = lbl_8054080C;
        self->mRect.bottom = lbl_8054080C;
    } else if (self->mType == 7) {
        halfWidth = lbl_80540810 * self->mWidth;
        halfHeight = lbl_80540810 * self->mHeight;
        self->mRect.left = -halfWidth;
        self->mRect.top = -halfHeight;
        self->mRect.right = halfWidth;
        self->mRect.bottom = halfHeight;
    } else {
        self->mRect.left = lbl_80540808;
        self->mRect.top = lbl_80540808;
        self->mRect.right = lbl_8054080C;
        self->mRect.bottom = lbl_8054080C;
    }
    self->unk_0x248 = 0;
    if (self->mType == 4 || self->mType == 7) {
        self->mState = 2;
    } else {
        self->mState = 1;
    }
    self->unk_0x250 = -1;
    self->unk_0x260 = -1;
}
