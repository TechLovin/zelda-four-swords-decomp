// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct GXRenderModeObj {
    /* 0x00 */ s32 viTVmode;
    /* 0x04 */ u16 fbWidth;
    /* 0x06 */ u16 efbHeight;
} GXRenderModeObj;

typedef struct JUTVideo {
    /* 0x00 */ void* vtable;
    /* 0x04 */ GXRenderModeObj* mRenderObj;
} JUTVideo;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef f32 Mtx[3][4];
typedef f32 Mtx44[4][4];

typedef struct UnkScissor_8030C5F0 {
    /* 0x0 */ u32 left;
    /* 0x4 */ u32 top;
    /* 0x8 */ u32 right;
    /* 0xC */ u32 bottom;
} UnkScissor_8030C5F0;

/* same view as in text_8030C4A0.c */
typedef struct UnkView_8030C5F0 {
    /* 0x000 */ u8 unk_0x000[0x74];
    /* 0x074 */ Mtx mViewMtx;
    /* 0x0A4 */ Mtx44 mProjMtx;
    /* 0x0E4 */ u8 unk_0x0E4[0x144 - 0xE4];
    /* 0x144 */ UnkScissor_8030C5F0 unk_0x144;
} UnkView_8030C5F0;

extern JUTVideo* lbl_8053A980; /* JUTVideo::sManager */

void fn_80046E84(const Mtx m, const Vec3f* src, Vec3f* dst); /* PSMTXMultVec */

static inline int getFbWidth(JUTVideo* video) {
    return video->mRenderObj->fbWidth;
}

static inline int getEfbHeight(JUTVideo* video) {
    return video->mRenderObj->efbHeight;
}

extern const f32 lbl_805416C8; /* 0.0f */
extern const f32 lbl_805416D8; /* 1.0f */
extern const f32 lbl_805416E8; /* 0.5f */
void fn_8030C5F0(UnkView_8030C5F0* self, const Vec3f* pos, u8 useScissor, u8 normalized, Vec3f* out) {
    Vec3f viewPos;
    f32 x;
    f32 y;
    f32 vz;
    f32 vy;
    f32 vx;

    fn_80046E84(self->mViewMtx, pos, &viewPos);
    vx = viewPos.x;
    vy = viewPos.y;
    vz = viewPos.z;
    y = vx * self->mProjMtx[1][0] + vy * self->mProjMtx[1][1] + vz * self->mProjMtx[1][2] +
        lbl_805416D8 * self->mProjMtx[1][3];
    x = vx * self->mProjMtx[0][0] + vy * self->mProjMtx[0][1] + vz * self->mProjMtx[0][2] +
        lbl_805416D8 * self->mProjMtx[0][3];

    if (normalized) {
        out->x = lbl_805416E8 * (lbl_805416D8 + x);
        out->y = lbl_805416E8 * (lbl_805416D8 - y);
    } else if (useScissor) {
        UnkScissor_8030C5F0* scissor = &self->unk_0x144;

        out->x = scissor->left + lbl_805416E8 * (lbl_805416D8 + x) * (scissor->right - scissor->left);
        out->y = scissor->top + lbl_805416E8 * (lbl_805416D8 - y) * (scissor->bottom - scissor->top);
    } else {
        out->x = lbl_805416E8 * (lbl_805416D8 + x) * getFbWidth(lbl_8053A980);
        out->y = lbl_805416E8 * (lbl_805416D8 - y) * getEfbHeight(lbl_8053A980);
    }
    out->z = lbl_805416C8;
}
