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

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
};

struct UnkColor {
    UnkColor() { set(0xFFFFFFFF); }

    void set(u32 rgba) { *(u32*)&r = rgba; }

    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
}; // size 0x4

// Palette remapping: entry i is the palette drawn in place of palette i.
struct UnkPaletteMap {
    UnkPaletteMap() {
        for (u8 i = 0; i < 16; i++) {
            mEntries[i] = i;
        }
    }

    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ UnkColor unk_0x10;
    /* 0x14 */ UnkColor unk_0x14;
}; // size 0x18

// Optional draw parameters of fn_802F745C.
struct UnkDrawParams {
    UnkDrawParams() {
        mPaletteMap.unk_0x10.set(0xFFFFFFFF);
        mPaletteMap.unk_0x14.set(0);
        mMtx = 0;
        unk_0x1C = 0;
        unk_0x1D = 0;
        unk_0x1E = 0;
        unk_0x1F = 1;
        unk_0x20 = 1;
        unk_0x21 = 0;
        unk_0x22 = 0;
        unk_0x23 = 0;
        unk_0x24 = 0;
        unk_0x25 = 0;
        unk_0x26 = 1;
        unk_0x28 = 3;
        unk_0x2C = 1;
        unk_0x2D = 0;
        unk_0x2E = 0;
        unk_0x30 = -1;
        unk_0x34 = 0;
        unk_0x38 = 2;
    }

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
}; // size 0x3C

struct UnkActor_801060A0 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x238 - 0x18];
    /* 0x238 */ UnkDrawParams mDrawParams;
    /* 0x274 */ u8 unk_0x274[0x280 - 0x274];
    /* 0x280 */ f32 unk_0x280; // scales of a matrix that isn't used for drawing
    /* 0x284 */ f32 unk_0x284;
    /* 0x288 */ f32 mScaleX;
    /* 0x28C */ f32 mScaleZ;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const char* lbl_80539EC8;
extern const f32 lbl_8053C274; /* 0.0f */
extern const f32 lbl_8053C278; /* 1.0f */

void fn_80046CFC(Mtx mtx, f32 x, f32 y, f32 z); /* PSMTXTrans */
f64 fn_8006FCD4(f64 x);                         /* cos */
f64 fn_8007023C(f64 x);                         /* sin */
void fn_801F5778(UnkActor_801060A0* self);
void fn_802F745C(void* arg0, const Vec3f* pos, void* texture, UnkDrawParams* params); /* draws a texture at pos */
void fn_801060A0(UnkActor_801060A0* self);
}

static inline f32 cosf(f32 x) {
    return (f32)fn_8006FCD4(x);
}

static inline f32 sinf(f32 x) {
    return (f32)fn_8007023C(x);
}

/* sets the 3x3 part to a rotation around x, y, then z, scaled */
static inline void Mtx_setRotationScale(Mtx mtx, f32 x, f32 y, f32 z, f32 scaleX, f32 scaleY, f32 scaleZ) {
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

    mtx[0][0] = scaleX * (cosY * cosZ);
    mtx[1][0] = scaleX * (cosY * sinZ);
    mtx[2][0] = scaleX * -sinY;
    mtx[0][1] = scaleY * (sinXsinY * cosZ - cosXsinZ);
    mtx[1][1] = scaleY * (sinXsinY * sinZ + cosXcosZ);
    mtx[2][1] = scaleY * (sinX * cosY);
    mtx[0][2] = scaleZ * (cosXcosZ * sinY + sinX * sinZ);
    mtx[1][2] = scaleZ * (cosXsinZ * sinY - sinX * cosZ);
    mtx[2][2] = scaleZ * (cosX * cosY);
}



void fn_801060A0(UnkActor_801060A0* self) {
    Mtx mtx;
    UnkDrawParams params;
    Mtx mtx2;
    f32 scaleX;
    f32 scaleZ;

    fn_801F5778(self);
    self->mDrawParams.unk_0x1D = -1;
    fn_80046CFC(mtx, lbl_8053C274, lbl_8053C274, lbl_8053C274);
    scaleX = self->mScaleX;
    scaleZ = self->mScaleZ;
    Mtx_setRotationScale(mtx, lbl_8053C274, lbl_8053C274, lbl_8053C274, scaleX, lbl_8053C278, scaleZ);
    self->mDrawParams.mMtx = &mtx;

    params.unk_0x1D = 0;
    fn_80046CFC(mtx2, lbl_8053C274, lbl_8053C274, lbl_8053C274);
    scaleX = self->unk_0x280;
    scaleZ = self->unk_0x284;
    Mtx_setRotationScale(mtx2, lbl_8053C274, lbl_8053C274, lbl_8053C274, scaleX, lbl_8053C278, scaleZ);
    params.mMtx = &mtx2;

    const char* name = lbl_80539EC8;
    if (self->mLayer < 8) {
        void* texture = lbl_8053AAF8->unk_0xA4->getResource('TIMG', name);
        fn_802F745C(lbl_8053AB10->unk_0x20, &self->mPos, texture, &self->mDrawParams);
    }
}
