// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct UnkActor_8021D7A8;
struct UnkDrawParams;

extern "C" {
void fn_801F02BC(UnkActor_8021D7A8* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6,
                 s32 arg7, s32 arg8);
void fn_8021D7A8(UnkActor_8021D7A8* self);
}

typedef struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} GXColor;

typedef struct UnkActor_8021D7A8 {
    /* 0x000 */ u8 unk_0x000[0x248];
    /* 0x248 */ s32 unk_0x248; // state
    /* 0x24C */ u8 unk_0x24C[0x280 - 0x24C];
    /* 0x280 */ s32 unk_0x280;
    /* 0x284 */ u8 unk_0x284[0x2AC - 0x284];
    /* 0x2AC */ u8 unk_0x2AC;
    /* 0x2AD */ u8 unk_0x2AD[0x2B8 - 0x2AD];
    /* 0x2B8 */ f32 unk_0x2B8; // alpha
} UnkActor_8021D7A8;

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
    /* 0x20 */ bool unk_0x20;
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

extern const s32 lbl_8046A7C0[6];
extern const char lbl_8046A7D8[];
extern const f32 lbl_8053FD58; /* 0.0f */
extern const f32 lbl_8053FD5C; /* 1.0f */

void fn_801F02BC(UnkActor_8021D7A8* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6,
                 s32 arg7, s32 arg8);

static inline bool isState9(UnkActor_8021D7A8* self) {
    bool result = false;

    switch (self->unk_0x248) {
    case 9:
        result = true;
        break;
    }
    return result;
}

static inline s32 getFrame(UnkActor_8021D7A8* self) {
    return self->unk_0x280;
}

static inline s32 getBaseIndex(UnkActor_8021D7A8* self) {
    return lbl_8046A7C0[self->unk_0x2AC];
}

static inline s32 getSpriteIndex(UnkActor_8021D7A8* self) {
    return lbl_8046A7C0[self->unk_0x2AC] + self->unk_0x280;
}

static inline void drawSprite(UnkActor_8021D7A8* self, s32 baseIndex, UnkDrawParams* params) {
    fn_801F02BC(self, lbl_8046A7D8, baseIndex + self->unk_0x280, lbl_8053FD5C, lbl_8053FD5C, params, 0x407, 0, 0);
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

void fn_8021D7A8(UnkActor_8021D7A8* self) {
    if (self->unk_0x248 != 3 && self->unk_0x2B8 > lbl_8053FD58) {
        UnkDrawParams params;
        s32 index;

        UnkDrawParams_init(&params);
        params.mPaletteMap.unk_0x10.rgba.a = self->unk_0x2B8;
        params.unk_0x20 = isState9(self);
        index = lbl_8046A7C0[self->unk_0x2AC] + self->unk_0x280;
        fn_801F02BC(self, lbl_8046A7D8, index, lbl_8053FD5C, lbl_8053FD5C, &params, 0x407, 0, 0);
    }
}
