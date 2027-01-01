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

typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
    f32 f32;
} PPCWGPipe;

#define GXWGFifo (*(volatile PPCWGPipe*)0xCC008000)

typedef struct GXRenderModeObj {
    /* 0x00 */ s32 viTVmode;
    /* 0x04 */ u16 fbWidth;
    /* 0x06 */ u16 efbHeight;
} GXRenderModeObj;

typedef struct JUTVideo {
    /* 0x00 */ void* vtable;
    /* 0x04 */ GXRenderModeObj* mRenderObj;
} JUTVideo;

typedef struct JUTTexture JUTTexture;

typedef struct UnkStruct_8053AB10_20 {
    /* 0x0000 */ u8 unk_0x0000[0x2380];
    /* 0x2380 */ s32 unk_0x2380; /* cells in x */
    /* 0x2384 */ s32 unk_0x2384; /* cells in y */
} UnkStruct_8053AB10_20;

typedef struct UnkCamera {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ Mtx mViewMtx;
    /* 0x034 */ u8 unk_0x034[0x858 - 0x34];
    /* 0x858 */ f32 unk_0x858;
} UnkCamera;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ UnkStruct_8053AB10_20* unk_0x20;
    /* 0x24 */ UnkCamera* unk_0x24;
} UnkStruct_8053AB10;

typedef struct UnkStruct_8016B4D4 {
    /* 0x000 */ u8 unk_0x000[0x110];
    /* 0x110 */ JUTTexture* unk_0x110;
    /* 0x114 */ JUTTexture* unk_0x114;
    /* 0x118 */ JUTTexture* unk_0x118;
    /* 0x11C */ JUTTexture* unk_0x11C;
    /* 0x120 */ u8 unk_0x120[0x1C0 - 0x120];
    /* 0x1C0 */ s32 unk_0x1C0;
    /* 0x1C4 */ u8 unk_0x1C4[0x1CC - 0x1C4];
    /* 0x1CC */ u8 unk_0x1CC; /* draw textures 0x114 and 0x110 */
    /* 0x1CD */ u8 unk_0x1CD; /* draw textures 0x11C and 0x118 */
} UnkStruct_8016B4D4;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern JUTVideo* lbl_8053A980; /* JUTVideo::sManager */
extern const f32 lbl_8053D93C; /* 1.0f */
extern const f32 lbl_8053D944; /* 0.0f */
extern const f32 lbl_8053D950; /* 1.5f */
extern const f32 lbl_8053D97C; /* 0.75f */
extern const f32 lbl_8053D980; /* 1.0f / 4096.0f */
extern const f32 lbl_8053D984; /* 3.0f */

void fn_8013B460(UnkStruct_8053AB10* self);
void fn_8013B1E8(UnkStruct_8053AB10* self);
void fn_80092984(JUTTexture* self, s32 mapID);                   /* JUTTexture::load */
void fn_8005F538(u32 compareEnable, s32 func, u32 updateEnable); /* GXSetZMode */
void fn_8005C24C(s32 type, s32 fmt, u16 count);                  /* GXBegin */

static inline int getFbWidth(JUTVideo* video) {
    return video->mRenderObj->fbWidth;
}

static inline int getEfbHeight(JUTVideo* video) {
    return video->mRenderObj->efbHeight;
}

#pragma cplusplus on

