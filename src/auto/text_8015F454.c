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

#define GXWGFifo (*(volatile PPCWGPipe*)0xCC008000)

static inline void GXPosition3f32(const f32 x, const f32 y, const f32 z) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

static inline void GXTexCoord2f32(const f32 s, const f32 t) {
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
