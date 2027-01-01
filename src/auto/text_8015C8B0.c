// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

typedef f32 Mtx[3][4];

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

class UnkActor_8015C8B0 {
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
    /* 0x34 */ virtual bool unkVirtual_0x34();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x150 - 0x94];
    /* 0x150 */ s32 unk_0x150;
    /* 0x154 */ u8 unk_0x154[0x198 - 0x154];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x258 - 0x19C];
    /* 0x258 */ s32 unk_0x258; /* animation frame */
    /* 0x25C */ u16 mRotationY;
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ s32 unk_0x264;
};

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
} UnkDrawParams;

extern "C" {
extern const char lbl_804660F8[]; /* "enemy_both2_sob.bin" */

extern const f32 lbl_8053D520; /* 0.0f */
extern const f32 lbl_8053D524; /* angle units per radian */
extern const f32 lbl_8053D528; /* 1.0f */
extern const f32 lbl_8053D52C; /* 2.0f */

f64 fn_8006FCD4(f64 x); /* cos */
f64 fn_8007023C(f64 x); /* sin */
void fn_801F02BC(UnkActor_8015C8B0* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6,
                 s32 arg7, s32 arg8);
void fn_801F06F0(UnkActor_8015C8B0* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);
s32 fn_803075AC(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, u8 arg4, s32 arg5, s32 arg6, u8 arg7, u8 arg8, u8 arg9);

void fn_8015C8B0(UnkActor_8015C8B0* self);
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

void fn_8015C8B0(UnkActor_8015C8B0* self) {
    UnkDrawParams params;
    Mtx mtx;
    s32 arg7;

    if ((self->mParams >> 27) != 0 && !self->unkVirtual_0x34()) {
        return;
    }

    UnkDrawParams_init(&params);
    Mtx_setTranslation(mtx, lbl_8053D520, lbl_8053D520, lbl_8053D520);
    if (self->unk_0x264 == 1) {
        return;
    }

    params.unk_0x30 = self->unk_0x150;
    Mtx_setRotationScale(mtx, lbl_8053D520, self->mRotationY / lbl_8053D524, lbl_8053D520, 1.0f);
    params.mMtx = &mtx;
    arg7 = 0;
    if (self->unk_0x260 != 0) {
        arg7 = 1;
    }
    if (self->mLayer == 8 && self->unk_0x260 != 0) {
        f32 rotationY = self->mRotationY / lbl_8053D524;
        f32 scale = 2.0f;

        Mtx_setRotationScale(mtx, lbl_8053D520, rotationY, lbl_8053D520, scale);
        params.mMtx = &mtx;
        fn_801F06F0(self, lbl_804660F8, self->unk_0x258 + 0x155, 1.0f, 1.0f, &params, -1);
        fn_803075AC(self->unk_0x198, self->mLayer, &self->mPos, 0x176, 0, 2, -1, 0, 0, 0);
    } else {
        fn_801F02BC(self, lbl_804660F8, self->unk_0x258 + 0x155, 1.0f, 1.0f, &params, -1, arg7, 0);
    }
}
