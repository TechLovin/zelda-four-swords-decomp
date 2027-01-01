// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];

typedef struct UnkActor_80140E84 {
    /* 0x000 */ u8 unk_0x0[0x94];
    /* 0x094 */ u16 unk_0x94;
    /* 0x096 */ u8 unk_0x96[0x282];
    /* 0x318 */ s32 unk_0x318;
    /* 0x31C */ s32 unk_0x31C;
} UnkActor_80140E84;

// Palette remapping: entry i is the palette drawn in place of palette i.
typedef struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
} UnkPaletteMap;

// Optional draw parameters of fn_801F02BC.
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

extern const char lbl_80465AC8[];
extern const char lbl_80465ADC[];
extern f32 lbl_8053CEA0; /* 0.0f */
extern f32 lbl_8053CEA4; /* 1.0f */

void fn_801F02BC(UnkActor_80140E84* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6,
                 s32 arg7, s32 arg8);

static inline void Mtx_clearTranslation(Mtx mtx) {
    mtx[0][3] = lbl_8053CEA0;
    mtx[1][3] = lbl_8053CEA0;
    mtx[2][3] = lbl_8053CEA0;
}

/* sets the 3x3 part to a scale */
static inline void Mtx_setScale(Mtx mtx, f32 x, f32 y, f32 z) {
    mtx[0][0] = x;
    mtx[0][1] = lbl_8053CEA0;
    mtx[0][2] = lbl_8053CEA0;
    mtx[1][0] = lbl_8053CEA0;
    mtx[1][1] = y;
    mtx[1][2] = lbl_8053CEA0;
    mtx[2][0] = lbl_8053CEA0;
    mtx[2][1] = lbl_8053CEA0;
    mtx[2][2] = z;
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

void fn_80140E84(UnkActor_80140E84* self) {
    UnkDrawParams params;
    Mtx mtx;
    f32 scale;
    s32 flags;
    s32 arg7;

    UnkDrawParams_init(&params);
    Mtx_clearTranslation(mtx);
    scale = lbl_8053CEA4;
    flags = 0;
    arg7 = 0;
    params.unk_0x20 = 0;
    if (self->unk_0x31C != 0) {
        arg7 = 1;
        flags = 3;
    }
    Mtx_setScale(mtx, scale, scale, scale);
    params.mMtx = &mtx;
    if (self->unk_0x94 == 3 || self->unk_0x94 == 4 || self->unk_0x94 == 5 || self->unk_0x94 == 7) {
        fn_801F02BC(self, lbl_80465AC8, self->unk_0x318 + 0x444, lbl_8053CEA4, lbl_8053CEA4, &params, 3, arg7, 0);
    } else {
        fn_801F02BC(self, lbl_80465ADC, self->unk_0x318 + 0x152, lbl_8053CEA4, lbl_8053CEA4, &params, flags, arg7, 0);
    }
}
#pragma cplusplus reset
