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

struct ResTIMG {
    /* 0x0 */ u8 format;
    /* 0x1 */ u8 transparency;
    /* 0x2 */ u16 width;
    /* 0x4 */ u16 height;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
};

struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
};

struct UnkVec2 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
};

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

/* same object as in text_80289F6C.c */
struct UnkStruct_80289F6C {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 unk_0x090; /* placement parameters */
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ UnkVec2 unk_0x230; /* unk_0x238 in texture repeats */
    /* 0x238 */ UnkVec2 unk_0x238; /* size */
    /* 0x240 */ ResTIMG* unk_0x240;
    /* 0x244 */ u8 unk_0x244;

    /* 0, 1: along y; 2, 3: along x */
    s32 getDirection() const { return (unk_0x090 >> 12) & 0x1F; }
};

/* Palette remapping: entry i is the palette drawn in place of palette i. */
struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
};

/* Optional draw parameters of fn_802F745C. */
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
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const char* lbl_8053A198;   /* texture name */
extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */

void fn_80046CFC(Mtx mtx, f32 x, f32 y, f32 z); /* PSMTXTrans */
void fn_802F745C(void* arg0, const Vec3f* pos, void* texture, UnkDrawParams* params); /* draws a texture at pos */
}

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline void Mtx_clearTranslation(Mtx mtx) {
    mtx[0][3] = 0.0f;
    mtx[1][3] = 0.0f;
    mtx[2][3] = 0.0f;
}

/* sets the 3x3 part to a rotation around x, y, then z, scaled */
static inline void Mtx_setRotationScale(Mtx mtx, s16 x, s16 y, s16 z, f32 scaleX, f32 scaleY, f32 scaleZ) {
    f32 sinX = lbl_8052EBC0[(u16)x >> 5].sin;
    f32 cosX = lbl_8052EBC0[(u16)x >> 5].cos;
    f32 sinY = lbl_8052EBC0[(u16)y >> 5].sin;
    f32 cosY = lbl_8052EBC0[(u16)y >> 5].cos;
    f32 sinZ = lbl_8052EBC0[(u16)z >> 5].sin;
    f32 cosZ = lbl_8052EBC0[(u16)z >> 5].cos;
    f32 cosXcosZ;
    f32 sinXsinY;
    f32 cosXsinZ;
    f32 sinXsinZ;
    f32 sinXcosZ;

    sinXsinZ = sinX * sinZ;
    cosXcosZ = cosX * cosZ;
    sinXsinY = sinX * sinY;
    cosXsinZ = cosX * sinZ;
    sinXcosZ = sinX * cosZ;

    mtx[0][0] = scaleX * (cosY * cosZ);
    mtx[1][0] = scaleX * (cosY * sinZ);
    mtx[2][0] = scaleX * -sinY;
    mtx[0][1] = scaleY * (sinXsinY * cosZ - cosXsinZ);
    mtx[1][1] = scaleY * (sinXsinY * sinZ + cosXcosZ);
    mtx[2][1] = scaleY * (sinX * cosY);
    mtx[0][2] = scaleZ * (cosXcosZ * sinY + sinXsinZ);
    mtx[1][2] = scaleZ * (cosXsinZ * sinY - sinXcosZ);
    mtx[2][2] = scaleZ * (cosX * cosY);
}

static inline void Mtx_setRotationScaleXYZ(Mtx mtx, s16 x, s16 y, s16 z, f32 scaleX, f32 scaleY, f32 scaleZ) {
    f32 cosXcosZ, cosXsinZ, sinXsinY;
    f32 sinX, sinY, sinZ;
    f32 cosX, cosY, cosZ;

    sinX = sinShort(x);
    sinY = sinShort(y);
    sinZ = sinShort(z);
    cosX = cosShort(x);
    cosY = cosShort(y);
    cosZ = cosShort(z);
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

/* same, the x and z scales given together */
static inline void Mtx_setRotationScaleXZ(Mtx mtx, s16 x, s16 y, s16 z, const UnkVec2& scaleXZ, f32 scaleY) {
    f32 sinX = sinShort(x);
    f32 cosX = cosShort(x);
    f32 sinY = sinShort(y);
    f32 cosY = cosShort(y);
    f32 sinZ = sinShort(z);
    f32 cosZ = cosShort(z);
    f32 scaleX = scaleXZ.x;
    f32 scaleZ = scaleXZ.y;
    f32 cosXcosZ = cosX * cosZ;
    f32 sinXsinY = sinX * sinY;
    f32 cosXsinZ = cosX * sinZ;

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
extern "C" void fn_802896A8(UnkStruct_80289F6C* self) {
    UnkDrawParams params;
    Mtx mtx;

    UnkDrawParams_init(&params);
    params.unk_0x1D = -1;
    switch (self->getDirection()) {
    case 0:
        fn_80046CFC(mtx, self->unk_0x240->width * self->unk_0x230.x / 2.0f, 0.0f,
                    -self->unk_0x240->height * self->unk_0x230.y / 2.0f);
        break;
    case 1:
        fn_80046CFC(mtx, -self->unk_0x240->width * self->unk_0x230.x / 2.0f, 0.0f,
                    -self->unk_0x240->height * self->unk_0x230.y / 2.0f);
        break;
    case 2:
        fn_80046CFC(mtx, self->unk_0x240->width * self->unk_0x230.x / 2.0f, 0.0f,
                    -self->unk_0x240->height * self->unk_0x230.y / 2.0f);
        break;
    case 3:
        fn_80046CFC(mtx, self->unk_0x240->width * self->unk_0x230.x / 2.0f, 0.0f,
                    self->unk_0x240->height * self->unk_0x230.y / 2.0f);
        break;
    default:
        Mtx_clearTranslation(mtx);
        break;
    }
    f32 scaleX = self->unk_0x230.x;
    f32 scaleZ = self->unk_0x230.y;
    Mtx_setRotationScaleXYZ(mtx, 0, 0, 0, scaleX, 1.0f, scaleZ);
    params.mMtx = &mtx;
    params.unk_0x21 = 1;
    params.unk_0x1D = -2;
    const char* name = lbl_8053A198;
    if (self->mLayer < 8) {
        void* texture = lbl_8053AAF8->unk_0xA4->getResource('TIMG', name);
        fn_802F745C(lbl_8053AB10->unk_0x20, &self->mPos, texture, &params);
    }
}
#pragma cplusplus reset
