// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

/* same actor as in text_8012E5A0.c, built by fn_8012E780 */
typedef struct UnkActor_8012DF70 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x54 - 0x18];
    /* 0x054 */ Vec3f mScale;
    /* 0x060 */ u8 unk_0x060[0x238 - 0x60];
    /* 0x238 */ f32 unk_0x238; /* 1 when built; the texture is moved down as it gets smaller */
    /* 0x23C */ void* mTimg;
} UnkActor_8012DF70;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
} UnkStruct_8053AB10;

#pragma cplusplus on

struct UnkColor {
    UnkColor() { set(0xFFFFFFFF); }

    void set(u32 rgba) { *(u32*)&r = rgba; }

    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
}; // size 0x4

// Palette remapping: entry i is the palette drawn in place of palette i.
struct UnkPaletteMap {
    UnkPaletteMap() {
        for (u8 i = 0; i < 16; i++) {
            mEntries[i] = i;
        }
    }

    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ UnkColor unk_0x10;
    /* 0x14 */ UnkColor unk_0x14;
}; // size 0x18

// Optional draw parameters of fn_802F745C.
struct UnkDrawParams {
    UnkDrawParams() {
        mPaletteMap.unk_0x10.set(0xFFFFFFFF);
        mPaletteMap.unk_0x14.set(0);
        mMtx = 0;
        unk_0x1C = 0;
        unk_0x1D = 0;
        unk_0x1E = 0;
        unk_0x1F = 1;
        unk_0x20 = 1;
        unk_0x21 = 0;
        unk_0x22 = 0;
        unk_0x23 = 0;
        unk_0x24 = 0;
        unk_0x25 = 0;
        unk_0x26 = 1;
        unk_0x28 = 3;
        unk_0x2C = 1;
        unk_0x2D = 0;
        unk_0x2E = 0;
        unk_0x30 = -1;
        unk_0x34 = 0;
        unk_0x38 = 2;
    }

    /* 0x00 */ UnkPaletteMap mPaletteMap;
    /* 0x18 */ Mtx* mMtx;
    /* 0x1C */ s8 unk_0x1C;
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
}; // size 0x3C

extern "C" {
extern f32 lbl_80539D44[]; /* __float_epsilon */
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053CC3C; /* 1.0f */
extern const f32 lbl_8053CC50; /* 32.0f */
extern const f32 lbl_8053CC54; /* 0.0f */

void fn_801F5778(UnkActor_8012DF70* self);
void fn_802F745C(void* arg0, const Vec3f* pos, void* timg, UnkDrawParams* params); /* draws a texture at pos */
void fn_8012DF70(UnkActor_8012DF70* self);
}

static inline f32 Vec3f_lengthSq(const Vec3f* v) {
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline void Mtx_setTranslation(Mtx mtx, f32 x, f32 y, f32 z) {
    mtx[0][3] = x;
    mtx[1][3] = y;
    mtx[2][3] = z;
}

/* sets the 3x3 part to a scale */
static inline void Mtx_setScale(Mtx mtx, f32 x, f32 y, f32 z) {
    mtx[0][0] = x;
    mtx[0][1] = lbl_8053CC54;
    mtx[0][2] = lbl_8053CC54;
    mtx[1][0] = lbl_8053CC54;
    mtx[1][1] = y;
    mtx[1][2] = lbl_8053CC54;
    mtx[2][0] = lbl_8053CC54;
    mtx[2][1] = lbl_8053CC54;
    mtx[2][2] = z;
}

void fn_8012DF70(UnkActor_8012DF70* self) {
    fn_801F5778(self);

    UnkDrawParams params;
    UnkDrawParams unusedParams;
    Mtx mtx;

    if (!(Vec3f_lengthSq(&self->mScale) <= lbl_8053CC50 * lbl_80539D44[0])) {
        Mtx_setTranslation(mtx, lbl_8053CC54, lbl_8053CC54, lbl_8053CC54);
        Mtx_setScale(mtx, self->mScale.x, self->mScale.y, self->mScale.z);
        Mtx_setTranslation(mtx, lbl_8053CC54, lbl_8053CC50 * (lbl_8053CC3C - self->unk_0x238), lbl_8053CC54);
        params.mMtx = &mtx;
    }

    void* timg = self->mTimg;
    const Vec3f* pos = &self->mPos;
    if (self->mLayer < 8) {
        fn_802F745C(lbl_8053AB10->unk_0x20, pos, timg, &params);
    }
}
