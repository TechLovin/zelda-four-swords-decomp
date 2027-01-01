// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801A6690 {
    /* 0x000 */ u8 unk_0x000[0x250];
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254; // animation frame
    /* 0x258 */ s32 unk_0x258; // time left, in frames
    /* 0x25C */ s32 unk_0x25C; // count shown on the screen
    /* 0x260 */ s32 unk_0x260; // state
} UnkActor_801A6690;

// Fishing screen (text_8044A4D4.c)
typedef struct UnkFishingScreen {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ u8 unk_0x10; // count
    /* 0x11 */ u8 unk_0x11; // seconds
    /* 0x12 */ u8 unk_0x12; // hundredths
    /* 0x13 */ u8 unk_0x13; // flags: 1 = count set, 2 = time set
} UnkFishingScreen;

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

extern UnkFishingScreen* lbl_8053AF20;
extern const char lbl_80468500[]; /* "enemy_gc_sob.bin" */
extern const f32 lbl_8053E628; /* 1.0f */
extern const f32 lbl_8053E62C;
extern const f32 lbl_8053E630;

void fn_801F06F0(UnkActor_801A6690* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);

static inline void UnkFishingScreen_setCount(UnkFishingScreen* self, s32 count) {
    self->unk_0x10 = count;
    lbl_8053AF20->unk_0x13 |= 1;
}

static inline void UnkFishingScreen_setTime(s32 seconds, s32 frames) {
    lbl_8053AF20->unk_0x11 = seconds;
    lbl_8053AF20->unk_0x12 = 100.0f * frames / 60.0f;
    lbl_8053AF20->unk_0x13 |= 2;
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

void fn_801A6690(UnkActor_801A6690* self) {
    switch (self->unk_0x260) {
        case 0:
        case 1: {
            UnkDrawParams params;

            UnkDrawParams_init(&params);
            if (self->unk_0x250 != 1) {
                fn_801F06F0(self, lbl_80468500, self->unk_0x254 + 0x303, lbl_8053E628, lbl_8053E628, &params, -1);
            }
            if (self->unk_0x258 >= 0) {
                s32 time;
                s32 frames;

                lbl_8053AF20->unk_0x10 = self->unk_0x25C;
                lbl_8053AF20->unk_0x13 |= 1;
                time = self->unk_0x258;
                frames = time % 60;
                lbl_8053AF20->unk_0x11 = time / 60;
                lbl_8053AF20->unk_0x12 = lbl_8053E62C * frames / lbl_8053E630;
                lbl_8053AF20->unk_0x13 |= 2;
            }
            break;
        }
    }
}
