// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801B4D0C {
    /* 0x000 */ u8 unk_0x0[0x250];
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
} UnkActor_801B4D0C;

typedef struct SaveSlot {
    /* 0x00 */ u8 unk_0x00[0x5A];
    /* 0x5A */ u8 unk_0x5A; // flags
    /* 0x5B */ u8 unk_0x5B[0xC8 - 0x5B];
} SaveSlot; // size 0xC8

typedef struct UnkStruct_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 mIndex;
    /* 0x14 */ u8 unk_0x14[0x20 - 0x14];
    /* 0x20 */ SaveSlot mSlots[3];
} UnkStruct_8050EC80;

// Palette remapping: entry i is the palette drawn in place of palette i.
typedef struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
} UnkPaletteMap;

// Optional draw parameters of fn_801F06F0 and fn_801F02BC.
typedef struct UnkDrawParams {
    /* 0x00 */ UnkPaletteMap mPaletteMap;
    /* 0x18 */ s32 unk_0x18;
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

extern UnkStruct_8050EC80 lbl_8050EC80; // the save data
extern const char lbl_804690F8[]; /* "enemy_gc_sob.bin" */
extern const f32 lbl_8053EA10; /* 1.0f */

void fn_801B4EC8(UnkActor_801B4D0C* self);
void fn_801F06F0(UnkActor_801B4D0C* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);
void fn_801F02BC(UnkActor_801B4D0C* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6,
                 s32 arg7, s32 arg8);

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

void fn_801B4D0C(UnkActor_801B4D0C* self) {
    switch (self->unk_0x250) {
        case 0:
            if ((u8)(1 << self->unk_0x254) & lbl_8050EC80.mSlots[lbl_8050EC80.mIndex].unk_0x5A) {
                UnkDrawParams params;

                UnkDrawParams_init(&params);
                params.unk_0x1D = -1;
                fn_801F06F0(self, lbl_804690F8, 0x431, lbl_8053EA10, lbl_8053EA10, &params, -1);
                fn_801F02BC(self, lbl_804690F8, 0x431, lbl_8053EA10, lbl_8053EA10, &params, -1, 0, 0);
            }
            break;
        case 1:
        case 2:
        case 3:
            fn_801B4EC8(self);
            break;
    }
}
