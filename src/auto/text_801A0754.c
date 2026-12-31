// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];

typedef struct UnkActor_801A0754 {
    /* 0x000 */ u8 unk_0x0[0x264];
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ u8 unk_0x268[0xC];
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ u8 unk_0x278[0xC8];
    /* 0x340 */ f32 mAlpha;
} UnkActor_801A0754;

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
    /* 0x10 */ UnkColor mColor;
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

extern const char lbl_804684E8[]; /* "enemy_gc_sob.bin" */
extern const f32 lbl_8053E4F0; /* 0.0f */
extern const f32 lbl_8053E4F4; /* 1.2f */
extern const f32 lbl_8053E4F8; /* 2.0f */
extern const f32 lbl_8053E4FC; /* 1.0f */

void fn_801F06F0(UnkActor_801A0754* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);

static inline void Mtx_clearTranslation(Mtx mtx) {
    mtx[0][3] = 0.0f;
    mtx[1][3] = 0.0f;
    mtx[2][3] = 0.0f;
}

/* sets the 3x3 part to a scale */
static inline void Mtx_setScale(Mtx mtx, f32 x, f32 y, f32 z) {
    mtx[0][0] = x;
    mtx[0][1] = lbl_8053E4F0;
    mtx[0][2] = lbl_8053E4F0;
    mtx[1][0] = lbl_8053E4F0;
    mtx[1][1] = y;
    mtx[1][2] = lbl_8053E4F0;
    mtx[2][0] = lbl_8053E4F0;
    mtx[2][1] = lbl_8053E4F0;
    mtx[2][2] = z;
}

static inline void UnkPaletteMap_init(UnkPaletteMap* self) {
    u8 i;

    self->mColor.value = -1;
    self->unk_0x14 = -1;
    for (i = 0; i < 16; i++) {
        self->mEntries[i] = i;
    }
}

static inline void UnkDrawParams_init(UnkDrawParams* self) {
    UnkPaletteMap_init(&self->mPaletteMap);
    self->mPaletteMap.mColor.value = -1;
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

void fn_801A0754(UnkActor_801A0754* self) {
    UnkDrawParams params;
    Mtx mtx;

    UnkDrawParams_init(&params);
    Mtx_clearTranslation(mtx);
    Mtx_setScale(mtx, lbl_8053E4F4, lbl_8053E4F4, lbl_8053E4F4);
    if (self->unk_0x274 == 2) {
        Mtx_setScale(mtx, lbl_8053E4F8, lbl_8053E4F8, lbl_8053E4F8);
    }
    params.mMtx = &mtx;
    params.unk_0x30 = 0x11;
    params.mPaletteMap.mColor.rgba.a = self->mAlpha;
    fn_801F06F0(self, lbl_804684E8, self->unk_0x264 + 0x2BA, lbl_8053E4FC, lbl_8053E4FC, &params, 0);
}
