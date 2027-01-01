// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

typedef f32 Mtx[3][4];

struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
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

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
};

struct UnkObject_8019E37C {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x264 - 0x18];
    /* 0x264 */ s32 unk_0x264; // frame of the animation
    /* 0x268 */ s32 unk_0x268; // kind of sprite
    /* 0x26C */ u8 unk_0x26C[0x290 - 0x26C];
    /* 0x290 */ f32 mScale;
    /* 0x294 */ f32 mRotationY; // 0x10000 is a full turn
    /* 0x298 */ f32 mAlpha;
};

union UnkColor {
    s32 value;
    GXColor rgba;
};

// Palette remapping: entry i is the palette drawn in place of palette i.
struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ UnkColor unk_0x10;
    /* 0x14 */ UnkColor unk_0x14;
};

// Optional draw parameters of fn_802F86CC.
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
extern const char lbl_80468480[]; /* "enemy_both2_sob.bin" */
extern const f32 lbl_8053E460;    /* 1.0f */
extern const f32 lbl_8053E464;    /* 0.0f */
extern const f32 lbl_8053E468;    /* -10430.2f, angle units per radian */

f64 fn_8006FCD4(f64 x); /* cos */
f64 fn_8007023C(f64 x); /* sin */
void fn_802F86CC(void* arg0, Vec3f* pos, void* sob, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params);
void fn_8019E480(UnkObject_8019E37C* self);
}

static inline f32 cosf(f32 x) {
    return (f32)fn_8006FCD4(x);
}

static inline f32 sinf(f32 x) {
    return (f32)fn_8007023C(x);
}

static inline void Mtx_setTranslation(Mtx mtx, f32 x, f32 y, f32 z) {
    mtx[0][3] = x;
    mtx[1][3] = y;
    mtx[2][3] = z;
}

/* sets the 3x3 part to a rotation around x, y, then z, scaled */
static inline void Mtx_setRotationScale(Mtx mtx, f32 x, f32 y, f32 z, f32 scale) {
    f32 cosXcosZ, cosXsinZ, sinXsinY;
    f32 sinX, sinY, sinZ;
    f32 cosX, cosY, cosZ;

    sinX = sinf(x);
    sinY = sinf(y);
    sinZ = sinf(z);
    cosX = cosf(x);
    cosY = cosf(y);
    cosZ = cosf(z);
    cosXcosZ = cosX * cosZ;
    sinXsinY = sinX * sinY;
    cosXsinZ = cosX * sinZ;

    mtx[0][0] = scale * (cosY * cosZ);
    mtx[1][0] = scale * (cosY * sinZ);
    mtx[2][0] = scale * -sinY;
    mtx[0][1] = scale * (sinXsinY * cosZ - cosXsinZ);
    mtx[1][1] = scale * (sinXsinY * sinZ + cosXcosZ);
    mtx[2][1] = scale * (sinX * cosY);
    mtx[0][2] = scale * (cosXcosZ * sinY + sinX * sinZ);
    mtx[1][2] = scale * (cosXsinZ * sinY - sinX * cosZ);
    mtx[2][2] = scale * (cosX * cosY);
}

static inline void drawSprite(UnkObject_8019E37C* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params) {
    if (self->mLayer < 8) {
        void* sob = lbl_8053AAF8->unk_0xA4->getResource('SOB ', fileName);
        fn_802F86CC(lbl_8053AB10->unk_0x20, &self->mPos, sob, index, scaleX, scaleY, params);
    }
}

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

void fn_8019E480(UnkObject_8019E37C* self) {
    UnkDrawParams params;
    Mtx mtx;
    s32 index;
    f32 rotationY;
    f32 scale;

    UnkDrawParams_init(&params);
    index = 0;
    Mtx_setTranslation(mtx, lbl_8053E464, lbl_8053E464, lbl_8053E464);
    rotationY = self->mRotationY / lbl_8053E468;
    scale = self->mScale;
    Mtx_setRotationScale(mtx, lbl_8053E464, rotationY, lbl_8053E464, scale);
    params.mMtx = &mtx;

    switch (self->unk_0x268) {
    case 3:
        break;
    case 4:
        index = 0xD;
        params.unk_0x30 = 0x11;
        break;
    case 2:
        index = 9;
        break;
    case 1:
        index = 0x1D;
        break;
    }

    params.mPaletteMap.unk_0x10.rgba.a = self->mAlpha;
    index += self->unk_0x264;
    if (self->mLayer < 8) {
        void* sob = lbl_8053AAF8->unk_0xA4->getResource('SOB ', lbl_80468480);
        fn_802F86CC(lbl_8053AB10->unk_0x20, &self->mPos, sob, index, lbl_8053E460, lbl_8053E460, &params);
    }
}
