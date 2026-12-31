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

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0x34];
    /* 0x34 */ s32 unk_0x34;
} UnkScene;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x60];
    /* 0x060 */ UnkRect mRect;
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0x230 - 0x96];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 mWidth;
    /* 0x23C */ s32 mHeight;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
} UnkActor;

extern const f32 lbl_80541228; /* 16.0f */

UnkScene* fn_802D6A9C(void);

static inline void UnkRect_set(UnkRect* rect, f32 left, f32 top, f32 right, f32 bottom) {
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}

void fn_802E6638(UnkActor* self) {
    self->unk_0x234 = self->mParams & 0x7F;
    self->mWidth = ((self->mParams >> 22) & 0x1F) + 1;
    self->mHeight = ((self->mParams >> 17) & 0x1F) + 1;
    self->unk_0x240 = (self->mParams >> 12) & 0x1F;
    self->unk_0x250 = (self->mParams >> 7) & 0x1;
    self->unk_0x248 = fn_802D6A9C()->unk_0x34;
    UnkRect_set(&self->mRect, -(lbl_80541228 * self->mWidth), -(lbl_80541228 * self->mHeight),
                lbl_80541228 * self->mWidth, lbl_80541228 * self->mHeight);
    self->unk_0x094 = 0xFFFF;
    self->unk_0x230 = 0;
    self->unk_0x24C = -1;
}
