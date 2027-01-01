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

typedef struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} GXColor; // size 0x4

// Optional parameters of the sprite draw functions.
typedef struct UnkDrawParams {
    /* 0x00 */ u8 mPalettes[16];
    /* 0x10 */ GXColor unk_0x10;
    /* 0x14 */ GXColor unk_0x14;
    /* 0x18 */ Mtx* mMtx;
    /* 0x1C */ s8 mLayer;
    /* 0x1D */ s8 mPriority;
    /* 0x1E */ u8 unk_0x1E;
    /* 0x1F */ u8 unk_0x1F; // scale by the distance to the camera
    /* 0x20 */ u8 unk_0x20;
    /* 0x21 */ u8 unk_0x21;
    /* 0x22 */ u8 unk_0x22;
    /* 0x23 */ u8 unk_0x23;
    /* 0x24 */ u8 unk_0x24;
    /* 0x25 */ u8 unk_0x25;
    /* 0x26 */ u8 unk_0x26; // z compare
    /* 0x28 */ s32 unk_0x28;
    /* 0x2C */ u8 unk_0x2C; // z update
    /* 0x2D */ u8 unk_0x2D; // alpha update
    /* 0x2E */ u8 unk_0x2E;
    /* 0x30 */ s32 unk_0x30;
    /* 0x34 */ s32 unk_0x34; // blend mode
    /* 0x38 */ s32 unk_0x38;
} UnkDrawParams; // size 0x3C

typedef struct UnkDrawList {
    /* 0x0000 */ u8 unk_0x0000[0xE461];
    /* 0xE461 */ u8 unk_0xE461;
} UnkDrawList;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ UnkDrawList* unk_0x20;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_805414F8; /* 0.0f */
extern const f32 lbl_805414FC;
extern const f32 lbl_80541500;

void fn_80046898(Mtx mtx);                                        /* PSMTXIdentity */
void fn_8005EBC4(s32 reg, GXColor color);                         /* GXSetTevColor */
void fn_8005F48C(s32 type, s32 srcFactor, s32 dstFactor, s32 op); /* GXSetBlendMode */
void fn_8005F50C(u8 updateEnable);                                /* GXSetAlphaUpdate */
void fn_8005F538(u8 compareEnable, s32 func, u8 updateEnable);    /* GXSetZMode */
void fn_8013B1E8(UnkStruct_8053AB10* self);
void fn_8013B3CC(UnkStruct_8053AB10* self, Mtx mtx);
void fn_8013B3F0(UnkStruct_8053AB10* self);

static inline void Mtx_copy(const Mtx src, Mtx dst) {
    __vec2x32float__ a = *(const __vec2x32float__*)&src[0][0];
    __vec2x32float__ b = *(const __vec2x32float__*)&src[0][2];
    __vec2x32float__ c = *(const __vec2x32float__*)&src[1][0];
    __vec2x32float__ d = *(const __vec2x32float__*)&src[1][2];
    __vec2x32float__ e = *(const __vec2x32float__*)&src[2][0];
    __vec2x32float__ f = *(const __vec2x32float__*)&src[2][2];

    *(__vec2x32float__*)&dst[0][0] = a;
    *(__vec2x32float__*)&dst[0][2] = b;
    *(__vec2x32float__*)&dst[1][0] = c;
    *(__vec2x32float__*)&dst[1][2] = d;
    *(__vec2x32float__*)&dst[2][0] = e;
    *(__vec2x32float__*)&dst[2][2] = f;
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

static inline f32 getDepthScale(f32 z) {
    f32 maxZ = lbl_80541500;
    f32 distance = lbl_805414FC;

    return distance / (distance - (z >= maxZ ? maxZ : z));
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}
