// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];
typedef f32 Mtx44[4][4];

typedef struct UnkScissor_8030DFE8 {
    /* 0x0 */ u32 left;
    /* 0x4 */ u32 top;
    /* 0x8 */ u32 right;
    /* 0xC */ u32 bottom;
} UnkScissor_8030DFE8;

/* same view as in text_8030C4A0.c */
typedef struct UnkCamera {
    /* 0x000 */ s32 unk_0x000;
    /* 0x004 */ Mtx mViewMtx;
    /* 0x034 */ Mtx44 mProjMtx;
    /* 0x074 */ Mtx mCurrentViewMtx;
    /* 0x0A4 */ Mtx44 mCurrentProjMtx;
    /* 0x0E4 */ u8 unk_0x0E4[0x144 - 0xE4];
    /* 0x144 */ UnkScissor_8030DFE8 mScissor;
} UnkCamera;

void fn_8005FCC4(const Mtx44 mtx, s32 type);                                /* GXSetProjection */
void fn_8005FDF4(const Mtx mtx, u32 id);                                    /* GXLoadPosMtxImm */
void fn_8005FE44(const Mtx mtx, u32 id);                                    /* GXLoadNrmMtxImm */
void fn_8005FE94(u32 id);                                                   /* GXSetCurrentMtx */
void fn_8006000C(f32 x, f32 y, f32 width, f32 height, f32 nearZ, f32 farZ); /* GXSetViewport */
void fn_80060054(f32 scale, f32 offset);                                    /* GXSetZScaleOffset */
void fn_800600C0(u32 left, u32 top, u32 width, u32 height);                 /* GXSetScissor */

static inline void UnkCamera_setViewport(UnkCamera* self) {
    u32 height = self->mScissor.bottom - self->mScissor.top;
    u32 width = self->mScissor.right - self->mScissor.left;

    fn_8006000C(self->mScissor.left, self->mScissor.top, width, height, 0.0f, 1.0f);
    fn_800600C0(self->mScissor.left, self->mScissor.top, width, height);
    fn_80060054(1.0f, 0.0f);
}

/* PSMTXCopy */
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

/* PSMTX44Copy */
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

void fn_8030DFE8(UnkCamera* self, u8 arg1) {
    u32 height;
    u32 width;

    if (arg1) {
        Mtx_copy(self->mViewMtx, self->mCurrentViewMtx);
        Mtx44_copy(self->mProjMtx, self->mCurrentProjMtx);
    }

    fn_8005FCC4(self->mCurrentProjMtx, 1); /* GX_ORTHOGRAPHIC */
    fn_8005FDF4(self->mCurrentViewMtx, 0x18); /* GX_PNMTX8 */
    fn_8005FE44(self->mCurrentViewMtx, 0x18);
    fn_8005FE94(0x18);

    width = self->mScissor.right - self->mScissor.left;
    height = self->mScissor.bottom - self->mScissor.top;
    fn_8006000C(self->mScissor.left, self->mScissor.top, width, height, 0.0f, 1.0f);
    fn_800600C0(self->mScissor.left, self->mScissor.top, width, height);
    fn_80060054(1.0f, 0.0f);
}
