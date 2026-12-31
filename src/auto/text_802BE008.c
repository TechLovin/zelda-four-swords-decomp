// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Rect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} Rect; // size 0x10

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkActor_802BE008 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x78];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x19C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 mType;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ Rect mArea;
    /* 0x24C */ u8 unk_0x24C[0x4];
    /* 0x250 */ u8 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 mWidth;
    /* 0x25C */ s32 mHeight;
} UnkActor_802BE008;

extern const f32 lbl_80540BE8; /* 8.0f */

void fn_802BDCC0(UnkActor_802BE008* self);

static inline void Rect_set(Rect* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

static inline void Rect_move(Rect* self, const f32* x, const f32* y) {
    self->left += *x;
    self->top += *y;
    self->right += *x;
    self->bottom += *y;
}

void fn_802BE008(UnkActor_802BE008* self) {
    self->unk_0x230 = 0;
    self->mType = self->mParams & 0x1F;
    self->unk_0x238 = (self->mParams >> 7) & 0x1F;
    self->mWidth = ((self->mParams >> 22) & 0x1F) + 1;
    self->mHeight = ((self->mParams >> 17) & 0x1F) + 1;
    self->unk_0x254 = (self->mParams >> 12) & 0x1F;
    self->unk_0x250 = 0;
    switch (self->mType) {
    case 2:
    case 3:
    case 6:
    case 7:
        Rect_set(&self->mArea, lbl_80540BE8 * -self->mWidth, lbl_80540BE8 * -self->mHeight,
                 lbl_80540BE8 * self->mWidth, lbl_80540BE8 * self->mHeight);
        Rect_move(&self->mArea, &self->mPos.x, &self->mPos.y);
        break;
    case 4:
    case 5:
    case 8:
    case 9:
        fn_802BDCC0(self);
        break;
    }
}
