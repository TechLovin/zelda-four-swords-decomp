// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0xC];
    /* 0x00C */ Vec3f mPosition;
    /* 0x018 */ u8 unk_0x18[0xD8 - 0x18];
    /* 0x0D8 */ s32 unk_0xD8; /* elapsed frames */
    /* 0x0DC */ s32 unk_0xDC; /* total frames */
    /* 0x0E0 */ u8 unk_0xE0[0xF8 - 0xE0];
    /* 0x0F8 */ s32 unk_0xF8;
    /* 0x0FC */ s32 unk_0xFC;
    /* 0x100 */ u8 unk_0x100[0x188 - 0x100];
    /* 0x188 */ s32 unk_0x188;
    /* 0x18C */ u8 unk_0x18C[0x258 - 0x18C];
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x268 - 0x25C];
    /* 0x268 */ s32 mType;
    /* 0x26C */ u8 unk_0x26C[0x27C - 0x26C];
    /* 0x27C */ f32 unk_0x27C; /* scale */
    /* 0x280 */ u8 unk_0x280[0x290 - 0x280];
    /* 0x290 */ u16 unk_0x290; /* rotation around y */
} UnkActor;

typedef union UnkColor {
    s32 value;
    struct {
        u8 r, g, b, a;
    } c;
} UnkColor;

// Palette remapping: entry i is the palette drawn in place of palette i.
typedef struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ UnkColor unk_0x10;
    /* 0x14 */ UnkColor unk_0x14; /* added colour */
} UnkPaletteMap;

// Optional draw parameters of fn_801F02BC.
typedef struct UnkDrawParams {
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
} UnkDrawParams;

extern const char lbl_80466274[]; /* "enemy_both2_sob.bin" */

extern const f32 lbl_8053D6C0; /* 0.0f */
extern const f32 lbl_8053D6C4; /* 1.0f */
extern const f32 lbl_8053D6E0; /* 6.0f */
extern const f32 lbl_8053D6E4; /* -10430.2f */

f64 fn_8006FCD4(f64 x); /* cos */
f64 fn_8007023C(f64 x); /* sin */
void fn_801618D0(UnkActor* self, const Vec3f* pos, UnkDrawParams* params);
void fn_801F02BC(UnkActor* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6, s32 arg7, s32 arg8);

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
    self->mMtx = NULL;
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

void fn_80162208(UnkActor* self) {
    UnkDrawParams params;
    Mtx mtx;
    f32 rotationY;
    f32 scale;

    UnkDrawParams_init(&params);
    Mtx_setTranslation(mtx, 0.0f, 0.0f, 0.0f);
    if (self->mType == 1) {
        return;
    }
    if (self->mType == 2) {
        params.unk_0x1D = 3;
        params.unk_0x1C = 1;
        fn_801F02BC(self, lbl_80466274, self->unk_0x258 + 0x1B1, lbl_8053D6C4, lbl_8053D6C4, &params, 0, 0, 0);
        return;
    }

    params.unk_0x1C = 1;
    if (self->unk_0x258 >= 3) {
        params.unk_0x1D = 2;
    } else {
        params.unk_0x1D = -1;
    }

    if (self->unk_0x188 == 0 && self->unk_0xD8 > 0) {
        s32 total = self->unk_0xDC;
        s32 frame = self->unk_0xD8;
        s32 start = total - 25;

        if (frame > start || total < 25) {
            s32 flash;

            if (total < 25) {
                flash = frame * 255 / total;
            } else {
                flash = (frame - start) * 255 / 25;
            }
            if (self->unk_0xF8 == 2) {
                flash = flash - lbl_8053D6E0 * self->mPosition.z;
                flash = flash <= 0 ? 0 : flash;
            }
            if (self->unk_0xFC == 5) {
                params.mPaletteMap.unk_0x14.c.r += flash;
                params.mPaletteMap.unk_0x14.c.g += flash >> 1;
            } else {
                params.mPaletteMap.unk_0x14.c.r += flash;
                params.mPaletteMap.unk_0x14.c.g += flash;
                params.mPaletteMap.unk_0x14.c.b += flash;
            }
        }
    }
    if (self->unk_0x188 > 0) {
        params.mPaletteMap.unk_0x14.c.r = 200;
        params.mPaletteMap.unk_0x14.c.g = 65;
    }

    rotationY = self->unk_0x290 / lbl_8053D6E4;
    scale = self->unk_0x27C;
    Mtx_setRotationScale(mtx, lbl_8053D6C0, rotationY, lbl_8053D6C0, scale);
    params.unk_0x2D = 1;
    params.mMtx = &mtx;
    fn_801618D0(self, &self->mPosition, &params);
}
