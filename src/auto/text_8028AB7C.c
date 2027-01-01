// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];

typedef struct UnkActor_8028AB7C {
    /* 0x000 */ u8 unk_0x000[0x240];
    /* 0x240 */ f32 mScale;
    /* 0x244 */ u8 unk_0x244[0x25C - 0x244];
    /* 0x25C */ s32 unk_0x25C; /* animation frame */
} UnkActor_8028AB7C;

// Palette remapping: entry i is the palette drawn in place of palette i.
typedef struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
} UnkPaletteMap;

// Optional draw parameters of fn_801F06F0.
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

#pragma cplusplus on

extern "C" {
extern const char lbl_8046C10C[]; /* "enemy_gc_sob.bin" */
extern const f32 lbl_805404C0; /* 0.0f */
extern const f32 lbl_805404C4; /* 2.0f */
extern const f32 lbl_805404C8; /* 3.14f */
extern const f32 lbl_805404CC; /* 1.0f */

f64 fn_8006FCD4(f64 x); /* cos */
f64 fn_8007023C(f64 x); /* sin */
void fn_801F06F0(UnkActor_8028AB7C* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);
void fn_8028AB7C(UnkActor_8028AB7C* self);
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
static inline void Mtx_setScaleRotation(Mtx mtx, f32 scale, f32 x, f32 y, f32 z) {
    f32 cosXcosZ, cosXsinZ, sinXsinY;
    f32 sinX, sinY, sinZ;
    f32 cosX, cosY, cosZ;

    sinX = sinf(x);
    sinY = sinf(y);
    sinZ = sinf(z);
    cosX = cosf(x);
    cosY = cosf(y);
    cosZ = cosf(z);
    sinXsinY = sinX * sinY;
    cosXsinZ = cosX * sinZ;
    cosXcosZ = cosX * cosZ;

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

static inline void Mtx_setRotationScale(Mtx mtx, f32 x, f32 y, f32 z, f32 scale) {
    f32 xx, xy, xz;
    f32 yx, yy, yz;
    f32 zx, zy, zz;
    f32 cosXcosZ, cosXsinZ, sinXsinY;
    f32 sinX, sinY, sinZ;
    f32 cosX, cosY, cosZ;

    sinX = sinf(x);
    sinY = sinf(y);
    sinZ = sinf(z);
    cosX = cosf(x);
    cosY = cosf(y);
    cosZ = cosf(z);
    sinXsinY = sinX * sinY;
    cosXsinZ = cosX * sinZ;
    cosXcosZ = cosX * cosZ;

    xx = scale * (cosY * cosZ);
    xy = scale * (cosY * sinZ);
    xz = scale * -sinY;
    yx = scale * (sinXsinY * cosZ - cosXsinZ);
    yy = scale * (sinXsinY * sinZ + cosXcosZ);
    yz = scale * (sinX * cosY);
    zx = scale * (cosXcosZ * sinY + sinX * sinZ);
    zy = scale * (cosXsinZ * sinY - sinX * cosZ);
    zz = scale * (cosX * cosY);

    mtx[0][0] = xx;
    mtx[1][0] = xy;
    mtx[2][0] = xz;
    mtx[0][1] = yx;
    mtx[1][1] = yy;
    mtx[2][1] = yz;
    mtx[0][2] = zx;
    mtx[1][2] = zy;
    mtx[2][2] = zz;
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

void fn_8028AB7C(UnkActor_8028AB7C* self) {
    UnkDrawParams params;
    Mtx mtx;

    if (self->mScale <= 0.0f) {
        return;
    }

    UnkDrawParams_init(&params);
    params.unk_0x1D = -1;
    Mtx_setRotationScale(mtx, lbl_805404C0, lbl_805404C4 * (lbl_805404C8 * (lbl_805404CC - self->mScale)), lbl_805404C0, self->mScale);
    Mtx_setTranslation(mtx, 0.0f, 0.0f, 0.0f);
    params.mMtx = &mtx;
    fn_801F06F0(self, lbl_8046C10C, self->unk_0x25C + 0x129, lbl_805404CC, lbl_805404CC, &params, -1);
}
