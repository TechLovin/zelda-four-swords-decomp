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

typedef struct UnkCamera_8030CB10 {
    /* 0x000 */ u32 unk_0x0;
    /* 0x004 */ Mtx mViewMtx;
    /* 0x034 */ Mtx44 mProjMtx;
    /* 0x074 */ Mtx mSavedViewMtx;
    /* 0x0A4 */ Mtx44 mSavedProjMtx;
    /* 0x0E4 */ Mtx mTexViewMtx;
    /* 0x114 */ Mtx mTexProjMtx;
    /* 0x144 */ u8 unk_0x144[0x20];
    /* 0x164 */ Rect mRect;
} UnkCamera_8030CB10;

extern const f32 lbl_805416C8; /* 0.0f */
extern const f32 lbl_805416D8; /* 1.0f */
extern const f32 lbl_805416E8; /* 0.5f */
extern const f32 lbl_805416EC; /* -1.0f */
extern const f32 lbl_805416F0; /* 5120.0f */

void fn_800468C4(const Mtx src, Mtx dst); /* PSMTXCopy */
void fn_80046DFC(Mtx m, f32 t, f32 b, f32 l, f32 r, f32 scaleS, f32 scaleT, f32 transS, f32 transT); /* C_MTXLightOrtho */
void fn_80046FB4(Mtx44 m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f); /* C_MTXOrtho */

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Rect_set(Rect* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

static inline void Vec3f_negate(Vec3f* self) {
    self->x = -self->x;
    self->y = -self->y;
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

static inline void Mtx_copy(const Mtx src, Mtx dst) {
    const __vec2x32float__* from = (const __vec2x32float__*)src;
    __vec2x32float__* to = (__vec2x32float__*)dst;
    __vec2x32float__ a = from[0];
    __vec2x32float__ b = from[1];
    __vec2x32float__ c = from[2];
    __vec2x32float__ d = from[3];
    __vec2x32float__ e = from[4];
    __vec2x32float__ f = from[5];

    to[0] = a;
    to[1] = b;
    to[2] = c;
    to[3] = d;
    to[4] = e;
    to[5] = f;
}

static inline void Mtx44_copy(const Mtx44 src, Mtx44 dst) {
    const __vec2x32float__* from = (const __vec2x32float__*)src;
    __vec2x32float__* to = (__vec2x32float__*)dst;
    __vec2x32float__ a = from[0];
    __vec2x32float__ b = from[1];
    __vec2x32float__ c = from[2];
    __vec2x32float__ d = from[3];
    __vec2x32float__ e = from[4];
    __vec2x32float__ f = from[5];
    __vec2x32float__ g = from[6];
    __vec2x32float__ h = from[7];

    to[0] = a;
    to[1] = b;
    to[2] = c;
    to[3] = d;
    to[4] = e;
    to[5] = f;
    to[6] = g;
    to[7] = h;
}

void fn_8030CB10(UnkCamera_8030CB10* self, const Rect* rect, f32 z) {
    Vec3f center;
    f32 halfWidth;
    f32 halfHeight;

    Mtx_set(self->mViewMtx, lbl_805416D8, lbl_805416C8, lbl_805416C8, lbl_805416C8, lbl_805416C8, lbl_805416D8,
            lbl_805416EC, lbl_805416C8, lbl_805416C8, lbl_805416D8, lbl_805416C8, lbl_805416C8);

    Vec3f_set(&center, lbl_805416E8 * (rect->left + rect->right), lbl_805416E8 * (rect->top + rect->bottom), z);
    halfWidth = lbl_805416E8 * (rect->right - rect->left);
    halfHeight = lbl_805416E8 * (rect->bottom - rect->top);
    Vec3f_negate(&center);
    Mtx_setTranslation(self->mViewMtx, &center);

    fn_80046FB4(self->mProjMtx, -halfHeight, halfHeight, -halfWidth, halfWidth, lbl_805416C8, lbl_805416F0);
    fn_800468C4(self->mViewMtx, self->mTexViewMtx);
    fn_80046DFC(self->mTexProjMtx, halfHeight, -halfHeight, -halfWidth, halfWidth, lbl_805416E8, lbl_805416E8,
                lbl_805416E8, lbl_805416E8);

    Mtx_copy(self->mViewMtx, self->mSavedViewMtx);
    Mtx44_copy(self->mProjMtx, self->mSavedProjMtx);
    self->mRect = *rect;
}
