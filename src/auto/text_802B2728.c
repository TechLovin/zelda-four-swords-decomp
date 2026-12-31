// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

typedef struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} GXColor;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x2C];
    /* 0x2C */ void* unk_0x2C;
} UnkStruct_8053AB10;

typedef struct UnkActor_802B2728 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x198 - 0x18];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x258 - 0x19C];
    /* 0x258 */ s32 unk_0x258; // animation frame
    /* 0x25C */ s32 unk_0x25C; // drawn when not 0
} UnkActor_802B2728;

// Palette remapping: entry i is the palette drawn in place of palette i.
typedef struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;

    UnkPaletteMap() {
        u8 i;

        unk_0x10 = -1;
        unk_0x14 = -1;
        for (i = 0; i < 16; i++) {
            mEntries[i] = i;
        }
    }
} UnkPaletteMap;

// Optional draw parameters of fn_801F06F0.
typedef struct UnkDrawParams {
    /* 0x00 */ UnkPaletteMap mPaletteMap;
    /* 0x18 */ s32 unk_0x18;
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

    UnkDrawParams() {
        mPaletteMap.unk_0x10 = -1;
        mPaletteMap.unk_0x14 = 0;
        unk_0x18 = 0;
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
} UnkDrawParams;

extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const char lbl_8046CA80[]; /* "enemy_both2_sob.bin" */
extern const f32 lbl_805409D8; /* 1.0f */
extern const f32 lbl_805409E8; /* 30.0f */

void fn_80158B5C(void* arg0, s32 arg1, Vec3f* arg2, GXColor arg3, f32 arg4);
void fn_801F06F0(UnkActor_802B2728* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);
s32 fn_803075AC(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, u8 arg4, s32 arg5, s32 arg6, u8 arg7, u8 arg8, u8 arg9);
void fn_802B2728(UnkActor_802B2728* self);
}

/* draws a sprite of the enemy, with draw parameters only when arg2 is set */
static inline void drawSprite(UnkActor_802B2728* self, s32 index, u8 arg2) {
    UnkDrawParams params;

    params.unk_0x1D = arg2;
    fn_801F06F0(self, lbl_8046CA80, index, lbl_805409D8, lbl_805409D8, arg2 != 0 ? &params : 0, 1);
}

static inline void drawShadow(s32 layer, Vec3f* pos, GXColor color, f32 size) {
    fn_80158B5C(lbl_8053AB10->unk_0x2C, layer, pos, color, size);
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
    self->unk_0x18 = 0;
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

void fn_802B2728(UnkActor_802B2728* self) {
    if (self->unk_0x25C != 0) {
        UnkDrawParams params;
        UnkDrawParams* drawParams = 0;
        u8 palette = 0;
        GXColor color;

        params.unk_0x1D = palette;
        if (palette != 0) {
            drawParams = &params;
        }
        fn_801F06F0(self, lbl_8046CA80, self->unk_0x258 + 0x78, lbl_805409D8, lbl_805409D8, drawParams, 1);
        color.r = 0;
        color.g = 0;
        color.b = 0;
        color.a = 0x80;
        drawShadow(self->mLayer, &self->mPos, color, lbl_805409E8);
        fn_803075AC(self->unk_0x198, self->mLayer, &self->mPos, self->unk_0x258 + 0x78, 0, 2, -1, palette, 0, 0);
    }
}