class TVec3f {
public:
    TVec3f(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    TVec3f(const TVec3f& other) {
        x = other.x;
        y = other.y;
        z = other.z;
    }
    void mul(const TVec3f& other) {
        __vec2x32float__ xy = *(__vec2x32float__*)&x * *(const __vec2x32float__*)&other.x;
        f32 newZ = z * other.z;
        *(__vec2x32float__*)&x = xy;
        z = newZ;
    }

    f32 x;
    f32 y;
    f32 z;
};

#pragma cplusplus reset

static inline void GXPosition3f32(f32 x, f32 y, f32 z) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

static inline void GXTexCoord2f32(f32 s, f32 t) {
    GXWGFifo.f32 = s;
    GXWGFifo.f32 = t;
}

void fn_8016B4D4(UnkStruct_8016B4D4* self) {
    if ((self->unk_0x1CC != 0 && self->unk_0x110 != NULL) || (self->unk_0x1CD != 0 && self->unk_0x118 != NULL)) {
        Vec3f backCenter;
        Vec3f frontCenter;
        Vec3f backHalf;
        Vec3f frontHalf;
        Vec3f backCenterScale;
        Vec3f backHalfScale;
        Vec3f frontCenterScale;
        Vec3f frontHalfScale;
        f32 width;
        f32 height;
        f32 scroll;
        f32 zoom;
        f32 scaleY;
        f32 scaleX;

        width = getFbWidth(lbl_8053A980);
        height = getEfbHeight(lbl_8053A980);
        scroll = (1.0f / 4096.0f) * (self->unk_0x1C0 & 0xFFF);
        scaleX = 0.125f / lbl_8053AB10->unk_0x20->unk_0x2380;
        scaleY = 0.125f / lbl_8053AB10->unk_0x20->unk_0x2384;
        zoom = 1.0f / lbl_8053AB10->unk_0x24->unk_0x858;
        Vec3f_set(&backHalf, zoom * (0.5f * (scaleX * getFbWidth(lbl_8053A980))),
                  zoom * (0.5f * (scaleY * getEfbHeight(lbl_8053A980))), 0.0f);
        Vec3f_set(&backCenter, -lbl_8053AB10->unk_0x24->mViewMtx[0][3] * scaleX,
                  -lbl_8053AB10->unk_0x24->mViewMtx[1][3] * scaleY, 0.0f);
        frontCenter = backCenter;
        frontHalf = backHalf;

        Vec3f_set(&backCenterScale, 1.0f, 3.0f, 1.0f);
        Vec3f_mul(&backCenter, &backCenterScale);
        Vec3f_set(&backHalfScale, 1.0f, 3.0f, 1.0f);
        Vec3f_mul(&backHalf, &backHalfScale);
        Vec3f_set(&frontCenterScale, 1.0f, 0.75f, 1.0f);
        Vec3f_mul(&frontCenter, &frontCenterScale);
        Vec3f_set(&frontHalfScale, 1.0f, 1.5f, 1.0f);
        Vec3f_mul(&frontHalf, &frontHalfScale);
        backCenter.x -= scroll;

        fn_8013B460(lbl_8053AB10);
        fn_8013B1E8(lbl_8053AB10);
        fn_8005F538(0, 3, 0);

        if (self->unk_0x1CC != 0) {
            fn_80092984(self->unk_0x114, 0);
        } else {
            fn_80092984(self->unk_0x11C, 0);
        }
        fn_8005C24C(0x80, 0, 4);
        GXPosition3f32(0.0f, 0.0f, 0.0f);
        GXTexCoord2f32(backCenter.x - backHalf.x, backCenter.y - backHalf.y);
        GXPosition3f32(width, 0.0f, 0.0f);
        GXTexCoord2f32(backCenter.x + backHalf.x, backCenter.y - backHalf.y);
        GXPosition3f32(width, height, 0.0f);
        GXTexCoord2f32(backCenter.x + backHalf.x, backCenter.y + backHalf.y);
        GXPosition3f32(0.0f, height, 0.0f);
        GXTexCoord2f32(backCenter.x - backHalf.x, backCenter.y + backHalf.y);

        if (self->unk_0x1CC != 0) {
            fn_80092984(self->unk_0x110, 0);
        } else {
            fn_80092984(self->unk_0x118, 0);
        }
        fn_8005C24C(0x80, 0, 4);
        GXPosition3f32(0.0f, 0.0f, 0.0f);
        GXTexCoord2f32(frontCenter.x - frontHalf.x, frontCenter.y - frontHalf.y);
        GXPosition3f32(width, 0.0f, 0.0f);
        GXTexCoord2f32(frontCenter.x + frontHalf.x, frontCenter.y - frontHalf.y);
        GXPosition3f32(width, height, 0.0f);
        GXTexCoord2f32(frontCenter.x + frontHalf.x, frontCenter.y + frontHalf.y);
        GXPosition3f32(0.0f, height, 0.0f);
        GXTexCoord2f32(frontCenter.x - frontHalf.x, frontCenter.y + frontHalf.y);
    }
}
