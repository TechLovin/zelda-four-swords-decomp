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

typedef struct UnkActor_802C1EC4 {
    /* 0x000 */ u8 unk_0x000[0xC4];
    /* 0x0C4 */ u8 unk_0x0C4;
    /* 0x0C8 */ s32 unk_0x0C8;
    /* 0x0CC */ u8 unk_0x0CC[0x240 - 0xCC];
    /* 0x240 */ s32 mState;
    /* 0x244 */ u8 unk_0x244[0x27C - 0x244];
    /* 0x27C */ s32 unk_0x27C;
    /* 0x280 */ s32 mFrame;
    /* 0x284 */ u8 unk_0x284[0x294 - 0x284];
    /* 0x294 */ s32 mTimer;
    /* 0x298 */ u8 unk_0x298[0x2AC - 0x298];
    /* 0x2AC */ s8 unk_0x2AC;
    /* 0x2AD */ u8 mAlpha;
    /* 0x2AE */ u8 unk_0x2AE[0x2B4 - 0x2AE];
    /* 0x2B4 */ u8 unk_0x2B4;
} UnkActor_802C1EC4;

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

extern const char lbl_8046D580[];
extern const f32 lbl_80540C7C;

u8 fn_8023CA88(s32 index);
u8 fn_8023CB24(s32 index);
void fn_801F02BC(UnkActor_802C1EC4* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6,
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

void fn_802C1EC4(UnkActor_802C1EC4* self) {
    if (self->unk_0x27C != 8 && self->unk_0x2B4 && self->mFrame < 16 && self->mState >= 2) {
        UnkDrawParams params;
        s32 index;
        s32 arg6;
        u8 arg8;

        UnkDrawParams_init(&params);
        params.mPaletteMap.unk_0x10.rgba.a = self->mAlpha;

        // Blink faster and faster as the timer goes up.
        if (self->mTimer >= 11220) {
            if (self->mTimer & 2) {
                params.mPaletteMap.unk_0x10.rgba.a = 0;
            }
        } else if (self->mTimer >= 11040) {
            if (self->mTimer & 4) {
                params.mPaletteMap.unk_0x10.rgba.a = 0;
            }
        } else if (self->mTimer >= 10920) {
            if (self->mTimer & 8) {
                params.mPaletteMap.unk_0x10.rgba.a = 0;
            }
        } else if (self->mTimer >= 10800) {
            if (self->mTimer & 0x10) {
                params.mPaletteMap.unk_0x10.rgba.a = 0;
            }
        }

        if (self->unk_0x0C4) {
            params.unk_0x20 = 0;
            params.unk_0x1D = fn_8023CB24(self->unk_0x0C8) + 1;
            params.unk_0x1C = fn_8023CA88(self->unk_0x0C8);
        } else {
            params.unk_0x1C = self->unk_0x2AC;
        }

        index = self->mFrame;
        if (self->unk_0x2AC) {
            index += 10;
        }
        params.unk_0x2D = 1;

        arg8 = self->unk_0x0C4;
        if (self->mState == 7 || self->mState == 10 || (self->unk_0x27C == 2 && !self->unk_0x0C4)) {
            arg8 = 1;
            params.unk_0x1D = 7;
        }

        arg6 = 7;
        if (self->unk_0x0C4) {
            arg6 = -1;
        }
        fn_801F02BC(self, lbl_8046D580, index + 0x2D, lbl_80540C7C, lbl_80540C7C, &params, arg6, 0, arg8);

        if (self->mState == 7) {
            self->unk_0x0C4 = 0;
        }
    }
}
