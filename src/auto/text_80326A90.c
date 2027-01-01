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

typedef struct UnkActor_80326A90 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x198 - 0x18];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x234 - 0x19C];
    /* 0x234 */ s32 unk_0x234; /* timer: blinks below 0x100 */
    /* 0x238 */ u8 unk_0x238[0x250 - 0x238];
    /* 0x250 */ s32 unk_0x250; /* animation frame */
} UnkActor_80326A90;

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

extern const char lbl_80471888[]; /* "enemy_both2_sob.bin" */
extern const f32 lbl_80541C28;    /* 0.0f */
extern const f32 lbl_80541C2C;
extern const f32 lbl_80541C30; /* 1.0f */

void fn_801F06F0(UnkActor_80326A90* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);
s32 fn_803075AC(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, u8 arg4, s32 arg5, s32 arg6, u8 arg7, u8 arg8, u8 arg9);

static inline void Mtx_clearTranslation(Mtx mtx) {
    mtx[0][3] = lbl_80541C28;
    mtx[1][3] = lbl_80541C28;
    mtx[2][3] = lbl_80541C28;
}

/* sets the 3x3 part to a scale */
static inline void Mtx_setScale(Mtx mtx, f32 x, f32 y, f32 z) {
    mtx[0][0] = x;
    mtx[0][1] = lbl_80541C28;
    mtx[0][2] = lbl_80541C28;
    mtx[1][0] = lbl_80541C28;
    mtx[1][1] = y;
    mtx[1][2] = lbl_80541C28;
    mtx[2][0] = lbl_80541C28;
    mtx[2][1] = lbl_80541C28;
    mtx[2][2] = z;
}

static inline void Mtx_setUniformScale(Mtx mtx, f32 scale) {
    Mtx_setScale(mtx, scale, scale, scale);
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

void fn_80326A90(UnkActor_80326A90* self) {
    UnkDrawParams params;
    Mtx mtx;

    UnkDrawParams_init(&params);
    Mtx_clearTranslation(mtx);
    Mtx_setScale(mtx, lbl_80541C2C, lbl_80541C2C, lbl_80541C2C);
    params.mMtx = &mtx;
    if (self->unk_0x234 >= 0x100 || !(self->unk_0x234 & 2)) {
        params.unk_0x2D = 1;
        fn_801F06F0(self, lbl_80471888, self->unk_0x250 + 0x5E, lbl_80541C30, lbl_80541C30, &params, 0);
        fn_803075AC(self->unk_0x198, self->mLayer, &self->mPos, self->unk_0x250 + 0x5E, 0, 2, -1, 0, 0, 0);
    }
}
