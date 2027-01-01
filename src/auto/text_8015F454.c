// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
    f32 f32;
} PPCWGPipe;

static volatile PPCWGPipe GXWGFifo : 0xCC008000;

extern const f32 lbl_8053D628; /* 0.0f */
extern const f32 lbl_8053D638; /* -1.0f */
extern const f32 lbl_8053D63C; /* 1.0f */

static inline void GXPosition3f32(f32 x, f32 y, f32 z) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

static inline void GXTexCoord2f32(f32 s, f32 t) {
    GXWGFifo.f32 = s;
    GXWGFifo.f32 = t;
}

typedef struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} GXColor;

typedef struct GXColorS10 {
    /* 0x0 */ s16 r;
    /* 0x2 */ s16 g;
    /* 0x4 */ s16 b;
    /* 0x6 */ s16 a;
} GXColorS10;

typedef struct ResTIMG {
    /* 0x0 */ u8 format;
    /* 0x1 */ u8 alphaEnabled;
    /* 0x2 */ u16 width;
    /* 0x4 */ u16 height;
} ResTIMG;

typedef struct JUTTexture {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ const ResTIMG* mTexInfo;
} JUTTexture;

typedef struct UnkBox_8015F454 {
    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
} UnkBox_8015F454;

typedef struct UnkStruct_8053AB10 UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;

void fn_8005A464(s32 attr, s32 type);                                             /* GXSetVtxDesc */
void fn_8005AD7C(void);                                                           /* GXClearVtxDesc */
void fn_8005ADB4(s32 fmt, s32 attr, s32 count, s32 type, u8 frac);                /* GXSetVtxAttrFmt */
void fn_8005B6BC(s32 dst, s32 func, s32 src, u32 mtx, u8 normalize, u32 postMtx); /* GXSetTexCoordGen2 */
void fn_8005B93C(u8 numTexGens);                                                  /* GXSetNumTexGens */
void fn_8005C24C(s32 type, s32 fmt, u16 count);                                   /* GXBegin */
void fn_8005EA6C(s32 stage, s32 a, s32 b, s32 c, s32 d);                          /* GXSetTevColorIn */
void fn_8005EAB0(s32 stage, s32 a, s32 b, s32 c, s32 d);                          /* GXSetTevAlphaIn */
void fn_8005EAF4(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 outReg);   /* GXSetTevColorOp */
void fn_8005EB5C(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 outReg);   /* GXSetTevAlphaOp */
void fn_8005EBC4(s32 reg, GXColor color);                                         /* GXSetTevColor */
void fn_8005EC40(s32 reg, GXColorS10 color);                                      /* GXSetTevColorS10 */
void fn_8005EDE8(s32 stage, s32 rasSel, s32 texSel);                              /* GXSetTevSwapMode */
void fn_8005EE30(s32 table, s32 red, s32 green, s32 blue, s32 alpha);             /* GXSetTevSwapModeTable */
void fn_8005EF80(s32 stage, s32 coord, u32 map, s32 color);                       /* GXSetTevOrder */
void fn_8005F11C(u8 numStages);                                                   /* GXSetNumTevStages */
void fn_8005F48C(s32 type, s32 srcFactor, s32 dstFactor, s32 op);                 /* GXSetBlendMode */
void fn_8005F538(u32 compareEnable, s32 func, u32 updateEnable);                  /* GXSetZMode */
void fn_80092984(JUTTexture* self, s32 texMapID);                                 /* JUTTexture::load */
void fn_8013B1E8(UnkStruct_8053AB10* self);
void fn_8013B490(UnkStruct_8053AB10* self);

static inline int getWidth(const JUTTexture* texture) {
    return texture->mTexInfo->width;
}

static inline int getHeight(const JUTTexture* texture) {
    return texture->mTexInfo->height;
}

static inline int getFormat(const JUTTexture* texture) {
    return texture->mTexInfo->format;
}

