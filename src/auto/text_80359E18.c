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

struct Vec3f {
    Vec3f(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

/* same object as in text_8035B0E0.c */
struct UnkActor_80359E18 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s16 unk_0x230; /* angle */
    /* 0x232 */ u8 unk_0x232[0x23C - 0x232];
    /* 0x23C */ s16 unk_0x23C; /* angle used by subtype 4 while unk_0x230 is 0 */

    s32 getType() const { return mParams & 0x7F; }
    s32 getSubtype() const { return (mParams >> 7) & 0x1F; }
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
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const char* lbl_8053A1B8[2]; /* texture names by type */
extern const char lbl_804724E0[];   /* "otosiana_bg_s.bti" */
extern SinCosEntry lbl_8052EBC0[];  /* JMath sin/cos table, 2048 entries */
extern const f32 lbl_8054286C;      /* 0.0f */
extern const f32 lbl_80542878;      /* 1.0f */
extern const f32 lbl_805428B8;      /* 1.5f */

void fn_802F745C(void* arg0, const Vec3f* pos, void* texture, UnkDrawParams* params); /* draws a texture at pos */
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

/* sets the 3x3 part to a rotation around x, y, then z, scaled */
static inline void Mtx_setRotationScale(Mtx mtx, s16 x, s16 y, s16 z, f32 scale) {
    f32 sinX = lbl_8052EBC0[(u16)x >> 5].sin;
    f32 cosX = lbl_8052EBC0[(u16)x >> 5].cos;
    f32 sinY = lbl_8052EBC0[(u16)y >> 5].sin;
    f32 cosY = lbl_8052EBC0[(u16)y >> 5].cos;
    f32 sinZ = lbl_8052EBC0[(u16)z >> 5].sin;
    f32 cosZ = lbl_8052EBC0[(u16)z >> 5].cos;
    f32 cosXcosZ;
    f32 sinXsinY;
    f32 cosXsinZ;

    sinXsinY = sinX * sinY;
    cosXcosZ = cosX * cosZ;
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

static inline void Mtx_setColumn(Mtx mtx, int column, f32 x, f32 y, f32 z) {
    mtx[0][column] = x;
    mtx[1][column] = y;
    mtx[2][column] = z;
}

/* same, with a scale per axis */
static inline void Mtx_setRotationScale(Mtx mtx, s16 x, s16 y, s16 z, f32 scaleX, f32 scaleY, f32 scaleZ) {
    f32 sinX = lbl_8052EBC0[(u16)x >> 5].sin;
    f32 sinY = lbl_8052EBC0[(u16)y >> 5].sin;
    f32 sinZ = lbl_8052EBC0[(u16)z >> 5].sin;
    f32 cosX = lbl_8052EBC0[(u16)x >> 5].cos;
    f32 cosY = lbl_8052EBC0[(u16)y >> 5].cos;
    f32 cosZ = lbl_8052EBC0[(u16)z >> 5].cos;
    f32 cosXcosZ;
    f32 sinXsinY;
    f32 cosXsinZ;

    sinXsinY = sinX * sinY;
    cosXcosZ = cosX * cosZ;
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
extern "C" void fn_80359E18(UnkActor_80359E18* self) {
    UnkDrawParams params;
    Mtx mtx;

    UnkDrawParams_init(&params);
    Mtx_clearTranslation(mtx);
    if (self->getSubtype() == 4 && self->unk_0x230 == 0) {
        Mtx_setRotationScale(mtx, self->unk_0x23C, 0, 0, 1.0f, 1.0f, 1.0f);
    } else {
        Mtx_setRotationScale(mtx, self->unk_0x230, 0, 0, 1.0f, 1.0f, 1.0f);
    }
    params.mMtx = &mtx;
    params.unk_0x21 = 1;
    params.unk_0x1D = -2;
    params.unk_0x25 = 1;
    if (self->getType() == 1) {
        params.unk_0x24 = 1;
    }
    const char* name = lbl_8053A1B8[self->getType()];
    if (self->mLayer < 8) {
        void* texture = lbl_8053AAF8->unk_0xA4->getResource('TIMG', name);
        fn_802F745C(lbl_8053AB10->unk_0x20, &self->mPos, texture, &params);
    }

    if (self->getSubtype() < 2) {
        params.unk_0x1C = -1;
        params.unk_0x1D = -2;
        Mtx_clearTranslation(mtx);
        Mtx_setScale(mtx, 1.5f, 1.5f, 1.5f);
        params.mMtx = &mtx;
        void* texture = lbl_8053AAF8->unk_0xA4->getResource('TIMG', lbl_804724E0);
        Vec3f pos(self->mPos.x, self->mPos.y, 0.0f);
        if (self->mLayer < 8) {
            fn_802F745C(lbl_8053AB10->unk_0x20, &pos, texture, &params);
        }
    }
}
#pragma cplusplus reset
