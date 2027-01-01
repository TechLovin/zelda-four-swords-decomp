// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor_80310FC8 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x198 - 0x18];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x238 - 0x234];
    /* 0x238 */ s32 mType; /* index into mSpriteIds */
    /* 0x23C */ u8 unk_0x23C[0x248 - 0x23C];
    /* 0x248 */ Vec3f mDrawPos;
} UnkActor_80310FC8;

// Palette remapping: entry i is the palette drawn in place of palette i.
typedef struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
} UnkPaletteMap;

// Optional draw parameters of fn_801F06F0.
typedef struct UnkDrawParams {
    /* 0x00 */ UnkPaletteMap mPaletteMap;
    /* 0x18 */ Mtx* mMtx;
    /* 0x1C */ u8 unk_0x1C;
    /* 0x1D */ s8 unk_0x1D;
    /* 0x1E */ u8 unk_0x1E;
    /* 0x1F */ u8 unk_0x1F;
    /* 0x20 */ u8 unk_0x20;
    /* 0x21 */ u8 unk_0x21;
    /* 0x22 */ u8 unk_0x22;
    /* 0x23 */ u8 unk_0x23;
    /* 0x24 */ u8 unk_0x24;
    /* 0x25 */ u8 unk_0x25;
    /* 0x26 */ u8 unk_0x26;
    /* 0x28 */ s32 unk_0x28;
    /* 0x2C */ u8 unk_0x2C;
    /* 0x2D */ u8 unk_0x2D;
    /* 0x2E */ u8 unk_0x2E;
    /* 0x30 */ s32 unk_0x30;
    /* 0x34 */ s32 unk_0x34;
    /* 0x38 */ s32 unk_0x38;
} UnkDrawParams;

typedef struct UnkRodata_80471438 {
    /* 0x00 */ s32 unk_0x00[5];
    /* 0x14 */ s32 mSpriteIds[5];
    /* 0x28 */ char mGcFileName[0x14];    /* "enemy_gc_sob.bin" */
    /* 0x3C */ char mBoth2FileName[0x14]; /* "enemy_both2_sob.bin" */
} UnkRodata_80471438;

extern const UnkRodata_80471438 lbl_80471438;

const s32 sUnkTable_80471438[5] = { 1, 100, 150, 300, 1000 }; // not used here
// Sprite of each type; the last one is in enemy_gc_sob.bin.
static const s32 sSpriteIds[5] = { 0x1, 0x11, 0x15, 0x1D, 0x45A };
extern const f32 lbl_80541798;
extern const f32 lbl_8054179C;

void fn_80046D7C(Mtx m, f32 x, f32 y, f32 z); // PSMTXScale
void fn_801F06F0(UnkActor_80310FC8* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);
s32 fn_803075AC(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, u8 arg4, s32 arg5, s32 arg6, u8 arg7, u8 arg8, u8 arg9);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void UnkPaletteMap_init(UnkPaletteMap* self) {
    u8 i;

    self->unk_0x10 = -1;
    self->unk_0x14 = -1;
    for (i = 0; i < 16; i++) {
        self->mEntries[i] = i;
    }
}

static inline void UnkDrawParams_init(UnkDrawParams* self) {
    UnkPaletteMap_init(&self->mPaletteMap);
    self->mPaletteMap.unk_0x10 = -1;
    self->mPaletteMap.unk_0x14 = 0;
    self->mMtx = NULL;
    self->unk_0x1C = 0;
    self->unk_0x1D = 0;
    self->unk_0x1E = 0;
    self->unk_0x1F = 1;
    self->unk_0x20 = 1;
    self->unk_0x21 = 0;
    self->unk_0x22 = 0;
    self->unk_0x23 = 0;
    self->unk_0x24 = 0;
    self->unk_0x25 = 0;
    self->unk_0x26 = 1;
    self->unk_0x28 = 3;
    self->unk_0x2C = 1;
    self->unk_0x2D = 0;
    self->unk_0x2E = 0;
    self->unk_0x30 = -1;
    self->unk_0x34 = 0;
    self->unk_0x38 = 2;
}

void fn_80310FC8(UnkActor_80310FC8* self) {
    UnkDrawParams params;
    Mtx mtx;
    Vec3f savedPos;

    if (self->unk_0x230 >= 2) {
        Vec3f_copy(&savedPos, &self->mPos);
        Vec3f_copy(&self->mPos, &self->mDrawPos);
        UnkDrawParams_init(&params);
        params.unk_0x1D = 1;
        params.unk_0x1C = 1;
        params.unk_0x1F = 0;
        if (self->mType == 4) {
            fn_80046D7C(mtx, lbl_80541798, lbl_80541798, lbl_80541798);
            params.mMtx = &mtx;
            fn_801F06F0(self, lbl_80471438.mGcFileName, 0x45A, lbl_8054179C, lbl_8054179C, &params, -1);
            fn_803075AC(self->unk_0x198, self->mLayer, &self->mPos, 0x11, 1, 2, -1, 1, 0, 0);
        } else {
            fn_801F06F0(self, lbl_80471438.mBoth2FileName, lbl_80471438.mSpriteIds[self->mType], lbl_8054179C, lbl_8054179C, &params, -1);
            fn_803075AC(self->unk_0x198, self->mLayer, &self->mPos, lbl_80471438.mSpriteIds[self->mType], 0, 2, -1, 1, 0, 0);
        }
        Vec3f_copy(&self->mPos, &savedPos);
    }
}
