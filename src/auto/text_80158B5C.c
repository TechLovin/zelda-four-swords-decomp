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

typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
    f32 f32;
} PPCWGPipe;

volatile PPCWGPipe GXWGFifo : 0xCC008000;

typedef struct Vec {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec;

typedef struct JUTTexture JUTTexture;
typedef struct UnkStruct_8053AB10 UnkStruct_8053AB10;

typedef struct UnkStruct_80158B5C {
    /* 0x0 */ u8 unk_0x0[0x4];
    /* 0x4 */ u32 unk_0x4;
    /* 0x8 */ JUTTexture* mTexture;
    /* 0xC */ u8 unk_0xC;
    /* 0xD */ u8 unk_0xD;
    /* 0xE */ u8 mAlpha;
} UnkStruct_80158B5C;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053D43C; /* 1.0f */
extern const f32 lbl_8053D450; /* -1.0f */

void fn_8013B438(UnkStruct_8053AB10* self);
void fn_80092984(JUTTexture* self, s32 mapID);                                              /* JUTTexture::load */
void fn_8005A464(s32 attr, s32 type);                                                       /* GXSetVtxDesc */
void fn_8005AD7C(void);                                                                     /* GXClearVtxDesc */
void fn_8005ADB4(s32 fmt, s32 attr, s32 count, s32 type, u8 frac);                          /* GXSetVtxAttrFmt */
void fn_8005B6BC(s32 coord, s32 func, s32 src, u32 mtx, u8 normalize, u32 postMtx);         /* GXSetTexCoordGen2 */
void fn_8005B93C(u8 numTexGens);                                                            /* GXSetNumTexGens */
void fn_8005C24C(s32 type, s32 fmt, u16 count);                                             /* GXBegin */
void fn_8005C46C(s32 cullMode);                                                             /* GXSetCullMode */
void fn_8005D3C8(u8 numChans);                                                              /* GXSetNumChans */
void fn_8005D404(s32 chan, u8 enable, s32 ambSrc, s32 matSrc, u32 lightMask, s32 diffuseFunc, s32 attnFunc); /* GXSetChanCtrl */
void fn_8005EA6C(s32 stage, s32 a, s32 b, s32 c, s32 d);                                    /* GXSetTevColorIn */
void fn_8005EAB0(s32 stage, s32 a, s32 b, s32 c, s32 d);                                    /* GXSetTevAlphaIn */
void fn_8005EAF4(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 outReg);             /* GXSetTevColorOp */
void fn_8005EB5C(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 outReg);             /* GXSetTevAlphaOp */
void fn_8005EDE8(s32 stage, s32 rasSel, s32 texSel);                                        /* GXSetTevSwapMode */
void fn_8005EE30(s32 table, s32 red, s32 green, s32 blue, s32 alpha);                       /* GXSetTevSwapModeTable */
void fn_8005EEB0(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);                           /* GXSetAlphaCompare */
void fn_8005EF80(s32 stage, s32 coord, u32 map, s32 color);                                 /* GXSetTevOrder */
void fn_8005F11C(u8 numTevStages);                                                          /* GXSetNumTevStages */
void fn_8005F48C(s32 type, s32 srcFactor, s32 dstFactor, s32 op);                           /* GXSetBlendMode */
void fn_8005F4E0(u8 updateEnable);                                                          /* GXSetColorUpdate */
void fn_8005F50C(u8 updateEnable);                                                          /* GXSetAlphaUpdate */
void fn_8005F538(u8 compareEnable, s32 func, u8 updateEnable);                              /* GXSetZMode */
void fn_8005F56C(u8 beforeTex);                                                             /* GXSetZCompLoc */

/* The original is C++: the tint is a JUTColor temporary passed by value. */
#pragma cplusplus on

/* Class and member names follow JSystem (inferred) */
struct JUTColor {
    JUTColor(u8 red, u8 green, u8 blue, u8 alpha) { set(red, green, blue, alpha); }
    void set(u8 red, u8 green, u8 blue, u8 alpha) {
        r = red;
        g = green;
        b = blue;
        a = alpha;
    }

    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
};

extern "C" void fn_8005EBC4(s32 reg, JUTColor color); /* GXSetTevColor */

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

#pragma cplusplus on
extern "C" void fn_80158B5C(UnkStruct_80158B5C* self, s32 layer, const Vec* pos, JUTColor color, f32 size) {
    if (layer < 8 && (self->unk_0xC < 0xFF || self->unk_0x4 != 0xFFFFFF00)) {
        f32 right;
        f32 uvMin;
        f32 left;
        f32 z;
        f32 y;
        f32 front;

        fn_8013B438(lbl_8053AB10);
        fn_8005AD7C();
        fn_8005A464(9, 1);
        fn_8005A464(13, 1);
        fn_8005ADB4(0, 9, 1, 4, 0);
        fn_8005ADB4(0, 13, 1, 4, 0);
        fn_8005D404(4, FALSE, 0, 0, 0, 0, 2);
        fn_8005D3C8(1);
        fn_8005B6BC(0, 1, 4, 60, FALSE, 125);
        fn_8005B93C(1);
        if (self->mAlpha < 0xFF) {
            fn_8005EBC4(1, JUTColor(color.r, color.g, color.b, color.a * self->mAlpha / 255));
        } else {
            fn_8005EBC4(1, color);
        }
        fn_8005EF80(0, 0, 0, 0xFF);
        fn_8005EA6C(0, 15, 2, 8, 15);
        fn_8005EAB0(0, 7, 1, 4, 7);
        fn_8005EAF4(0, 0, 0, 0, TRUE, 0);
        fn_8005EB5C(0, 0, 0, 1, TRUE, 0);
        fn_8005EDE8(0, 0, 1);
        fn_8005EE30(1, 0, 0, 0, 0);
        fn_8005F11C(1);
        fn_8005F48C(1, 1, 1, 15);
        fn_8005F538(FALSE, 3, FALSE);
        fn_8005F56C(TRUE);
        fn_8005EEB0(7, 0, 0, 7, 0);
        fn_8005F4E0(FALSE);
        fn_8005F50C(TRUE);
        fn_8005C46C(0);
        fn_80092984(self->mTexture, 0);

        fn_8005C24C(0x80, 0, 4);
        left = pos->x - size;
        right = pos->x + size;
        y = pos->y;
        z = pos->z;
        front = z + size;
        z -= size;
        uvMin = lbl_8053D450;
        GXPosition3f32(left, y, front);
        GXTexCoord2f32(uvMin, uvMin);
        GXPosition3f32(right, y, front);
        GXTexCoord2f32(lbl_8053D43C, uvMin);
        GXPosition3f32(right, y, z);
        GXTexCoord2f32(lbl_8053D43C, lbl_8053D43C);
        GXPosition3f32(left, y, z);
        GXTexCoord2f32(uvMin, lbl_8053D43C);
    }
}
#pragma cplusplus reset
