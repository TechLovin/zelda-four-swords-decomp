// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry; // size 0x8

typedef struct UnkActor_8010F7EC {
    /* 0x000 */ u8 unk_0x0[0x238];
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0x10];
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 unk_0x250[0x14];
    /* 0x264 */ s32 mAngle; // 0x10000 is a full turn
    /* 0x268 */ u8 unk_0x268[0x9C];
    /* 0x304 */ s32 unk_0x304;
} UnkActor_8010F7EC;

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

extern SinCosEntry lbl_8052EBC0[]; // JMath sin/cos table, 2048 entries
extern const char lbl_8046464C[];
extern const char lbl_80464660[];
extern const f32 lbl_8053C550; // 1.0f
extern const f32 lbl_8053C55C; // 0.0f
extern const f32 lbl_8053C560;

void fn_801F02BC(UnkActor_8010F7EC* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6,
                 s32 arg7, s32 arg8);

static inline void Mtx_setTranslation(Mtx mtx, f32 x, f32 y, f32 z) {
    mtx[0][3] = x;
    mtx[1][3] = y;
    mtx[2][3] = z;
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

void fn_8010F7EC(UnkActor_8010F7EC* self, s32 index) {
    UnkDrawParams params;
    Mtx mtx;

    UnkDrawParams_init(&params);
    params.unk_0x1D = self->unk_0x24C;
    if (self->unk_0x238 == 0x2F) {
        f32 sin;
        f32 scale;

        self->mAngle += 600;
        if (self->mAngle >= 0x10000) {
            self->mAngle -= 0x10000;
        }
        sin = lbl_8052EBC0[(u16)self->mAngle >> 5].sin;
        scale = lbl_8053C550;
        Mtx_setTranslation(mtx, lbl_8053C55C, lbl_8053C55C, lbl_8053C560 * sin);
        Mtx_setScale(mtx, scale, scale, scale);
        params.mMtx = &mtx;
    }
    if (index == 0x21B) {
        fn_801F02BC(self, lbl_8046464C, index + self->unk_0x304, lbl_8053C550, lbl_8053C550, &params, 0x407, 0, 0);
    } else {
        fn_801F02BC(self, lbl_80464660, index + self->unk_0x304, lbl_8053C550, lbl_8053C550, &params, 0x407, 0, 0);
    }
}
