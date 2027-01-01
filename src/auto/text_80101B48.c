// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_80101B48 {
    /* 0x000 */ u8 unk_0x000[0x10];
    /* 0x010 */ f32 unk_0x010;
    /* 0x014 */ u8 unk_0x014[0x90 - 0x14];
    /* 0x090 */ u32 unk_0x090; // flags
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230; // state
    /* 0x234 */ u8 unk_0x234[0x23C - 0x234];
    /* 0x23C */ s32 unk_0x23C; // time left, in frames
    /* 0x240 */ u32 unk_0x240;
    /* 0x244 */ u8 unk_0x244; // number of counts shown, also picks a palette
    /* 0x245 */ u8 unk_0x245;
    /* 0x246 */ u8 unk_0x246; // animation frame
    /* 0x247 */ u8 unk_0x247;
    /* 0x248 */ u8 unk_0x248[0x250 - 0x248];
    /* 0x250 */ f32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x260 - 0x25C];
    /* 0x260 */ u16 unk_0x260[4]; // counts shown on the screen
} UnkActor_80101B48;

// mg_geldman.blo screen (text_804495B8.c)
typedef struct UnkGeldmanScreen {
    /* 0x00 */ u8 unk_0x00[0x2C];
    /* 0x2C */ u8 unk_0x2C[4]; // counts
    /* 0x30 */ u8 unk_0x30;    // seconds
    /* 0x31 */ u8 unk_0x31;    // hundredths
    /* 0x32 */ u8 unk_0x32;    // flags: 1 << i = count i set, 0x10 = time set
} UnkGeldmanScreen;

// Palette remapping: entry i is the palette drawn in place of palette i.
typedef struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ s32 unk_0x10;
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

extern UnkGeldmanScreen* lbl_8053AF18;
extern const char lbl_80463BA0[];

void fn_801F06F0(UnkActor_80101B48* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);

static inline void UnkGeldmanScreen_setFlag(u8 flag) {
    lbl_8053AF18->unk_0x32 |= flag;
}

static inline void UnkGeldmanScreen_setFrames(s32 frames) {
    s32 seconds = frames / 60;

    lbl_8053AF18->unk_0x30 = seconds;
    lbl_8053AF18->unk_0x31 = (f32)(frames - seconds * 60) / 0.6f;
    lbl_8053AF18->unk_0x32 |= 0x10;
}

static inline s32 getSpriteIndex(UnkActor_80101B48* self) {
    s32 index = self->unk_0x246;
    s32 offset = self->unk_0x247 * 2;

    index = offset + index;
    return index;
}

static inline void showCounts(UnkActor_80101B48* self) {
    s32 i;

    for (i = 0; i < self->unk_0x244; i++) {
        UnkGeldmanScreen_setFlag(1 << i);
        lbl_8053AF18->unk_0x2C[i] = self->unk_0x260[i];
    }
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

void fn_80101B48(UnkActor_80101B48* self) {
    if (self->unk_0x090 & 0x10000) {
        UnkDrawParams params;

        UnkDrawParams_init(&params);
        if (self->unk_0x244 == 1) {
            params.mPaletteMap.mEntries[11] = 6;
        } else if (self->unk_0x244 != 0 && self->unk_0x244 <= 5) {
            params.mPaletteMap.mEntries[11] = self->unk_0x244;
        }
        if (self->unk_0x240 != 0) {
            fn_801F06F0(self, lbl_80463BA0, self->unk_0x246 + 0x155, 1.0f, 1.0f, &params, -1);
        }
    } else {
        self->unk_0x010 = self->unk_0x250 + self->unk_0x258;
        fn_801F06F0(self, lbl_80463BA0, getSpriteIndex(self) + 0x311, 1.0f, 1.0f, NULL, 0);
        if (self->unk_0x230 == 5 || (self->unk_0x230 == 6 || self->unk_0x230 == 7) || self->unk_0x230 == 8) {
            s32 frames = self->unk_0x23C;
            s32 seconds = frames / 60;

            lbl_8053AF18->unk_0x30 = seconds;
            lbl_8053AF18->unk_0x31 = (f32)(frames - seconds * 60) / 0.6f;
            lbl_8053AF18->unk_0x32 |= 0x10;
            showCounts(self);
        }
    }
}
