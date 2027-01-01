// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

typedef f32 Mtx[3][4];

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry; // size 0x8

typedef struct UnkActor_800F8548 {
    /* 0x000 */ u8 unk_0x000[0x234];
    /* 0x234 */ s32 mState;
    /* 0x238 */ u8 unk_0x238[0x23C - 0x238];
    /* 0x23C */ s32 mTextureIndex; // -1 is the first pair of lbl_8049C648
    /* 0x240 */ u8 unk_0x240[0x244 - 0x240];
    /* 0x244 */ u16 mAngle; // phase of the wobble, 0x10000 is a full turn
    /* 0x246 */ u8 unk_0x246[0x248 - 0x246];
    /* 0x248 */ u8 unk_0x248;
    /* 0x249 */ u8 unk_0x249;
} UnkActor_800F8548;

typedef union UnkColor {
    s32 value;
    struct {
        u8 r;
        u8 g;
        u8 b;
        u8 a;
    } rgba;
} UnkColor;

// Palette remapping: entry i is the palette drawn in place of palette i.
typedef struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ UnkColor unk_0x10;
    /* 0x14 */ UnkColor unk_0x14;
} UnkPaletteMap;

// Optional draw parameters of fn_801EFD34 and fn_801F02BC.
typedef struct UnkDrawParams {
    /* 0x00 */ UnkPaletteMap mPaletteMap;
    /* 0x18 */ Mtx* mMtx;
    /* 0x1C */ u8 unk_0x1C;
    /* 0x1D */ u8 unk_0x1D;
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

extern SinCosEntry lbl_8052EBC0[]; // JMath sin/cos table, 2048 entries
extern const char lbl_80463A58[]; // "enemy_both_sob.bin"
extern const char* lbl_8049C648[][2]; // texture names
extern const f32 lbl_8053BFAC; // 0.0f
extern const f32 lbl_8053BFCC; // 1.0f
extern const f32 lbl_8053BFE0;
extern const f32 lbl_8053BFE4;
extern const f32 lbl_8053BFE8;

void fn_801EFD34(UnkActor_800F8548* self, void* texture, UnkDrawParams* params, s32 arg3, f32 offsetX, f32 offsetY, f32 offsetZ);
void fn_801F02BC(UnkActor_800F8548* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6,
                 s32 arg7, s32 arg8);
void* fn_804032E8(u32 type, const char* name); /* gets a resource from the archive at lbl_80529DEC + 0x10 */

static inline f32 sins(u16 angle) {
    return lbl_8052EBC0[angle >> 5].sin;
}

static inline f32 fabsf(f32 x) {
    return __fabsf(x);
}

static inline void Mtx_clearTranslation(Mtx mtx) {
    mtx[0][3] = lbl_8053BFAC;
    mtx[1][3] = lbl_8053BFAC;
    mtx[2][3] = lbl_8053BFAC;
}

/* sets the 3x3 part to a scale */
static inline void Mtx_setScale(Mtx mtx, f32 x, f32 y, f32 z) {
    mtx[0][0] = x;
    mtx[0][1] = lbl_8053BFAC;
    mtx[0][2] = lbl_8053BFAC;
    mtx[1][0] = lbl_8053BFAC;
    mtx[1][1] = y;
    mtx[1][2] = lbl_8053BFAC;
    mtx[2][0] = lbl_8053BFAC;
    mtx[2][1] = lbl_8053BFAC;
    mtx[2][2] = z;
}

static inline void UnkPaletteMap_init(UnkPaletteMap* self) {
    u8 i;

    self->unk_0x10.value = -1;
    self->unk_0x14.value = -1;
    for (i = 0; i < 16; i++) {
        self->mEntries[i] = i;
    }
}

static inline void UnkDrawParams_init(UnkDrawParams* self) {
    UnkPaletteMap_init(&self->mPaletteMap);
    self->mPaletteMap.unk_0x10.value = -1;
    self->mPaletteMap.unk_0x14.value = 0;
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

void fn_800F8548(UnkActor_800F8548* self) {
    UnkDrawParams params;
    Mtx mtx;
    f32 wobbleX;
    f32 wobbleY;
    void* texture;

    wobbleY = wobbleX = lbl_8053BFAC;
    if (self->mState == 2) {
        f32 wobble = fabsf(sins(self->mAngle + 0x4000));
        wobbleX = lbl_8053BFE0 * wobble;
        wobbleY = lbl_8053BFE4 * wobble;
    }
    UnkDrawParams_init(&params);
    Mtx_clearTranslation(mtx);
    if (self->unk_0x248 == 2) {
        Mtx_setScale(mtx, lbl_8053BFE8, lbl_8053BFE8, lbl_8053BFE8);
        params.mMtx = &mtx;
        fn_801F02BC(self, lbl_80463A58, 0x25, lbl_8053BFCC, lbl_8053BFCC, &params, 0, 0, 0);
    } else {
        Mtx_setScale(mtx, lbl_8053BFCC + wobbleX, lbl_8053BFCC, lbl_8053BFCC + wobbleY);
        params.mMtx = &mtx;
        if (self->unk_0x249 != 0) {
            params.unk_0x30 = 15;
        }
        if (self->mState == 2) {
            s32 index = self->mTextureIndex;
            index++;
            texture = fn_804032E8('WART', lbl_8049C648[index][1]);
        } else {
            s32 index = self->mTextureIndex;
            index++;
            texture = fn_804032E8('WART', lbl_8049C648[index][0]);
        }
        fn_801EFD34(self, texture, &params, 0, lbl_8053BFAC, lbl_8053BFAC, lbl_8053BFAC);
    }
}
