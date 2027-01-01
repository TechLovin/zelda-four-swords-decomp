// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

extern "C" {

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor_801BB618 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x248 - 0x18];
    /* 0x248 */ s32 mState;
    /* 0x24C */ u8 unk_0x24C[0x280 - 0x24C];
    /* 0x280 */ s32 unk_0x280; // animation frame
} UnkActor_801BB618;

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

extern const char lbl_804693C4[]; /* "enemy_both2_sob.bin" */
extern const f32 lbl_8053EC00;    /* 100.0f */
extern const f32 lbl_8053EC04;    /* -1.0f / 52.0f */
extern const f32 lbl_8053EC08;    /* 1.0f */
extern const f32 lbl_8053EC0C;    /* 0.0f */
extern const f32 lbl_8053EC10;    /* 255.0f */

void fn_801F02BC(UnkActor_801BB618* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6,
                 s32 arg7, s32 arg8);
void fn_801BB618(UnkActor_801BB618* self);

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

static inline f32 clamp01(f32 value) {
    if (value > 1.0f) {
        value = 1.0f;
    } else if (value < 0.0f) {
        value = 0.0f;
    }
    return value;
}

/* 0 at start, 1 at end */
static inline f32 getRatio(f32 value, f32 start, f32 end) {
    value -= start;
    value *= 1.0f / (end - start);
    return clamp01(value);
}

/* opacity of the sprite: fades out with the height above the ground */
static inline u8 UnkActor_getAlpha(UnkActor_801BB618* self) {
    f32 height;
    f32 ratio;

    switch (self->mState) {
        case 0:
        case 9:
            return 0;
        case 7:
        case 8:
            return 255;
        default:
            height = self->mPos.z - 100.0f;
            ratio = height * (-1.0f / 52.0f);
            return 255.0f * clamp01(ratio);
    }
}

void fn_801BB618(UnkActor_801BB618* self) {
    UnkDrawParams params;

    switch (self->mState) {
        case 0:
        case 9:
            return;
    }

    UnkDrawParams_init(&params);
    params.mPaletteMap.mColor.rgba.a = UnkActor_getAlpha(self);
    fn_801F02BC(self, lbl_804693C4, self->unk_0x280 + 0x8A, 1.0f, 1.0f, &params, 0x407, 0, 0);
}
