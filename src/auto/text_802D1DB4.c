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

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size: 0xC

typedef struct UnkActor_802D1DB4 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0xC4 - 0x18];
    /* 0x0C4 */ u8 unk_0x0C4;
    /* 0x0C8 */ s32 unk_0x0C8;
    /* 0x0CC */ u8 unk_0x0CC[0x234 - 0xCC];
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0x254 - 0x23C];
    /* 0x254 */ u8 mAlpha;
} UnkActor_802D1DB4;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10];
} UnkScene;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x2C];
    /* 0x2C */ void* unk_0x2C;
} UnkStruct_8053AB10;

typedef union UnkColor {
    s32 value;
    GXColor rgba;
} UnkColor;

// Palette remapping: entry i is the palette drawn in place of palette i.
typedef struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ UnkColor unk_0x10;
    /* 0x14 */ UnkColor unk_0x14;
} UnkPaletteMap;

// Optional draw parameters of fn_801F02BC.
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

extern const char lbl_8046E100[];
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80540ECC;
extern const f32 lbl_80540EE0;

void fn_80158B5C(void* arg0, s32 layer, Vec3f* pos, GXColor color, f32 size);
u8 fn_8023CA88(s32 index);
u8 fn_8023CB24(s32 index);
UnkScene* fn_802D6A9C(void);
void fn_801F02BC(UnkActor_802D1DB4* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6,
                 s32 arg7, s32 arg8);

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

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline s32 getFrame(UnkActor_802D1DB4* self) {
    s32 frame = self->unk_0x234;

    frame += self->unk_0x238;
    return frame;
}

static inline s32 getSpriteIndex(UnkActor_802D1DB4* self, s32 base) {
    return getFrame(self) + base;
}

static inline void drawShadow(s32 layer, Vec3f* pos, GXColor color, f32 size) {
    fn_80158B5C(lbl_8053AB10->unk_0x2C, layer, pos, color, size);
}

void fn_802D1DB4(UnkActor_802D1DB4* self) {
    s32 arg6 = 7;
    UnkDrawParams params;
    s32 layer;
    s32 index;

    UnkDrawParams_init(&params);
    params.mPaletteMap.unk_0x10.rgba.a = self->mAlpha;
    if (self->unk_0x0C4) {
        params.unk_0x20 = 0;
        arg6 = -1;
        params.unk_0x1D = fn_8023CB24(self->unk_0x0C8) + 1;
        params.unk_0x1C = fn_8023CA88(self->unk_0x0C8);
    }

    layer = self->mLayer;
    if (UnkScene_getUnk131DF(fn_802D6A9C(), layer)) {
        index = self->unk_0x234;
        index += self->unk_0x238;
        index += 0x1BB;
        fn_801F02BC(self, lbl_8046E100, index, lbl_80540ECC, lbl_80540ECC, &params, arg6, 0, 1);
    } else {
        index = self->unk_0x234;
        index += self->unk_0x238;
        index += 0x21;
        fn_801F02BC(self, lbl_8046E100, index, lbl_80540ECC, lbl_80540ECC, &params, arg6, 0, 1);
    }

    if (self->unk_0x234 == 1) {
        GXColor color;

        color.r = 0;
        color.g = 0;
        color.b = 0;
        color.a = 0x80;
        drawShadow(self->mLayer, &self->mPos, color, lbl_80540EE0);
    }
}
