// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

typedef f32 Mtx[3][4];

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

/* Class, slot and parameter names follow JSystem (inferred) */
class JKRArchive {
public:
    /* 0x08 */ virtual ~JKRArchive();
    /* 0x0C */ virtual void unmount();
    /* 0x10 */ virtual bool becomeCurrent(const char* path);
    /* 0x14 */ virtual void* getResource(const char* path);
    /* 0x18 */ virtual void* getResource(u32 type, const char* name);
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
};

struct UnkActor_802C99A4 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x238 - 0x18];
    /* 0x238 */ s32 mScaleX;
    /* 0x23C */ s32 mScaleZ;
    /* 0x240 */ u8 unk_0x240[0x2];
    /* 0x242 */ u8 unk_0x242;
    /* 0x243 */ u8 unk_0x243;
    /* 0x244 */ s32 mAlpha;
};

union UnkColor {
    struct {
        /* 0x0 */ u8 r;
        /* 0x1 */ u8 g;
        /* 0x2 */ u8 b;
        /* 0x3 */ u8 a;
    } c;
    s32 rgba;
};

// Palette remapping: entry i is the palette drawn in place of palette i.
struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ UnkColor unk_0x10;
    /* 0x14 */ UnkColor unk_0x14;
};

// Optional draw parameters of fn_802F745C.
struct UnkDrawParams {
    /* 0x00 */ UnkPaletteMap mPaletteMap;
    /* 0x18 */ Mtx* mMtx;
    /* 0x1C */ s8 unk_0x1C;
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
extern const char lbl_8046D818[]; /* "black.bti" */

void fn_802F745C(void* arg0, const Vec3f* pos, void* texture, UnkDrawParams* params); /* draws a texture at pos */
void fn_802C99A4(UnkActor_802C99A4* self);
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

static inline void UnkColor_set(UnkColor* self, u8 r, u8 g, u8 b, u8 a) {
    self->c.r = r;
    self->c.g = g;
    self->c.b = b;
    self->c.a = a;
}

static inline void UnkPaletteMap_init(UnkPaletteMap* self) {
    u8 i;

    self->unk_0x10.rgba = -1;
    self->unk_0x14.rgba = -1;
    for (i = 0; i < 16; i++) {
        self->mEntries[i] = i;
    }
}

static inline void UnkDrawParams_init(UnkDrawParams* self) {
    UnkPaletteMap_init(&self->mPaletteMap);
    self->mPaletteMap.unk_0x10.rgba = -1;
    self->mPaletteMap.unk_0x14.rgba = 0;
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
void fn_802C99A4(UnkActor_802C99A4* self) {
    UnkDrawParams params;
    Mtx mtx;
    void* texture;

    UnkDrawParams_init(&params);
    Mtx_clearTranslation(mtx);
    if (self->unk_0x242 == 0) {
        params.unk_0x1C = 1;
        params.unk_0x1D = 1;
    } else {
        params.unk_0x1C = -1;
        params.unk_0x1D = 0;
    }
    Mtx_setScale(mtx, self->mScaleX, 1.0f, self->mScaleZ);
    UnkColor_set(&params.mPaletteMap.unk_0x10, 255, 255, 255, self->mAlpha);
    UnkColor_set(&params.mPaletteMap.unk_0x14, 0, 0, 0, self->mAlpha);
    params.mMtx = &mtx;
    texture = lbl_8053AAF8->unk_0xA4->getResource('TIMG', lbl_8046D818);
    if (self->mLayer < 8) {
        fn_802F745C(lbl_8053AB10->unk_0x20, &self->mPos, texture, &params);
    }
}
#pragma cplusplus reset
