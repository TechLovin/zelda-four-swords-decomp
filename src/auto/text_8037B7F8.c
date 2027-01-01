// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkStruct_80316E34 UnkStruct_80316E34;

typedef struct UnkActor_8037B7F8 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x198 - 0x18];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x238 - 0x234];
    /* 0x238 */ s32 unk_0x238; /* animation frame */
    /* 0x23C */ u8 unk_0x23C[0x244 - 0x23C];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248; /* column of lbl_80475498 */
    /* 0x24C */ u8 unk_0x24C[0x258 - 0x24C];
    /* 0x258 */ s32 mKind;
    /* 0x25C */ s32 mSprite; /* first sprite */
    /* 0x260 */ s32 mFile;   /* sprite file: 0 enemy_gc, 1 enemy_both, otherwise enemy_both2 */
    /* 0x264 */ s32 unk_0x264; /* row of lbl_80475498 */
    /* 0x268 */ u8 unk_0x268[0x270 - 0x268];
    /* 0x270 */ u8 mAlpha;
    /* 0x271 */ u8 unk_0x271[0x274 - 0x271];
    /* 0x274 */ UnkStruct_80316E34* unk_0x274;
} UnkActor_8037B7F8;

typedef union UnkColor {
    s32 rgba;
    struct {
        u8 r;
        u8 g;
        u8 b;
        u8 a;
    } c;
} UnkColor;

// Palette remapping: entry i is the palette drawn in place of palette i.
typedef struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ UnkColor unk_0x10;
    /* 0x14 */ s32 unk_0x14;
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

/* per kind: first sprite, sprite file */
const s16 lbl_804753C0[54][2] = {
    { 0x386, 2 }, { 0x1AB, 2 }, { 0x09B, 2 }, { 0x3A4, 2 }, { 0x388, 2 }, { 0x394, 2 }, { 0x3B4, 2 }, { 0x0D5, 0 },
    { 0x232, 2 }, { 0x234, 2 }, { 0x236, 2 }, { 0x259, 2 }, { 0x25F, 2 }, { 0x24F, 2 }, { 0x0C3, 1 }, { 0x218, 2 },
    { 0x26B, 2 }, { 0x2B1, 0 }, { 0x2B6, 0 }, { 0x2B4, 0 }, { 0x2B8, 0 }, { 0x000, 3 }, { 0x07F, 1 }, { 0x04D, 1 },
    { 0x06F, 1 }, { 0x059, 1 }, { 0x30F, 2 }, { 0x2BD, 2 }, { 0x2C0, 2 }, { 0x0EC, 1 }, { 0x0F4, 1 }, { 0x0FC, 1 },
    { 0x2D2, 0 }, { 0x2E6, 0 }, { 0x37E, 2 }, { 0x0C0, 2 }, { 0x17F, 0 }, { 0x199, 0 }, { 0x1B3, 0 }, { 0x1CD, 0 },
    { 0x1E7, 0 }, { 0x201, 0 }, { 0x315, 2 }, { 0x148, 1 }, { 0x14C, 1 }, { 0x14A, 1 }, { 0x152, 1 }, { 0x154, 1 },
    { 0x146, 1 }, { 0x138, 1 }, { 0x4E2, 0 }, { 0x4F0, 0 }, { 0x4FE, 0 }, { 0x50A, 0 },
};

/* sprite offsets */
const s32 lbl_80475498[11][4] = {
    { 0, 0, 0, 0 },     { 1, 1, 1, 1 },  { 0, 2, 4, 6 }, { 0, 3, 6, 9 }, { 0, 4, 8, 12 },       { 0, 6, 12, 17 },
    { 0, 8, 16, 24 },   { 0, 2, 4, 0 },  { 0, 2, 4, 7 }, { 19, 20, 21, 38 }, { 6, 7, 8, 9 },
};

const char lbl_80475548[] = "enemy_gc_sob.bin";
const char lbl_8047555C[] = "enemy_both2_sob.bin";
const char lbl_80475570[] = "enemy_both_sob.bin";

