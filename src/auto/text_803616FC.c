// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

typedef f32 Mtx[3][4];

/* Same actor as in text_80361424.c and text_80361A78.c */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x138 - 0x18];
    /* 0x138 */ void* unk_0x138;
    /* 0x13C */ u8 unk_0x13C[0x2A4 - 0x13C];
    /* 0x2A4 */ s16 unk_0x2A4; // angle around the y axis
} UnkActor;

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
    /* 0x14 */ s32 unk_0x14;
} UnkPaletteMap;

// Optional draw parameters of fn_801F06F0 and fn_801EF830.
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
extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern const char lbl_804742F4[];  /* "enemy_gc_sob.bin" */

void fn_801EF830(s32 layer, Vec3f* pos, UnkDrawParams* params, s32 arg3, const char* sobName, s32 index, s32 arg6);
void fn_801F06F0(UnkActor* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);
void fn_803616FC(UnkActor* self);
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

/* sets the 3x3 part to a rotation around the y axis */
static inline void Mtx_setRotationY(Mtx mtx, u16 angle) {
    f32 sin = lbl_8052EBC0[angle >> 5].sin;
    f32 cos = lbl_8052EBC0[angle >> 5].cos;

    mtx[1][1] = 1.0f;
    mtx[0][2] = sin;
    mtx[0][0] = cos;
    mtx[2][0] = -sin;
    mtx[2][2] = cos;
    mtx[0][1] = mtx[1][0] = mtx[1][2] = mtx[2][1] = 0.0f;
}

static inline void Mtx_clearTranslation(Mtx mtx) {
    mtx[0][3] = 0.0f;
    mtx[1][3] = 0.0f;
    mtx[2][3] = 0.0f;
}

static inline void UnkPaletteMap_init(UnkPaletteMap* self) {
    u8 i;

    self->unk_0x10.value = -1;
    self->unk_0x14 = -1;
    for (i = 0; i < 16; i++) {
        self->mEntries[i] = i;
    }
}

static inline void UnkDrawParams_init(UnkDrawParams* self) {
    UnkPaletteMap_init(&self->mPaletteMap);
    self->mPaletteMap.unk_0x10.value = -1;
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

static inline void UnkPaletteMap_reset(UnkPaletteMap* self) {
    u8 i;

    for (i = 0; i < 16; i++) {
        self->mEntries[i] = i;
    }
}

static inline void UnkDrawParams_reset(UnkDrawParams* self) {
    UnkPaletteMap_reset(&self->mPaletteMap);
    self->mPaletteMap.unk_0x10.value = -1;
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

void fn_803616FC(UnkActor* self) {
    UnkDrawParams params;
    Mtx mtx;
    Vec3f savedPos;

    UnkDrawParams_init(&params);
    params.unk_0x1F = 0;
    Vec3f_copy(&savedPos, &self->mPos);
    fn_801F06F0(self, lbl_804742F4, 0x279, 1.0f, 1.0f, &params, -1);
    params.mPaletteMap.unk_0x10.rgba.a = 200;
    if (self->unk_0x138 == NULL) {
        fn_801EF830(self->mLayer, &self->mPos, &params, 0x407, lbl_804742F4, 0x279, 0);
    }

    UnkDrawParams_reset(&params);
    params.unk_0x1F = 0;
    params.unk_0x1D = 1;
    Mtx_clearTranslation(mtx);
    Mtx_setRotationY(mtx, self->unk_0x2A4);
    params.mMtx = &mtx;
    self->mPos.y += -21.0f;
    fn_801F06F0(self, lbl_804742F4, 0x27A, 1.0f, 1.0f, &params, -1);
    self->mPos.y -= -21.0f;
    params.mPaletteMap.unk_0x10.rgba.a = 200;
    self->mPos.y += -10.5f;
    if (self->unk_0x138 == NULL) {
        fn_801EF830(self->mLayer, &self->mPos, &params, 0x407, lbl_804742F4, 0x27A, 0);
    }
    self->mPos.y -= -10.5f;
    Vec3f_copy(&self->mPos, &savedPos);
}
