// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

typedef f32 Mtx[3][4];

struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
}; // size 0x8

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkBox {
    /* 0x0 */ Vec2f from;
    /* 0x8 */ Vec2f to;
}; // size 0x10

struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC; // layers 0-7
};

// same actor as in text_80172BC8.c and text_80175024.c
struct UnkActor_80172900 {
    s32 getKind() const { return (u8)mParams; }

    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x198 - 0x94];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 mPalette; // drawn in place of palette 1
    /* 0x235 */ u8 unk_0x235[0x23C - 0x235];
    /* 0x23C */ s32 unk_0x23C; // 1: drawn at twice the size
    /* 0x240 */ u8 unk_0x240[0x264 - 0x240];
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ u8 unk_0x268[0x280 - 0x268];
    /* 0x280 */ s32 unk_0x280; // animation frame
};

// Palette remapping: entry i is the palette drawn in place of palette i.
struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
};

// Optional draw parameters of fn_802F86CC.
struct UnkDrawParams {
    /* 0x00 */ UnkPaletteMap mPaletteMap;
    /* 0x18 */ Mtx* mMtx;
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
};

extern "C" {
extern const char lbl_80466808[]; /* "enemy_gc_sob.bin" */
extern u8 lbl_8053AB60;

void fn_80172BC8(UnkActor_80172900* self);
void fn_801EF574(const char* fileName, s32 index, const Vec3f* pos, const UnkDrawParams* baseParams);
void fn_801F02BC(UnkActor_80172900* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6,
                 s32 arg7, s32 arg8);
UnkScene* fn_802D6A9C(void);
s32 fn_803075AC(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, bool arg4, s32 arg5, s32 arg6, u8 arg7, u8 arg8, u8 arg9);
}

static inline void Mtx_clearTranslation(Mtx mtx) {
    mtx[0][3] = 0.0f;
    mtx[1][3] = 0.0f;
    mtx[2][3] = 0.0f;
}

/* sets the 3x3 part to a scale */
static inline void Mtx_setScale(Mtx mtx, f32 x, f32 y, f32 z) {
    mtx[0][0] = x;
    mtx[0][1] = 0.0f;
    mtx[0][2] = 0.0f;
    mtx[1][0] = 0.0f;
    mtx[1][1] = y;
    mtx[1][2] = 0.0f;
    mtx[2][0] = 0.0f;
    mtx[2][1] = 0.0f;
    mtx[2][2] = z;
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
    self->mMtx = 0;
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

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80172900(UnkActor_80172900* self) {
    UnkDrawParams params;
    Mtx mtx;

    UnkDrawParams_init(&params);
    Mtx_clearTranslation(mtx);
    if (lbl_8053AB60 != 1) {
        if (self->getKind() == 7 || self->getKind() == 8) {
            fn_80172BC8(self);
            return;
        }

        BOOL isLarge = FALSE;
        params.mPaletteMap.mEntries[1] = self->mPalette;
        if (self->unk_0x230 == 6 && self->unk_0x264 >= 3) {
            params.unk_0x30 = 0x11;
        }
        if (self->mLayer >= 8) {
            if (self->unk_0x23C == 1) {
                Mtx_setScale(mtx, 2.0f, 2.0f, 2.0f);
                params.mMtx = &mtx;
                isLarge = TRUE;
            }

            UnkBox box = fn_802D6A9C()->unk_0xCC;
            Vec3f pos;

            pos.x = self->mPos.x;
            pos.y = self->mPos.y;
            pos.z = self->mPos.z;
            pos.x += box.from.x;
            pos.y += box.from.y;
            if (self->getKind() != 6) {
                fn_801EF574(lbl_80466808, self->unk_0x280 + 0x226, &pos, &params);
            }
            fn_803075AC(self->unk_0x198, self->mLayer, &self->mPos, self->unk_0x280 + 0x318, isLarge, 2, -1, 0, 0, 0);
        } else {
            fn_801F02BC(self, lbl_80466808, self->unk_0x280 + 0x226, 1.0f, 1.0f, &params, 7, 0, 0);
        }
    }
}
#pragma cplusplus reset
