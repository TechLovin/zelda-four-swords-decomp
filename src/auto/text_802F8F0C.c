// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} GXColor;

// Palette remapping: entry i is the palette drawn in place of palette i.
typedef struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ GXColor unk_0x10; // TEV register 0
    /* 0x14 */ GXColor unk_0x14; // TEV register 1
} UnkPaletteMap;

// Optional draw parameters of fn_801EFD34 and fn_801F02BC.
typedef struct UnkDrawParams {
    /* 0x00 */ UnkPaletteMap mPaletteMap;
    /* 0x18 */ void* mMtx;
    /* 0x1C */ u8 unk_0x1C[0x26 - 0x1C];
    /* 0x26 */ u8 mZCompare;
    /* 0x28 */ s32 mZFunc;
    /* 0x2C */ u8 mZUpdate;
    /* 0x2D */ u8 mAlphaUpdate;
    /* 0x2E */ u8 mAlphaRef;
    /* 0x30 */ s32 unk_0x30;
    /* 0x34 */ s32 mBlendType; // 1: additive, 2: destination alpha, otherwise normal
    /* 0x38 */ s32 unk_0x38;
} UnkDrawParams;

extern const GXColor lbl_805414F4; // white
extern const GXColor lbl_80543F60; // transparent black

void fn_8005A464(s32 attr, s32 type);                                                       /* GXSetVtxDesc */
void fn_8005AD7C(void);                                                                     /* GXClearVtxDesc */
void fn_8005ADB4(s32 fmt, s32 attr, s32 count, s32 type, u8 frac);                          /* GXSetVtxAttrFmt */
void fn_8005B6BC(s32 coord, s32 func, s32 src, u32 mtx, u8 normalize, u32 postMtx);         /* GXSetTexCoordGen2 */
void fn_8005B93C(u8 numTexGens);                                                            /* GXSetNumTexGens */
void fn_8005C46C(s32 cullMode);                                                             /* GXSetCullMode */
void fn_8005D3C8(u8 numChans);                                                              /* GXSetNumChans */
void fn_8005D404(s32 chan, u8 enable, s32 ambSrc, s32 matSrc, u32 lightMask, s32 diffuseFunc, s32 attnFunc); /* GXSetChanCtrl */
void fn_8005E8B8(u8 numIndStages);                                                          /* GXSetNumIndStages */
void fn_8005EA6C(s32 stage, s32 a, s32 b, s32 c, s32 d);                                    /* GXSetTevColorIn */
void fn_8005EAB0(s32 stage, s32 a, s32 b, s32 c, s32 d);                                    /* GXSetTevAlphaIn */
void fn_8005EAF4(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 outReg);             /* GXSetTevColorOp */
void fn_8005EB5C(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 outReg);             /* GXSetTevAlphaOp */
void fn_8005EBC4(s32 reg, GXColor color);                                                   /* GXSetTevColor */
void fn_8005EDE8(s32 stage, s32 rasSel, s32 texSel);                                        /* GXSetTevSwapMode */
void fn_8005EEB0(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);                           /* GXSetAlphaCompare */
void fn_8005F11C(u8 numTevStages);                                                          /* GXSetNumTevStages */
void fn_8005F48C(s32 type, s32 srcFactor, s32 dstFactor, s32 op);                           /* GXSetBlendMode */
void fn_8005F4E0(u8 updateEnable);                                                          /* GXSetColorUpdate */
void fn_8005F50C(u8 updateEnable);                                                          /* GXSetAlphaUpdate */
void fn_8005F538(u8 compareEnable, s32 func, u8 updateEnable);                              /* GXSetZMode */
void fn_8005F56C(u8 beforeTex);                                                             /* GXSetZCompLoc */

void fn_802F8F0C(void* self, const UnkDrawParams* params) {
    fn_8005AD7C();
    fn_8005A464(9, 1);
    fn_8005A464(13, 1);
    fn_8005ADB4(0, 9, 1, 4, 0);
    fn_8005ADB4(0, 13, 1, 4, 0);
    fn_8005D404(4, FALSE, 0, 0, 0, 0, 2);
    fn_8005D3C8(1);
    fn_8005B6BC(0, 1, 4, 60, FALSE, 125);
    fn_8005B93C(1);
    if (params != NULL) {
        fn_8005EBC4(1, params->mPaletteMap.unk_0x10);
        fn_8005EBC4(2, params->mPaletteMap.unk_0x14);
    } else {
        fn_8005EBC4(1, lbl_805414F4);
        fn_8005EBC4(2, lbl_80543F60);
    }
    fn_8005EA6C(0, 15, 8, 2, 4);
    fn_8005EAB0(0, 7, 4, 1, 2);
    fn_8005EAF4(0, 0, 0, 0, TRUE, 0);
    fn_8005EB5C(0, 0, 0, 0, TRUE, 0);
    fn_8005EDE8(0, 0, 0);
    fn_8005F11C(1);
    fn_8005E8B8(0);
    if (params != NULL && params->mBlendType == 1) {
        fn_8005F48C(1, 4, 1, 5);
    } else if (params != NULL && params->mBlendType == 2) {
        fn_8005F48C(1, 6, 7, 5);
    } else {
        fn_8005F48C(1, 4, 5, 5);
    }
    if (params != NULL) {
        fn_8005F538(params->mZCompare, params->mZFunc, params->mZUpdate);
    } else {
        fn_8005F538(TRUE, 3, TRUE);
    }
    fn_8005F56C(FALSE);
    fn_8005F4E0(TRUE);
    if (params != NULL) {
        fn_8005F50C(params->mAlphaUpdate);
        fn_8005EEB0(4, params->mAlphaRef, 0, 7, 0);
    } else {
        fn_8005F50C(FALSE);
        fn_8005EEB0(4, 0, 0, 7, 0);
    }
    fn_8005C46C(0);
}
