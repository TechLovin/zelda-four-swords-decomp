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

typedef struct UnkActor_802C0278 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x198 - 0x18];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 unk_0x230; /* not drawn when 1 */
    /* 0x234 */ u8 unk_0x234[0x238 - 0x234];
    /* 0x238 */ s32 unk_0x238; /* animation frame */
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ u8 unk_0x240[0x248 - 0x240];
    /* 0x248 */ s32 unk_0x248; /* blinks when not 0 */
    /* 0x24C */ s32 mAlpha;
    /* 0x250 */ u8 unk_0x250[0x254 - 0x250];
    /* 0x254 */ s32 unk_0x254; /* remaining time, blinks when low */
} UnkActor_802C0278;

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

// Optional draw parameters of fn_801F06F0.
typedef struct UnkDrawParams {
    /* 0x00 */ UnkPaletteMap mPaletteMap;
    /* 0x18 */ s32 unk_0x18;
    /* 0x1C */ s8 unk_0x1C;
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

extern const char lbl_8046D54C[]; /* "enemy_both2_sob.bin" */
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80540C38; /* 1.0f */
extern const f32 lbl_80540C40; /* 0.0f */
extern const f32 lbl_80540C44; /* shadow size */

void fn_80158B5C(void* arg0, s32 layer, Vec3f* pos, GXColor color, f32 size);
void fn_801F06F0(UnkActor_802C0278* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);
s32 fn_803075AC(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, u8 arg4, s32 arg5, s32 arg6, u8 arg7, u8 arg8, u8 arg9);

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

static inline void drawShadow(s32 layer, Vec3f* pos, GXColor color, f32 size) {
    fn_80158B5C(lbl_8053AB10->unk_0x2C, layer, pos, color, size);
}

void fn_802C0278(UnkActor_802C0278* self) {
    if (self->unk_0x230 != 1) {
        s32 layer = self->mLayer;
        GXColor color;

        if (layer == 0) {
            UnkDrawParams params;

            UnkDrawParams_init(&params);
            params.mPaletteMap.unk_0x10.rgba.a = self->mAlpha;
            if (self->mPos.z != lbl_80540C40) {
                fn_801F06F0(self, lbl_8046D54C, self->unk_0x238 + 0x40, lbl_80540C38, lbl_80540C38, &params, 0);
            } else if (self->unk_0x23C == 2) {
                fn_801F06F0(self, lbl_8046D54C, self->unk_0x238 + 0x20C, lbl_80540C38, lbl_80540C38, &params, 0);
            } else {
                fn_801F06F0(self, lbl_8046D54C, self->unk_0x238 + 0x182, lbl_80540C38, lbl_80540C38, &params, 0);
            }
        } else if ((self->unk_0x248 == 0 || (self->unk_0x248 != 0 && !(self->unk_0x248 & 3))) &&
                   (self->unk_0x254 >= 0x78 || (self->unk_0x254 != 0 && !(self->unk_0x254 & 3)))) {
            if (self->mPos.z != lbl_80540C40) {
                fn_803075AC(self->unk_0x198, layer, &self->mPos, self->unk_0x238 + 0x40, 0, 2, -1, 0, 0, 0);
            } else if (self->unk_0x23C == 2) {
                fn_803075AC(self->unk_0x198, layer, &self->mPos, self->unk_0x238 + 0x20C, 0, 2, -1, 0, 0, 0);
            } else {
                fn_803075AC(self->unk_0x198, layer, &self->mPos, self->unk_0x238 + 0x182, 0, 2, -1, 0, 0, 0);
            }
        }

        color.r = 0;
        color.g = 0;
        color.b = 0;
        color.a = 0x80;
        drawShadow(self->mLayer, &self->mPos, color, lbl_80540C44);
    }
}
