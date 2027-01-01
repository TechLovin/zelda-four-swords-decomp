// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
typedef f32 Mtx[3][4];

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

class UnkActor_80170008 {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual u8 unkVirtual_0x34();

    /* 0x004 */ u8 unk_0x004[0xC - 0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0x244 - 0x96];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ u8 unk_0x248[0x258 - 0x248];
    /* 0x258 */ s32 mFrame; // sprite index, from 0x7F
    /* 0x25C */ u8 unk_0x25C[0x274 - 0x25C];
    /* 0x274 */ u8 mPalette;
    /* 0x275 */ u8 unk_0x275[0x278 - 0x275];
    /* 0x278 */ f32 mRotationY;
    /* 0x27C */ f32 mScale;
    /* 0x280 */ u8 unk_0x280[0x29C - 0x280];
    /* 0x29C */ Vec3f mBodyPos[10];
    /* 0x314 */ Vec3f mTailPos;
};

// Palette remapping: entry i is the palette drawn in place of palette i.
struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
};

// Optional draw parameters of fn_801F06F0.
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
extern const char lbl_804667D8[]; /* "enemy_gc_sob.bin" */
extern const f32 lbl_8053DA10;    /* 0.0f */
extern f32 lbl_8053DA14;          /* 1.0f, read again in each pass: not const */
extern const f32 lbl_8053DA18;    /* 0.7f */

f64 fn_8006FCD4(f64 x); /* cos */
f64 fn_8007023C(f64 x); /* sin */
void fn_801F06F0(UnkActor_80170008* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);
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

/* sets the 3x3 part to a scale */
static inline void Mtx_setScale(Mtx mtx, f32 x, f32 y, f32 z) {
    mtx[0][0] = x;
    mtx[0][1] = lbl_8053DA10;
    mtx[0][2] = lbl_8053DA10;
    mtx[1][0] = lbl_8053DA10;
    mtx[1][1] = y;
    mtx[1][2] = lbl_8053DA10;
    mtx[2][0] = lbl_8053DA10;
    mtx[2][1] = lbl_8053DA10;
    mtx[2][2] = z;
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
extern "C" void fn_80170008(UnkActor_80170008* self) {
    UnkDrawParams params;
    Mtx mtx;
    f32 x, y, z;

    UnkDrawParams_init(&params);
    Mtx_setTranslation(mtx, lbl_8053DA10, lbl_8053DA10, lbl_8053DA10);
    x = self->mPos.x;
    y = self->mPos.y;
    z = self->mPos.z;
    if (self->unk_0x094 != 5 && ((self->mParams >> 27) == 0 || self->unkVirtual_0x34())) {
        f32 rotationY;
        f32 scale;

        // head
        params.mPaletteMap.mEntries[8] = self->mPalette;
        fn_801F06F0(self, lbl_804667D8, self->mFrame + 0x7F, lbl_8053DA14, lbl_8053DA14, &params, 7);

        // body
        if (self->unk_0x244 == 0) {
            params.unk_0x1D = 1;
        } else {
            params.unk_0x20 = 0;
        }
        params.mPaletteMap.mEntries[6] = 6;
        for (s32 i = 0; i < 10; i++) {
            Mtx_setScale(mtx, lbl_8053DA18, lbl_8053DA18, lbl_8053DA18);
            params.mMtx = &mtx;
            self->mPos.x = self->mBodyPos[i].x;
            self->mPos.y = self->mBodyPos[i].y;
            self->mPos.z = self->mBodyPos[i].z;
            fn_801F06F0(self, lbl_804667D8, 0x83, 1.0f, 1.0f, &params, 7);
        }
        self->mPos.x = x;
        self->mPos.y = y;
        self->mPos.z = z;

        // tail
        if (self->unk_0x244 == 0) {
            params.unk_0x1D = 2;
        } else {
            params.unk_0x20 = 0;
        }
        rotationY = self->mRotationY;
        scale = self->mScale;
        Mtx_setRotationScale(mtx, lbl_8053DA10, rotationY, lbl_8053DA10, scale);
        params.unk_0x30 = 0x11;
        params.mMtx = &mtx;
        if (self->unk_0x094 == 4) {
            params.mPaletteMap.mEntries[6] = self->mPalette;
            params.unk_0x1D = 0;
        }
        self->mPos.x = self->mTailPos.x;
        self->mPos.y = self->mTailPos.y;
        self->mPos.z = self->mTailPos.z;
        fn_801F06F0(self, lbl_804667D8, 0x82, 1.0f, 1.0f, &params, 7);
        self->mPos.x = x;
        self->mPos.y = y;
        self->mPos.z = z;
    }
}
#pragma cplusplus reset
