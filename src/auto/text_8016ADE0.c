// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];

typedef struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} GXColor;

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

typedef struct UnkStruct_8016AD84 {
    /* 0x000 */ u8 unk_0x000[0xF4];
    /* 0x0F4 */ JUTTexture* mTexture;
    /* 0x0F8 */ u8 unk_0x0F8[0x1C0 - 0xF8];
    /* 0x1C0 */ s32 unk_0x1C0;
    /* 0x1C4 */ u8 unk_0x1C4[0x1EC - 0x1C4];
    /* 0x1EC */ u8 mAlpha;
} UnkStruct_8016AD84;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern JUTVideo* lbl_8053A980;     /* JUTVideo::sManager */
extern const GXColor lbl_80543F38; /* all zero */
extern const f32 lbl_8053D938;     /* 0.125f */
extern const f32 lbl_8053D93C;     /* 1.0f */
extern const f32 lbl_8053D940;     /* 0.5f */
extern const f32 lbl_8053D944;     /* 0.0f */
extern const f32 lbl_8053D964;     /* 1.0f / 2048.0f */

void fn_8013B460(UnkStruct_8053AB10* self);
void fn_8013B1E8(UnkStruct_8053AB10* self);
void fn_80092984(JUTTexture* self, s32 mapID);                   /* JUTTexture::load */
void fn_8005EBC4(s32 reg, GXColor color);                        /* GXSetTevColor */
void fn_8005F538(u32 compareEnable, s32 func, u32 updateEnable); /* GXSetZMode */
void fn_8005F56C(u8 beforeTex);                                  /* GXSetZCompLoc */
void fn_8005C24C(s32 type, s32 fmt, u16 count);                  /* GXBegin */

static inline int getFbWidth(JUTVideo* video) {
    return video->mRenderObj->fbWidth;
}

static inline int getEfbHeight(JUTVideo* video) {
    return video->mRenderObj->efbHeight;
}

static inline void setTevAlpha(u8 alpha) {
    GXColor color = lbl_80543F38;

    color.a = alpha;
    fn_8005EBC4(1, color);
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

void fn_8016ADE0(UnkStruct_8016AD84* self) {
    if (self->mAlpha != 0) {
        f32 halfS;
        f32 halfT;
        f32 s;
        f32 t;
        f32 width;
        f32 height;
        f32 scroll;
        f32 zoom;
        f32 scaleY;
        f32 scaleX;
        GXColor color;

        width = getFbWidth(lbl_8053A980);
        height = getEfbHeight(lbl_8053A980);
        scroll = lbl_8053D964 * (self->unk_0x1C0 & 0x7FF);
        scaleX = lbl_8053D938 / lbl_8053AB10->unk_0x20->unk_0x2380;
        scaleY = lbl_8053D938 / lbl_8053AB10->unk_0x20->unk_0x2384;
        zoom = lbl_8053D93C / lbl_8053AB10->unk_0x24->unk_0x858;
        halfS = zoom * (lbl_8053D940 * (scaleX * getFbWidth(lbl_8053A980)));
        halfT = zoom * (lbl_8053D940 * (scaleY * getEfbHeight(lbl_8053A980)));
        s = -lbl_8053AB10->unk_0x24->mViewMtx[0][3] * scaleX;
        t = -lbl_8053AB10->unk_0x24->mViewMtx[1][3] * scaleY;
        s -= scroll;
        t -= scroll;

        fn_8013B460(lbl_8053AB10);
        fn_8013B1E8(lbl_8053AB10);
        fn_80092984(self->mTexture, 0);

        color = lbl_80543F38;
        color.a = self->mAlpha;
        fn_8005EBC4(1, color);
        fn_8005F538(0, 3, 0);
        fn_8005F56C(0);

        fn_8005C24C(0x80, 0, 4);
        GXPosition3f32(lbl_8053D944, lbl_8053D944, lbl_8053D944);
        GXTexCoord2f32(s - halfS, t - halfT);
        GXPosition3f32(width, lbl_8053D944, lbl_8053D944);
        GXTexCoord2f32(s + halfS, t - halfT);
        GXPosition3f32(width, height, lbl_8053D944);
        GXTexCoord2f32(s + halfS, t + halfT);
        GXPosition3f32(lbl_8053D944, height, lbl_8053D944);
        GXTexCoord2f32(s - halfS, t + halfT);
    }
}
