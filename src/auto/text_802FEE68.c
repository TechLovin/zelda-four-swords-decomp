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

typedef struct UnkColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} UnkColor; // size 0x4

// Optional parameters of the sprite draw functions.
typedef struct UnkDrawParams {
    /* 0x00 */ u8 mPalettes[16];
    /* 0x10 */ UnkColor unk_0x10;
    /* 0x14 */ UnkColor unk_0x14;
    /* 0x18 */ Mtx* mMtx;
    /* 0x1C */ u8 unk_0x1C[0x3C - 0x1C];
} UnkDrawParams; // size 0x3C

// A sprite that fades out and changes its scale while its timer runs
typedef struct UnkTimedSprite {
    /* 0x00 */ s32 mTimer; // 0 if the entry is free
    /* 0x04 */ s32 mDuration;
    /* 0x08 */ f32 mScale; // at the end
    /* 0x0C */ Vec3f mPos;
    /* 0x18 */ void* mSob;
    /* 0x1C */ s32 mIndex;
    /* 0x20 */ void* mTexture;
    /* 0x24 */ void* unk_0x24;
    /* 0x28 */ UnkDrawParams mParams;
    /* 0x64 */ Mtx mMtx;
    /* 0x94 */ UnkColor unk_0x94; // mParams.unk_0x10 at the start
    /* 0x98 */ UnkColor unk_0x98; // mParams.unk_0x14 at the start
} UnkTimedSprite; // size 0x9C

typedef struct UnkDrawList {
    /* 0x0000 */ u8 unk_0x0[0x2398];
    /* 0x2398 */ UnkTimedSprite mTimedSprites[256];
} UnkDrawList;

extern const f32 lbl_80541518; // 1.0f

void fn_802F6CF4(void* arg0, Vec3f* pos, void* arg2, UnkDrawParams* params);
void fn_802F745C(void* arg0, Vec3f* pos, void* texture, UnkDrawParams* params); // draws a texture at pos
void fn_802F86CC(void* arg0, Vec3f* pos, void* sob, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params);

static inline void Mtx_copy(const Mtx src, Mtx dst) {
    __vec2x32float__ row0xy = *(const __vec2x32float__*)&src[0][0];
    __vec2x32float__ row0zw = *(const __vec2x32float__*)&src[0][2];
    __vec2x32float__ row1xy = *(const __vec2x32float__*)&src[1][0];
    __vec2x32float__ row1zw = *(const __vec2x32float__*)&src[1][2];
    __vec2x32float__ row2xy = *(const __vec2x32float__*)&src[2][0];
    __vec2x32float__ row2zw = *(const __vec2x32float__*)&src[2][2];

    *(__vec2x32float__*)&dst[0][0] = row0xy;
    *(__vec2x32float__*)&dst[0][2] = row0zw;
    *(__vec2x32float__*)&dst[1][0] = row1xy;
    *(__vec2x32float__*)&dst[1][2] = row1zw;
    *(__vec2x32float__*)&dst[2][0] = row2xy;
    *(__vec2x32float__*)&dst[2][2] = row2zw;
}

static inline void Mtx_scale(Mtx m, f32 scale) {
    m[0][0] *= scale;
    m[1][0] *= scale;
    m[2][0] *= scale;
    m[0][1] *= scale;
    m[1][1] *= scale;
    m[2][1] *= scale;
    m[0][2] *= scale;
    m[1][2] *= scale;
    m[2][2] *= scale;
    m[0][3] *= scale;
    m[1][3] *= scale;
    m[2][3] *= scale;
}

// Copies a colour with its alpha scaled
static inline void UnkColor_setFaded(UnkColor* self, const UnkColor* color, f32 alpha) {
    self->r = color->r;
    self->g = color->g;
    self->b = color->b;
    self->a = color->a * alpha;
}