void fn_8015F454(JUTTexture* texture, const UnkBox_8015F454* box, const UnkBox_8015F454* texBox, const GXColor* color0,
                 const GXColorS10* color1, JUTTexture* mask, u8 centered, u8 blend) {
    f32 s0 = texBox->x0;
    f32 t0 = texBox->y0;
    f32 s1 = texBox->x1;
    f32 t1 = texBox->y1;

    fn_8013B490(lbl_8053AB10);
    fn_8013B1E8(lbl_8053AB10);
    fn_80092984(texture, 0);
    if (mask != NULL) {
        fn_8005AD7C();
        fn_8005A464(9, 1);                /* GX_VA_POS, GX_DIRECT */
        fn_8005A464(13, 1);               /* GX_VA_TEX0, GX_DIRECT */
        fn_8005A464(14, 1);               /* GX_VA_TEX1, GX_DIRECT */
        fn_8005ADB4(0, 9, 1, 4, 0);       /* GX_POS_XYZ, GX_F32 */
        fn_8005ADB4(0, 13, 1, 4, 0);      /* GX_TEX_ST, GX_F32 */
        fn_8005ADB4(0, 14, 1, 4, 0);      /* GX_TEX_ST, GX_F32 */
        fn_8005B6BC(0, 1, 4, 60, 0, 125); /* GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_PTIDENTITY */
        fn_8005B6BC(1, 1, 5, 60, 0, 125); /* GX_TG_MTX2x4, GX_TG_TEX1, GX_IDENTITY, GX_PTIDENTITY */
        fn_8005B93C(2);
        fn_80092984(mask, 1);
        fn_8005EF80(1, 1, 1, 0xFF);    /* GX_COLOR_NULL */
        fn_8005EA6C(1, 15, 15, 15, 0); /* GX_CC_ZERO x3, GX_CC_CPREV */
        fn_8005EAF4(1, 0, 0, 0, 1, 0);
        fn_8005EAB0(1, 7, 0, 4, 7); /* GX_CA_ZERO, GX_CA_APREV, GX_CA_TEXA, GX_CA_ZERO */
        fn_8005EB5C(1, 0, 0, 0, 1, 0);
        if (getFormat(mask) == 14) { /* GX_TF_CMPR */
            fn_8005EDE8(1, 0, 1);
            fn_8005EE30(1, 3, 3, 3, 0);
        }
        fn_8005F11C(2);
    }
    fn_8005EBC4(1, *color0); /* GX_TEVREG0 */
    if (color1 != NULL) {
        fn_8005EC40(2, *color1); /* GX_TEVREG1 */
    }
    fn_8005F538(0, 3, 0); /* GX_LEQUAL */
    if (blend) {
        fn_8005F48C(1, 4, 1, 15); /* GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_SET */
    }

    s0 /= getWidth(texture);
    t0 /= getHeight(texture);
    s1 /= getWidth(texture);
    t1 /= getHeight(texture);

    fn_8005C24C(0x80, 0, 4); /* GX_QUADS */
    if (mask != NULL) {
        if (centered) {
            GXPosition3f32(box->x0, box->y0, lbl_8053D628);
            GXTexCoord2f32(s0, t0);
            GXTexCoord2f32(lbl_8053D638, lbl_8053D638);
            GXPosition3f32(box->x1, box->y0, lbl_8053D628);
            GXTexCoord2f32(s1, t0);
            GXTexCoord2f32(lbl_8053D63C, lbl_8053D638);
            GXPosition3f32(box->x1, box->y1, lbl_8053D628);
            GXTexCoord2f32(s1, t1);
            GXTexCoord2f32(lbl_8053D63C, lbl_8053D63C);
            GXPosition3f32(box->x0, box->y1, lbl_8053D628);
            GXTexCoord2f32(s0, t1);
            GXTexCoord2f32(lbl_8053D638, lbl_8053D63C);
        } else {
            GXPosition3f32(box->x0, box->y0, lbl_8053D628);
            GXTexCoord2f32(s0, t0);
            GXTexCoord2f32(lbl_8053D628, lbl_8053D628);
            GXPosition3f32(box->x1, box->y0, lbl_8053D628);
            GXTexCoord2f32(s1, t0);
            GXTexCoord2f32(lbl_8053D63C, lbl_8053D628);
            GXPosition3f32(box->x1, box->y1, lbl_8053D628);
            GXTexCoord2f32(s1, t1);
            GXTexCoord2f32(lbl_8053D63C, lbl_8053D63C);
            GXPosition3f32(box->x0, box->y1, lbl_8053D628);
            GXTexCoord2f32(s0, t1);
            GXTexCoord2f32(lbl_8053D628, lbl_8053D63C);
        }
    } else {
        GXPosition3f32(box->x0, box->y0, lbl_8053D628);
        GXTexCoord2f32(s0, t0);
        GXPosition3f32(box->x1, box->y0, lbl_8053D628);
        GXTexCoord2f32(s1, t0);
        GXPosition3f32(box->x1, box->y1, lbl_8053D628);
        GXTexCoord2f32(s1, t1);
        GXPosition3f32(box->x0, box->y1, lbl_8053D628);
        GXTexCoord2f32(s0, t1);
    }
}
#pragma cplusplus reset
