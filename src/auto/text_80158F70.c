// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
    f32 f32;
} PPCWGPipe;

volatile PPCWGPipe GXWGFifo : 0xCC008000;

typedef struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} GXColor;

typedef struct GXRenderModeObj {
    /* 0x0 */ s32 viTVmode;
    /* 0x4 */ u16 fbWidth;
    /* 0x6 */ u16 efbHeight;
} GXRenderModeObj;

typedef struct JUTVideo {
    /* 0x0 */ void* vtable;
    /* 0x4 */ GXRenderModeObj* mRenderObj;
} JUTVideo;

typedef struct JUTTexture JUTTexture;
typedef struct UnkStruct_8053AB10 UnkStruct_8053AB10;

/* Same class as in text_80158B5C.c */
typedef struct UnkStruct_80158B5C {
    /* 0x0 */ u8 unk_0x0[0x4];
    /* 0x4 */ u32 unk_0x4; /* RGBA color */
    /* 0x8 */ JUTTexture* mTexture;
    /* 0xC */ u8 unk_0xC;
    /* 0xD */ u8 unk_0xD;
    /* 0xE */ u8 mAlpha;
} UnkStruct_80158B5C;

extern JUTVideo* lbl_8053A980; /* JUTVideo::sManager */
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053D440;     /* 0.0f */
extern const GXColor lbl_80543F28; /* { 0, 0, 0, 0 } */

void fn_8013B460(UnkStruct_8053AB10* self);
void fn_8005A464(s32 attr, s32 type);                                                       /* GXSetVtxDesc */
void fn_8005AD7C(void);                                                                     /* GXClearVtxDesc */
void fn_8005ADB4(s32 fmt, s32 attr, s32 count, s32 type, u8 frac);                          /* GXSetVtxAttrFmt */
void fn_8005B93C(u8 numTexGens);                                                            /* GXSetNumTexGens */
void fn_8005C24C(s32 type, s32 fmt, u16 count);                                             /* GXBegin */
void fn_8005C46C(s32 cullMode);                                                             /* GXSetCullMode */
void fn_8005D3C8(u8 numChans);                                                              /* GXSetNumChans */
void fn_8005D404(s32 chan, u8 enable, s32 ambSrc, s32 matSrc, u32 lightMask, s32 diffuseFunc, s32 attnFunc); /* GXSetChanCtrl */
void fn_8005EA6C(s32 stage, s32 a, s32 b, s32 c, s32 d);                                    /* GXSetTevColorIn */
void fn_8005EAB0(s32 stage, s32 a, s32 b, s32 c, s32 d);                                    /* GXSetTevAlphaIn */
void fn_8005EAF4(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 outReg);             /* GXSetTevColorOp */
void fn_8005EB5C(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 outReg);             /* GXSetTevAlphaOp */
void fn_8005EBC4(s32 reg, GXColor color);                                                   /* GXSetTevColor */
void fn_8005EDE8(s32 stage, s32 rasSel, s32 texSel);                                        /* GXSetTevSwapMode */
void fn_8005EEB0(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);                           /* GXSetAlphaCompare */
void fn_8005EF80(s32 stage, s32 coord, u32 map, s32 color);                                 /* GXSetTevOrder */
void fn_8005F11C(u8 numTevStages);                                                          /* GXSetNumTevStages */
void fn_8005F48C(s32 type, s32 srcFactor, s32 dstFactor, s32 op);                           /* GXSetBlendMode */
void fn_8005F4E0(u8 updateEnable);                                                          /* GXSetColorUpdate */
void fn_8005F50C(u8 updateEnable);                                                          /* GXSetAlphaUpdate */
void fn_8005F538(u8 compareEnable, s32 func, u8 updateEnable);                              /* GXSetZMode */
void fn_8005F56C(u8 beforeTex);                                                             /* GXSetZCompLoc */

static inline int JUTVideo_getFbWidth(const JUTVideo* self) {
    return self->mRenderObj->fbWidth;
}

static inline int JUTVideo_getEfbHeight(const JUTVideo* self) {
    return self->mRenderObj->efbHeight;
}

static inline void GXPosition3f32(f32 x, f32 y, f32 z) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

static inline void drawScreenQuad(f32 width, f32 height) {
    fn_8005C24C(0x80, 0, 4); /* GX_QUADS */
    GXPosition3f32(lbl_8053D440, lbl_8053D440, lbl_8053D440);
    GXPosition3f32(width, lbl_8053D440, lbl_8053D440);
    GXPosition3f32(width, height, lbl_8053D440);
    GXPosition3f32(lbl_8053D440, height, lbl_8053D440);
}

void fn_80158F70(UnkStruct_80158B5C* self) {
    if (self->unk_0x4 != 0xFFFFFF00 || self->unk_0xC < 0xFF) {
        f32 width = JUTVideo_getFbWidth(lbl_8053A980);
        f32 height = JUTVideo_getEfbHeight(lbl_8053A980);

        fn_8013B460(lbl_8053AB10);
        fn_8005AD7C();
        fn_8005A464(9, 1);
        fn_8005ADB4(0, 9, 1, 4, 0);
        fn_8005D404(4, FALSE, 0, 0, 0, 0, 2);
        fn_8005D3C8(1);
        fn_8005B93C(0);
        fn_8005EF80(0, 0xFF, 0xFF, 0xFF);
        fn_8005EAF4(0, 0, 0, 0, TRUE, 0);
        fn_8005EB5C(0, 0, 0, 0, TRUE, 0);
        fn_8005EDE8(0, 0, 0);
        fn_8005F11C(1);
        fn_8005F538(FALSE, 3, FALSE);
        fn_8005F56C(TRUE);
        fn_8005EEB0(7, 0, 0, 7, 0);
        fn_8005C46C(0);

        if (self->unk_0xC < 0xFF) {
            fn_8005EBC4(1, (GXColor){ 0, 0, 0, self->unk_0xC });
            fn_8005EA6C(0, 15, 15, 15, 15);
            fn_8005EAB0(0, 7, 7, 7, 1);
            fn_8005F48C(1, 1, 1, 15);
            fn_8005F4E0(FALSE);
            fn_8005F50C(TRUE);
            drawScreenQuad(width, height);
        }

        fn_8005F4E0(TRUE);
        fn_8005F50C(FALSE);
        if (self->unk_0x4 != 0xFFFFFF00) {
            fn_8005EBC4(1, *(GXColor*)&self->unk_0x4);
            fn_8005EA6C(0, 15, 15, 15, 2);
            fn_8005EAB0(0, 7, 7, 7, 1);
            if (self->unk_0xD) {
                fn_8005F48C(1, 2, 6, 15);
            } else {
                fn_8005F48C(1, 4, 2, 15);
            }
            drawScreenQuad(width, height);
        }

        if (self->unk_0xC < 0xFF) {
            fn_8005F48C(1, 0, 6, 15);
            fn_8005F4E0(TRUE);
            fn_8005F50C(FALSE);
            drawScreenQuad(width, height);
        }
    }
}
