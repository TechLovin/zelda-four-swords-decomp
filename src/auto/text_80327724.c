// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

typedef f32 Mtx[3][4];

/* Class, slot and parameter names follow JSystem (inferred) */
class JKRArchive {
public:
    /* 0x08 */ virtual ~JKRArchive();
    /* 0x0C */ virtual void unmount();
    /* 0x10 */ virtual bool becomeCurrent(const char* path);
    /* 0x14 */ virtual void* getResource(const char* path);
    /* 0x18 */ virtual void* getResource(u32 type, const char* name);
};

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkScene {
    /* 0x0 */ u8 unk_0x0[0x4];
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ s32 unk_0x8;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
};

struct UnkActor_80327724 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x198 - 0x18];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x234 - 0x19C];
    /* 0x234 */ s32 unk_0x234; // animation frame
    /* 0x238 */ u8 unk_0x238[0x240 - 0x238];
    /* 0x240 */ s32 unk_0x240; // size: the sprite is drawn at (size + 1) times mScale
    /* 0x244 */ u8 unk_0x244[0x250 - 0x244];
    /* 0x250 */ s32 unk_0x250; // texture index
    /* 0x254 */ u8 unk_0x254[0x25C - 0x254];
    /* 0x25C */ f32 mScale;
};

// Palette remapping: entry i is the palette drawn in place of palette i.
struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
};

// Optional draw parameters of fn_802F745C and fn_802F86CC.
struct UnkDrawParams {
    /* 0x00 */ UnkPaletteMap mPaletteMap;
    /* 0x18 */ Mtx* mMtx;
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
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const char lbl_804718D0[];   /* "enemy_both2_sob.bin" */
extern const char* lbl_804AB518[4]; /* texture names */

void fn_80046898(Mtx mtx); /* PSMTXIdentity */
UnkScene* fn_802D6A9C(void);
void fn_802F745C(void* arg0, const Vec3f* pos, void* texture, UnkDrawParams* params); /* draws a texture at pos */
void fn_802F86CC(void* arg0, Vec3f* pos, void* sob, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params);
s32 fn_803075AC(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, bool arg4, s32 arg5, s32 arg6, u8 arg7, u8 arg8, u8 arg9);
void fn_80327724(UnkActor_80327724* self);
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

void fn_80327724(UnkActor_80327724* self) {
    if (0.0f == self->mScale) {
        return;
    }
    if (fn_802D6A9C()->unk_0x4 != 7 || fn_802D6A9C()->unk_0x8 != 2) {
        UnkDrawParams params;
        Mtx mtx;
        f32 scale;
        s32 index;

        UnkDrawParams_init(&params);
        fn_80046898(mtx);
        scale = (self->unk_0x240 + 1) * self->mScale;
        Mtx_setScale(mtx, scale, scale, scale);
        params.mMtx = &mtx;
        index = self->unk_0x234 + 0x141;
        if (self->mLayer < 8) {
            void* sob = lbl_8053AAF8->unk_0xA4->getResource('SOB ', lbl_804718D0);
            fn_802F86CC(lbl_8053AB10->unk_0x20, &self->mPos, sob, index, 1.0f, 1.0f, &params);
        }
        fn_803075AC(self->unk_0x198, self->mLayer, &self->mPos, self->unk_0x234 + 0x141, self->unk_0x240 != 0, 2, -1, 0, 0, 0);
    } else {
        void* texture = lbl_8053AAF8->unk_0xA4->getResource('TIMG', lbl_804AB518[self->unk_0x250]);
        if (self->mLayer < 8) {
            fn_802F745C(lbl_8053AB10->unk_0x20, &self->mPos, texture, 0);
        }
    }
}
