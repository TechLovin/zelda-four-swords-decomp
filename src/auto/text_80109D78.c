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

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

typedef struct UnkActor_80109D78 {
    /* 0x000 */ u8 unk_0x000[0x2F8];
    /* 0x2F8 */ u8 unk_0x2F8; /* fading */
    /* 0x2F9 */ u8 unk_0x2F9[0x30C - 0x2F9];
    /* 0x30C */ s32 unk_0x30C; /* fade timer */
    /* 0x310 */ u8 unk_0x310[0x320 - 0x310];
    /* 0x320 */ s32 unk_0x320;
    /* 0x324 */ u8 unk_0x324[0x34C - 0x324];
    /* 0x34C */ s32 unk_0x34C; /* animation frame */
} UnkActor_80109D78;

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

extern const char lbl_804642C0[]; /* "enemy_both2_sob.bin" */
extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern const f32 lbl_8053C3E0; /* 0.0f */
extern const f32 lbl_8053C3E8; /* 1.0f */
extern const f32 lbl_8053C41C; /* 255.0f */
extern const f32 lbl_8053C420; /* negative angle -> table index */
extern const f32 lbl_8053C424; /* angle -> table index */

void fn_801F5778(UnkActor_80109D78* self);
void fn_801F02BC(UnkActor_80109D78* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6,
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

static inline f32 sinTable(f32 angle) {
    if (angle < lbl_8053C3E0) {
        return -lbl_8052EBC0[(s32)(lbl_8053C420 * angle) & 0x7FF].sin;
    }
    return lbl_8052EBC0[(s32)(lbl_8053C424 * angle) & 0x7FF].sin;
}

void fn_80109D78(UnkActor_80109D78* self) {
    UnkDrawParams params;

    fn_801F5778(self);
    UnkDrawParams_init(&params);
    if (self->unk_0x2F8) {
        params.mPaletteMap.unk_0x10.rgba.a = lbl_8053C41C * sinTable(self->unk_0x30C * 60);
    }
    if (self->unk_0x320 == 0) {
        fn_801F02BC(self, lbl_804642C0, self->unk_0x34C + 0x218, lbl_8053C3E8, lbl_8053C3E8, &params, 0x407, 0, 0);
    } else {
        fn_801F02BC(self, lbl_804642C0, self->unk_0x34C + 0x9B, lbl_8053C3E8, lbl_8053C3E8, &params, 0x407, 0, 0);
    }
}
