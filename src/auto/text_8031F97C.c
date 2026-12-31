// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size 0x10

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

typedef struct UnkActor_8031F97C {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ UnkRect unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ UnkRect unk_0x080;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u16 unk_0x094; // kind, from the params
    /* 0x096 */ u8 unk_0x096[0x108 - 0x96];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C[4];
    /* 0x25C */ s32 unk_0x25C[4];
    /* 0x26C */ u16 mTile;
} UnkActor_8031F97C;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80541A60; /* 0.0f */
extern const f32 lbl_80541A6C; /* 16.0f */
extern const f32 lbl_80541A74; /* 8.0f */
extern const f32 lbl_80541A80; /* -8.0f */
extern const f32 lbl_80541A84; /* -4.0f */
extern const f32 lbl_80541A88; /* 4.0f */

void fn_801F3668(UnkActor_8031F97C* self);
s32 fn_80226850(Vec3f* pos, s32 layer); /* the tile at a position */

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void UnkRect_set(UnkRect* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

void fn_8031F97C(UnkActor_8031F97C* self) {
    s32 i;

    if (lbl_8053AAF8->unk_0x7F == 0) {
        fn_801F3668(self);
        return;
    }

    self->unk_0x244 = self->mParams & 3;
    self->unk_0x248 = (self->mParams >> 8) & 0xFF;
    self->unk_0x094 = (self->mParams >> 16) & 0xFF;
    self->mTile = 0;
    self->unk_0x238 = 0;
    self->unk_0x234 = 0;
    for (i = 0; i < 4; i++) {
        self->unk_0x24C[i] = 0;
        self->unk_0x25C[i] = 0;
    }
    self->unk_0x108 = 10000;
    self->unk_0x23C = 0;
    self->unk_0x240 = -1;
    self->unk_0x230 = 0;

    self->mPos.x = lbl_80541A6C * ((s32)self->mPos.x / 16) + lbl_80541A74;
    self->mPos.y = lbl_80541A6C * ((s32)self->mPos.y / 16) + lbl_80541A74;

    if (self->unk_0x094 == 1 || self->unk_0x094 == 4) {
        self->unk_0x230 = 1;
        self->mTile = fn_80226850(&self->mPos, self->mLayer);
    }
    if (self->unk_0x094 == 2) {
        self->unk_0x230 = 2;
    }
    if (self->unk_0x094 == 3 || self->unk_0x094 == 5) {
        self->unk_0x230 = 2;
    }

    Vec3f_set(&self->mVelocity, lbl_80541A60, lbl_80541A60, lbl_80541A60);
    UnkRect_set(&self->unk_0x080, lbl_80541A80, lbl_80541A80, lbl_80541A74, lbl_80541A74);
    UnkRect_set(&self->unk_0x060, lbl_80541A84, lbl_80541A84, lbl_80541A88, lbl_80541A88);
}
