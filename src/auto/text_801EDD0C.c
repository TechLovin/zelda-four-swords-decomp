// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

/* same actor as in text_801EDC0C.c */
typedef struct UnkObject_801EDC0C {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x138 - 0x18];
    /* 0x138 */ u32 unk_0x138;
    /* 0x13C */ u8 unk_0x13C[0x248 - 0x13C];
    /* 0x248 */ s32 mState;
    /* 0x24C */ u8 unk_0x24C[0x280 - 0x24C];
    /* 0x280 */ s32 mTextureIndex;
    /* 0x284 */ u8 unk_0x284[0x554 - 0x284];
    /* 0x554 */ f32 unk_0x554;
    /* 0x558 */ u8 unk_0x558[0x5D1 - 0x558];
    /* 0x5D1 */ u8 unk_0x5D1;
} UnkObject_801EDC0C;

typedef union UnkColor {
    s32 value;
    struct {
        u8 r;
        u8 g;
        u8 b;
        u8 a;
    } rgba;
} UnkColor;

// Palette remapping: entry i is the palette drawn in place of palette i.
typedef struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ UnkColor unk_0x10;
    /* 0x14 */ UnkColor unk_0x14;
} UnkPaletteMap;

// Optional draw parameters of fn_801EFD34 and fn_801EF830.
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

extern const char* lbl_804A5760[4]; /* "e_gufu_1.bti", ... */
extern const f32 lbl_8053F0B8; /* 90.0f */
extern const f32 lbl_8053F0BC; /* 1.7f */

#pragma cplusplus on

extern "C" {
void fn_801EDD0C(UnkObject_801EDC0C* self);
void fn_801EF830(s32 layer, Vec3f* pos, UnkDrawParams* params, s32 arg3, const char* sobName, s32 index, void* texture);
void fn_801EFD34(UnkObject_801EDC0C* self, void* texture, UnkDrawParams* params, s32 arg3, f32 offsetX, f32 offsetY, f32 offsetZ);
f32 fn_802F5FF4(f32 x);
void* fn_804032E8(u32 type, const char* name); /* gets a resource from the archive at lbl_80529DEC + 0x10 */
}

#pragma gen_fsel on

static inline f32 maxf(f32 value, f32 limit) {
    return limit >= value ? limit : value;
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

static inline void Mtx_scaleAll(Mtx mtx, f32 scale) {
    mtx[0][0] *= scale;
    mtx[1][0] *= scale;
    mtx[2][0] *= scale;
    mtx[0][1] *= scale;
    mtx[1][1] *= scale;
    mtx[2][1] *= scale;
    mtx[0][2] *= scale;
    mtx[1][2] *= scale;
    mtx[2][2] *= scale;
    mtx[0][3] *= scale;
    mtx[1][3] *= scale;
    mtx[2][3] *= scale;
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

/* fn_802F5FF4 of the height, relative to its value at 90 */
static inline f32 getHeightScale(const Vec3f* pos) {
    f32 ratio = 1.0f / fn_802F5FF4(lbl_8053F0B8);
    f32 scale = fn_802F5FF4(pos->z);

    return scale * ratio;
}

static inline void Mtx_initScale(Mtx mtx, f32 x, f32 y, f32 z) {
    Mtx_clearTranslation(mtx);
    Mtx_setScale(mtx, x, y, z);
}

extern const f32 lbl_8053F720; /* 0.001f */
void fn_801EDD0C(UnkObject_801EDC0C* __restrict self) {
    UnkDrawParams params;
    Mtx mtx;
    void* texture = fn_804032E8('TIMG', lbl_804A5760[self->mTextureIndex]);

    UnkDrawParams_init(&params);
    params.unk_0x1F = 0;
    params.unk_0x1C = 1;
    params.unk_0x1D = 1;
    s32 priority = 7;
    if (self->unk_0x5D1) {
        priority = 0x407;
        params.mPaletteMap.unk_0x10.rgba.a = 0;
    }
    f32 scaleZ = 1.0f + self->unk_0x554;
    scaleZ = maxf(scaleZ, 0.001f);
    Mtx_clearTranslation(mtx);
    Mtx_setScale(mtx, 1.0f, 1.0f, scaleZ);
    params.mMtx = &mtx;
    if (self->mState == 5) {
        if (self->unk_0x138 == 0) {
            fn_801EF830(self->mLayer, &self->mPos, &params, priority, 0, 0, texture);
        }
        Mtx_scaleAll(mtx, getHeightScale(&self->mPos));
        params.mMtx = &mtx;
        fn_801EFD34(self, texture, &params, -1, 0.0f, -12.0f * lbl_8053F0BC, 0.0f);
    } else {
        fn_801EFD34(self, texture, &params, priority, 0.0f, -12.0f * lbl_8053F0BC, 0.0f);
    }
}
