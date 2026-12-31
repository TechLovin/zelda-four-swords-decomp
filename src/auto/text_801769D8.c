// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} GXColor;

typedef struct UnkActor_801769D8 {
    /* 0x000 */ u8 unk_0x000[0x94];
    /* 0x094 */ u16 unk_0x94;
    /* 0x096 */ u8 unk_0x096[0x230 - 0x96];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234;
    /* 0x235 */ u8 unk_0x235[0x260 - 0x235];
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ u8 unk_0x264[0x2D0 - 0x264];
    /* 0x2D0 */ f32 mAlpha;
} UnkActor_801769D8;

typedef union UnkColor {
    s32 value;
    GXColor rgba;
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
} UnkDrawParams;

extern const char lbl_80466854[];
extern const f32 lbl_8053DBB0;

void fn_801F06F0(UnkActor_801769D8* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);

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

void fn_801769D8(UnkActor_801769D8* self) {
    UnkDrawParams params;

    if (self->unk_0x94 == 0x14 || self->unk_0x94 == 0x15 || self->unk_0x94 == 0x16 || self->unk_0x94 == 0x17 ||
        self->unk_0x94 == 0x1E || self->unk_0x94 == 0x1F) {
        return;
    }
    if (self->unk_0x230 != 1 && self->unk_0x230 != 0) {
        UnkDrawParams_init(&params);
        if (self->unk_0x94 == 0xA || self->unk_0x94 == 0xB) {
            return;
        }
        params.mPaletteMap.mColor.rgba.a = self->mAlpha;
        if (self->unk_0x234 == 1) {
            params.unk_0x30 = 0x11;
        }
        fn_801F06F0(self, lbl_80466854, self->unk_0x260 + 0xE9, lbl_8053DBB0, lbl_8053DBB0, &params, 0);
    }
}
