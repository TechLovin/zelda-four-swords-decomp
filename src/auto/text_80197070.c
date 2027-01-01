// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma readonly_strings on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef f32 Mtx[3][4];

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ s32 mState;
    /* 0x094 */ u16 mDirection;
    /* 0x096 */ u8 unk_0x096[0x138 - 0x96];
    /* 0x138 */ void* unk_0x138;
    /* 0x13C */ u8 unk_0x13C[0x230 - 0x13C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x23C - 0x234];
    /* 0x23C */ s32 unk_0x23C; // blink timer
    /* 0x240 */ u8 unk_0x240[0x24C - 0x240];
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 unk_0x250[0x254 - 0x250];
    /* 0x254 */ s32 unk_0x254; // animation frame
    /* 0x258 */ u8 unk_0x258[0x268 - 0x258];
    /* 0x268 */ u8 unk_0x268;
    /* 0x269 */ u8 unk_0x269[0x270 - 0x269];
    /* 0x270 */ f32 mShadowAlpha;
} UnkActor;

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
    /* 0x10 */ UnkColor unk_0x10;
    /* 0x14 */ s32 unk_0x14;
} UnkPaletteMap;

// Optional draw parameters of fn_801F02BC, fn_801F06F0 and fn_801EF830.
typedef struct UnkDrawParams {
    /* 0x00 */ UnkPaletteMap mPaletteMap;
    /* 0x18 */ Mtx* mMtx;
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

// First sprite of each direction, for states 2 and 3.
static const s32 sBaseFrames2[6] = { 0x1D0, 0x1E2, 0x1D6, 0x1DC, 0x1E8, 0x1EE };
static const s32 sBaseFrames3[6] = { 0x17F, 0x1CD, 0x199, 0x1B3, 0x1E7, 0x201 };

extern const f32 lbl_8053E370; /* 1.0f */

void fn_801EF830(s32 layer, Vec3f* pos, UnkDrawParams* params, s32 arg3, const char* sobName, s32 index, s32 arg6);
void fn_801F02BC(UnkActor* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6,
                 s32 arg7, s32 arg8);
void fn_801F06F0(UnkActor* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);

static inline void UnkPaletteMap_init(UnkPaletteMap* self) {
    u8 i;

    self->unk_0x10.value = -1;
    self->unk_0x14 = -1;
    for (i = 0; i < 16; i++) {
        self->mEntries[i] = i;
    }
}

static inline void UnkDrawParams_init(UnkDrawParams* self) {
    UnkPaletteMap_init(&self->mPaletteMap);
    self->mPaletteMap.unk_0x10.value = -1;
    self->mPaletteMap.unk_0x14 = 0;
    self->mMtx = NULL;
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

void fn_80197070(UnkActor* self) {
    switch (self->mState) {
    case 0: {
        UnkDrawParams params;
        s32 baseIndex;
        s32 layer;

        UnkDrawParams_init(&params);
        baseIndex = 0x9B;
        layer = 7;
        if (self->unk_0x23C == 0 || (self->unk_0x23C & 2)) {
            params.unk_0x1F = 0;
            if (self->unk_0x268 == 1) {
                baseIndex = 0x274;
            }
            if (self->unk_0x230 == 0x15) {
                layer = -1;
            }
            fn_801F06F0(self, "enemy_both2_sob.bin", baseIndex + self->unk_0x254, lbl_8053E370, lbl_8053E370, &params, layer);
        }
        break;
    }
    case 2:
        if (self->unk_0x24C == 0) {
            UnkDrawParams params;
            s32 index;

            UnkDrawParams_init(&params);
            params.unk_0x1D = 5;
            params.unk_0x30 = 0x11;
            fn_801F02BC(self, "enemy_both2_sob.bin", self->unk_0x254 + sBaseFrames2[self->mDirection], lbl_8053E370, lbl_8053E370,
                        &params, -1, 0, 0);
            params.mPaletteMap.unk_0x10.rgba.a = self->mShadowAlpha;
            index = self->unk_0x254 + sBaseFrames2[self->mDirection];
            if (self->unk_0x138 == NULL) {
                fn_801EF830(self->mLayer, &self->mPos, &params, 0x407, "enemy_both2_sob.bin", index, 0);
            }
        }
        break;
    case 3: {
        UnkDrawParams params;
        s32 index;

        UnkDrawParams_init(&params);
        params.unk_0x1F = 0;
        params.unk_0x1D = 5;
        fn_801F06F0(self, "enemy_gc_sob.bin", self->unk_0x254 + sBaseFrames3[self->mDirection], lbl_8053E370, lbl_8053E370, &params,
                    -1);
        params.mPaletteMap.unk_0x10.rgba.a = self->mShadowAlpha;
        index = self->unk_0x254 + sBaseFrames3[self->mDirection];
        if (self->unk_0x138 == NULL) {
            fn_801EF830(self->mLayer, &self->mPos, &params, 0x407, "enemy_gc_sob.bin", index, 0);
        }
        break;
    }
    }
}
