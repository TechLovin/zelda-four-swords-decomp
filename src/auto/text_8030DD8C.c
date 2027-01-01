// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef f32 Mtx[3][4];
typedef f32 Mtx44[4][4];

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct Rect {
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
} Rect;

typedef struct Scissor {
    u32 left;
    u32 top;
    u32 right;
    u32 bottom;
} Scissor;

typedef struct UnkCamera_8030DD8C {
    /* 0x000 */ u32 unk_0x0;
    /* 0x004 */ Mtx mViewMtx;
    /* 0x034 */ Mtx44 mProjMtx;
    /* 0x074 */ Mtx mSavedViewMtx;
    /* 0x0A4 */ Mtx44 mSavedProjMtx;
    /* 0x0E4 */ Mtx mTexViewMtx;
    /* 0x114 */ Mtx mTexProjMtx;
    /* 0x144 */ Scissor mScissor;
    /* 0x154 */ Rect unk_0x154;
    /* 0x164 */ Rect mRect;
} UnkCamera_8030DD8C;

extern const f32 lbl_805416C8; /* 0.0f */
extern const f32 lbl_805416D8; /* 1.0f */
extern const f32 lbl_805416E8; /* 0.5f */
extern const f32 lbl_805416EC; /* -1.0f */
extern const f32 lbl_80541718; /* 2048.0f */
extern const f32 lbl_8054171C; /* 4096.0f */

void fn_800468C4(const Mtx src, Mtx dst); /* PSMTXCopy */
void fn_80046DFC(Mtx m, f32 t, f32 b, f32 l, f32 r, f32 scaleS, f32 scaleT, f32 transS, f32 transT); /* C_MTXLightOrtho */
void fn_80046FB4(Mtx44 m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f); /* C_MTXOrtho */
void fn_8005FCC4(const Mtx44 mtx, s32 type); /* GXSetProjection */
void fn_8005FDF4(const Mtx mtx, u32 id); /* GXLoadPosMtxImm */
void fn_8005FE44(const Mtx mtx, u32 id); /* GXLoadNrmMtxImm */
void fn_8005FE94(u32 id); /* GXSetCurrentMtx */
void fn_8006000C(f32 left, f32 top, f32 width, f32 height, f32 nearZ, f32 farZ); /* GXSetViewport */
void fn_80060054(f32 scale, f32 offset); /* GXSetZScaleOffset */
void fn_800600C0(u32 left, u32 top, u32 width, u32 height); /* GXSetScissor */

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_negate(Vec3f* self) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x * -1.0f;
    self->z = -self->z;
}

static inline void Mtx_set(Mtx m, f32 m00, f32 m01, f32 m02, f32 m03, f32 m10, f32 m11, f32 m12, f32 m13, f32 m20,
                           f32 m21, f32 m22, f32 m23) {
    m[0][0] = m00;
    m[0][1] = m01;
    m[0][2] = m02;
    m[0][3] = m03;
    m[1][0] = m10;
    m[1][1] = m11;
    m[1][2] = m12;
    m[1][3] = m13;
    m[2][0] = m20;
    m[2][1] = m21;
    m[2][2] = m22;
    m[2][3] = m23;
}

static inline void Mtx_setTranslation(Mtx m, const Vec3f* pos) {
    m[0][3] = pos->x;
    m[1][3] = pos->y;
    m[2][3] = pos->z;
}