extern const f32 lbl_80543054; /* 1.0f */

void fn_801F06F0(UnkActor_8037B7F8* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);
void fn_801F0E34(UnkActor_8037B7F8* actor, u32 soundId, s32 arg2);
s32 fn_803075AC(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, u8 arg4, s32 arg5, s32 arg6, u8 arg7, u8 arg8, u8 arg9);
void fn_80307AC8(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
s32 fn_80316E34(UnkStruct_80316E34* self);
s32 fn_80316E74(UnkStruct_80316E34* self, s32 arg1);

static inline void UnkPaletteMap_init(UnkPaletteMap* self) {
    u8 i;

    self->unk_0x10.rgba = -1;
    self->unk_0x14 = -1;
    for (i = 0; i < 16; i++) {
        self->mEntries[i] = i;
    }
}

static inline void UnkDrawParams_init(UnkDrawParams* self) {
    UnkPaletteMap_init(&self->mPaletteMap);
    self->mPaletteMap.unk_0x10.rgba = -1;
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

void fn_8037B7F8(UnkActor_8037B7F8* self) {
    if (self->mState == 5 && self->unk_0x274 != NULL) {
        u32 soundId = fn_80316E74(self->unk_0x274, self->unk_0x244);
        if (soundId != 0xFFFFFFFF) {
            fn_801F0E34(self, soundId, 0);
        }
    }

    if (self->mState == 4) {
        return;
    }
    if (self->mKind == 0x15) {
        return;
    }

    if (self->mKind == 0x11 && self->mState == 2) {
        fn_801F06F0(self, lbl_80475548, 0x2B1, 1.0f, 1.0f, NULL, 7);
    } else if (self->mKind == 0x12 || self->mKind == 0x13 || self->mKind == 0x14) {
        UnkDrawParams params;

        UnkDrawParams_init(&params);
        params.mPaletteMap.unk_0x10.c.a = self->mAlpha;
        fn_801F06F0(self, lbl_80475548, self->mSprite + self->unk_0x238 + lbl_80475498[self->unk_0x264][self->unk_0x248],
                    1.0f, 1.0f, &params, 7);
    } else if (self->mKind == 0x23 && self->unk_0x274 != NULL && fn_80316E34(self->unk_0x274) >= 0) {
        fn_801F06F0(self, lbl_8047555C, self->mSprite + fn_80316E34(self->unk_0x274), 1.0f, 1.0f, NULL, 7);
        fn_803075AC(self->unk_0x198, self->mLayer, &self->mPos, self->mSprite + fn_80316E34(self->unk_0x274), 0, 2, -1, 0, 0, 0);
    } else if (self->mFile == 0) {
        fn_801F06F0(self, lbl_80475548, self->mSprite + self->unk_0x238 + lbl_80475498[self->unk_0x264][self->unk_0x248],
                    1.0f, 1.0f, NULL, -1);
    } else if (self->mFile == 1) {
        fn_801F06F0(self, lbl_80475570, self->mSprite + self->unk_0x238 + lbl_80475498[self->unk_0x264][self->unk_0x248],
                    1.0f, 1.0f, NULL, 7);
        fn_80307AC8(self->unk_0x198, self->mLayer, &self->mPos,
                    self->mSprite + self->unk_0x238 + lbl_80475498[self->unk_0x264][self->unk_0x248], 0, 0, -1);
    } else {
        fn_801F06F0(self, lbl_8047555C, self->mSprite + self->unk_0x238 + lbl_80475498[self->unk_0x264][self->unk_0x248],
                    1.0f, 1.0f, NULL, 7);
        fn_803075AC(self->unk_0x198, self->mLayer, &self->mPos,
                    self->mSprite + self->unk_0x238 + lbl_80475498[self->unk_0x264][self->unk_0x248], 0, 2, -1, 0, 0, 0);
    }
}
