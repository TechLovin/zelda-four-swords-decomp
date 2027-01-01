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

/* same actor as in text_8035DAD8.c */
typedef struct UnkActor_8035D7BC {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x138 - 0x18];
    /* 0x138 */ void* unk_0x138;
    /* 0x13C */ u8 unk_0x13C[0x240 - 0x13C];
    /* 0x240 */ s32 unk_0x240; /* state */
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248; /* animation frame */
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250; /* first sprite of the animation */
    /* 0x254 */ u8 unk_0x254[0x272 - 0x254];
    /* 0x272 */ s8 unk_0x272; /* draw the height as part of y */
} UnkActor_8035D7BC;

// Palette remapping: entry i is the palette drawn in place of palette i.
typedef struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ union {
        s32 mColor;
        struct {
            u8 r, g, b, a;
        } mRgba;
    } unk_0x10;
    /* 0x14 */ s32 unk_0x14;
} UnkPaletteMap;

// Optional draw parameters of fn_801F06F0 and fn_801EF830.
typedef struct UnkDrawParams {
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
} UnkDrawParams;

/* tables of the actor's directions, also used by text_8035C940.c to text_8035DAD8.c */
const s32 lbl_80472718[6] = { 0x17F, 0x1CD, 0x199, 0x1B3, 0x1E7, 0x201 };
const s32 lbl_80472730[6] = { 0x1D0, 0x1E2, 0x1D6, 0x1DC, 0x1E8, 0x1EE };
const s16 lbl_80472748[6] = { -0x800, -0x1C00, -0x7800, -0x2C00, -0x6400, -0x5400 };
const s16 lbl_80472754[12] = { 0x24, 0x28, 0x20, 0x26, 0x2A, 0x22, 0x25, 0x29, 0x21, 0x27, 0x2B, 0x23 };
const u8 lbl_8047276C[6][3] = {
    { 0x4B, 0xFF, 0x2D }, { 0xFF, 0x41, 0x37 }, { 0x2D, 0x78, 0xFF },
    { 0xDC, 0x1E, 0xDC }, { 0xC8, 0xA0, 0x28 }, { 0x1E, 0xA0, 0xBE },
};
const s32 lbl_80472780[6] = { 0x32, 0x82, 0x9B, 0xAA, 0xB9, 0x64 };
const s16 lbl_80472798[6] = { 0x1A00, -0x400, 0x6600, -0x2200, -0x7C00, -0x5E00 };
const s32 lbl_804727A4[6] = { 0x87, 0x78, 0x3C, 0x55, 0x69, 0x82 };
const char lbl_804727BC[] = "enemy_gc_sob.bin";
const char lbl_804727D0[] = "enemy_both_sob.bin";
const char lbl_804727E4[] = "enemy_both2_sob.bin";

void fn_801EF830(s32 layer, Vec3f* pos, UnkDrawParams* params, s32 arg3, const char* sobName, s32 index, s32 arg6);
void fn_801F06F0(UnkActor_8035D7BC* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Mtx_clearTranslation(Mtx mtx) {
    mtx[0][3] = 0.0f;
    mtx[1][3] = 0.0f;
    mtx[2][3] = 0.0f;
}

/* sets the 3x3 part to a scale */
static inline void Mtx_setScale(Mtx mtx, f32 x, f32 y, f32 z) {
    mtx[0][0] = x;
    mtx[0][1] = 0.0f;
    mtx[0][2] = 0.0f;
    mtx[1][0] = 0.0f;
    mtx[1][1] = y;
    mtx[1][2] = 0.0f;
    mtx[2][0] = 0.0f;
    mtx[2][1] = 0.0f;
    mtx[2][2] = z;
}

static inline void UnkPaletteMap_init(UnkPaletteMap* self) {
    u8 i;

    self->unk_0x10.mColor = -1;
    self->unk_0x14 = -1;
    for (i = 0; i < 16; i++) {
        self->mEntries[i] = i;
    }
}

static inline void UnkDrawParams_init(UnkDrawParams* self) {
    UnkPaletteMap_init(&self->mPaletteMap);
    self->mPaletteMap.unk_0x10.mColor = -1;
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
