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

typedef struct UnkStruct_8016B248 {
    /* 0x000 */ u8 unk_0x000[0x120];
    /* 0x120 */ JUTTexture* mTexture;
    /* 0x124 */ u8 unk_0x124[0x1CE - 0x124];
    /* 0x1CE */ u8 unk_0x1CE; /* draw the texture */
} UnkStruct_8016B248;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern JUTVideo* lbl_8053A980; /* JUTVideo::sManager */
extern const f32 lbl_8053D938; /* 0.125f */
extern const f32 lbl_8053D93C; /* 1.0f */
extern const f32 lbl_8053D940; /* 0.5f */
extern const f32 lbl_8053D944; /* 0.0f */
extern const f32 lbl_8053D950; /* 1.5f */
extern const f32 lbl_8053D978; /* 0.375f */
extern const f32 lbl_8053D97C; /* 0.75f */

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

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_mul(Vec3f* self, const Vec3f* other) {
    f32 z = self->z * other->z;

    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x * *(const __vec2x32float__*)&other->x;
    self->z = z;
}

/* texture coordinates of the screen's centre and half its size */
static inline void getScreenTexCoords(Vec3f* center, Vec3f* half) {
    Vec3f centerScale;
    Vec3f halfScale;
    f32 zoom;
    f32 scaleY;
    f32 scaleX;

    scaleX = lbl_8053D938 / lbl_8053AB10->unk_0x20->unk_0x2380;
    scaleY = lbl_8053D938 / lbl_8053AB10->unk_0x20->unk_0x2384;
    zoom = lbl_8053D93C / lbl_8053AB10->unk_0x24->unk_0x858;
    Vec3f_set(half, zoom * (lbl_8053D940 * (scaleX * getFbWidth(lbl_8053A980))),
              zoom * (lbl_8053D940 * (scaleY * getEfbHeight(lbl_8053A980))), lbl_8053D944);
    Vec3f_set(center, -lbl_8053AB10->unk_0x24->mViewMtx[0][3] * scaleX,
              -lbl_8053AB10->unk_0x24->mViewMtx[1][3] * scaleY, lbl_8053D944);

    center->x -= lbl_8053D950;
    center->y -= lbl_8053D940;
    Vec3f_set(&centerScale, lbl_8053D940, lbl_8053D940, lbl_8053D93C);
    Vec3f_mul(center, &centerScale);
    center->x += lbl_8053D940;
    center->y += lbl_8053D978;
    Vec3f_set(&halfScale, lbl_8053D93C, lbl_8053D97C, lbl_8053D93C);
    Vec3f_mul(half, &halfScale);
}

static inline void GXPosition3f32(f32 x, f32 y, f32 z) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

static inline void GXTexCoord2f32(f32 s, f32 t) {
    GXWGFifo.f32 = s;
    GXWGFifo.f32 = t;
}

void fn_8016B248(UnkStruct_8016B248* self) {
    if (self->mTexture != NULL && self->unk_0x1CE != 0) {
        Vec3f center;
        Vec3f half;
        Vec3f centerScale;
        Vec3f halfScale;
        f32 width;
        f32 height;
        f32 zoom;
        f32 scaleY;
        f32 scaleX;

        scaleX = lbl_8053D938 / lbl_8053AB10->unk_0x20->unk_0x2380;
        scaleY = lbl_8053D938 / lbl_8053AB10->unk_0x20->unk_0x2384;
        zoom = lbl_8053D93C / lbl_8053AB10->unk_0x24->unk_0x858;
        Vec3f_set(&half, zoom * (lbl_8053D940 * (scaleX * getFbWidth(lbl_8053A980))),
                  zoom * (lbl_8053D940 * (scaleY * getEfbHeight(lbl_8053A980))), lbl_8053D944);
        Vec3f_set(&center, -lbl_8053AB10->unk_0x24->mViewMtx[0][3] * scaleX,
                  -lbl_8053AB10->unk_0x24->mViewMtx[1][3] * scaleY, lbl_8053D944);

        center.x -= lbl_8053D950;
        center.y -= lbl_8053D940;
        Vec3f_set(&centerScale, lbl_8053D940, lbl_8053D940, lbl_8053D93C);
        Vec3f_mul(&center, &centerScale);
        center.x += lbl_8053D940;
        center.y += lbl_8053D978;
        Vec3f_set(&halfScale, lbl_8053D93C, lbl_8053D97C, lbl_8053D93C);
        Vec3f_mul(&half, &halfScale);

        width = getFbWidth(lbl_8053A980);
        height = getEfbHeight(lbl_8053A980);

        fn_8013B460(lbl_8053AB10);
        fn_8013B1E8(lbl_8053AB10);
        fn_80092984(self->mTexture, 0);
        fn_8005F538(0, 3, 0);

        fn_8005C24C(0x80, 0, 4);
        GXPosition3f32(lbl_8053D944, lbl_8053D944, lbl_8053D944);
        GXTexCoord2f32(center.x - half.x, center.y - half.y);
        GXPosition3f32(width, lbl_8053D944, lbl_8053D944);
        GXTexCoord2f32(center.x + half.x, center.y - half.y);
        GXPosition3f32(width, height, lbl_8053D944);
        GXTexCoord2f32(center.x + half.x, center.y + half.y);
        GXPosition3f32(lbl_8053D944, height, lbl_8053D944);
        GXTexCoord2f32(center.x - half.x, center.y + half.y);
    }
}
