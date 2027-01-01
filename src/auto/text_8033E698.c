// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on
#pragma cplusplus on

typedef f32 Mtx[3][4];

struct UnkActor_8033E698 {
    /* 0x000 */ u8 unk_0x000[0x240];
    /* 0x240 */ f32 mScale; // 0 to 1, turns while it grows
    /* 0x244 */ s32 mKind;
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
extern const char lbl_80471E98[]; /* "enemy_gc_sob.bin" */
extern const f32 lbl_80542210;    /* 0.0f */
extern const f32 lbl_80542214;    /* 2.0f */
extern const f32 lbl_80542218;    /* 3.14f */
extern const f32 lbl_8054221C;    /* 1.0f */
extern const f32 lbl_80542220;    /* 1.4f */

void fn_80046898(Mtx mtx); /* PSMTXIdentity */
f64 fn_8006FCD4(f64 x);    /* cos */
f64 fn_8007023C(f64 x);    /* sin */
void fn_801F06F0(UnkActor_8033E698* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);
void fn_8033E698(UnkActor_8033E698* self);
}

static inline f32 cosf(f32 x) {
    return (f32)fn_8006FCD4(x);
}

static inline f32 sinf(f32 x) {
    return (f32)fn_8007023C(x);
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

static inline void UnkDrawParams_setPalette(UnkDrawParams* self, u8 type, s8 palette) {
    self->unk_0x1C = type;
    self->unk_0x1D = palette;
}

void fn_8033E698(UnkActor_8033E698* self) {
    if (self->mScale <= lbl_80542210) {
        return;
    }

    UnkDrawParams params;
    Mtx mtx;

    UnkDrawParams_init(&params);
    fn_80046898(mtx);

    if (self->mKind == 0) {
        f32 rotationY = lbl_80542214 * (lbl_80542218 * (lbl_8054221C - self->mScale));
        f32 scale = lbl_80542220 * self->mScale;
        Mtx_setRotationScale(mtx, lbl_80542210, rotationY, lbl_80542210, scale);
    } else {
        f32 rotationY = lbl_80542214 * (lbl_80542218 * (lbl_8054221C - self->mScale));
        f32 scale = self->mScale;
        Mtx_setRotationScale(mtx, lbl_80542210, rotationY, lbl_80542210, scale);
    }

    params.unk_0x20 = 0;
    params.mMtx = &mtx;
    params.unk_0x21 = 1;
    params.unk_0x1D = -3;
    params.unk_0x1C = 0;
    fn_801F06F0(self, lbl_80471E98, self->mKind + 0x172, lbl_8054221C, lbl_8054221C, &params, -1);
}
