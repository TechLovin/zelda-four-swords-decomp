// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} GXColor;

typedef struct UnkCamera UnkCamera;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkCamera* unk_0x24;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;

extern const f32 lbl_8053CDDC; /* 0.0f */
extern const f32 lbl_8053CDE0;

void fn_800468F8(const Mtx a, const Mtx b, Mtx ab); /* PSMTXConcat */
void fn_8030DD20(UnkCamera* self, Mtx mtx);
void fn_8030DFE8(UnkCamera* self, u8 arg1);

void fn_8005A464(s32 attr, s32 type);                              /* GXSetVtxDesc */
void fn_8005AD7C(void);                                            /* GXClearVtxDesc */
void fn_8005ADB4(s32 fmt, s32 attr, s32 count, s32 type, u8 frac); /* GXSetVtxAttrFmt */
void fn_8005B93C(u8 numTexGens);                                   /* GXSetNumTexGens */
void fn_8005C46C(s32 cullMode);                                    /* GXSetCullMode */
void fn_8005D3C8(u8 numChans);                                     /* GXSetNumChans */
void fn_8005D404(s32 chan, u8 enable, s32 ambSrc, s32 matSrc, u32 lightMask, s32 diffuseFunc,
                 s32 attnFunc);                                                 /* GXSetChanCtrl */
void fn_8005E8B8(u8 numIndStages);                                              /* GXSetNumIndStages */
void fn_8005E8DC(s32 stage);                                                    /* GXSetTevDirect */
void fn_8005EA6C(s32 stage, s32 a, s32 b, s32 c, s32 d);                        /* GXSetTevColorIn */
void fn_8005EAB0(s32 stage, s32 a, s32 b, s32 c, s32 d);                        /* GXSetTevAlphaIn */
void fn_8005EAF4(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 outReg); /* GXSetTevColorOp */
void fn_8005EB5C(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 outReg); /* GXSetTevAlphaOp */
void fn_8005EBC4(s32 reg, GXColor color);                                       /* GXSetTevColor */
void fn_8005EDE8(s32 stage, s32 rasSel, s32 texSel);                            /* GXSetTevSwapMode */
void fn_8005EEB0(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);               /* GXSetAlphaCompare */
void fn_8005EF80(s32 stage, s32 coord, u32 map, s32 color);                     /* GXSetTevOrder */
void fn_8005F11C(u8 numTevStages);                                              /* GXSetNumTevStages */
void fn_8005F48C(s32 type, s32 srcFactor, s32 dstFactor, s32 op);               /* GXSetBlendMode */
void fn_8005F4E0(u8 updateEnable);                                              /* GXSetColorUpdate */
void fn_8005F50C(u8 updateEnable);                                              /* GXSetAlphaUpdate */
void fn_8005F538(u8 compareEnable, s32 func, u8 updateEnable);                  /* GXSetZMode */
void fn_8005F56C(u8 beforeTex);                                                 /* GXSetZCompLoc */
void fn_8005FB40(s32 mode);

/* PSMTXCopy */
static inline void Mtx_copy(const Mtx src, Mtx dst) {
    __vec2x32float__ row0xy = *(const __vec2x32float__*)&src[0][0];
    __vec2x32float__ row0zw = *(const __vec2x32float__*)&src[0][2];
    __vec2x32float__ row1xy = *(const __vec2x32float__*)&src[1][0];
    __vec2x32float__ row1zw = *(const __vec2x32float__*)&src[1][2];
    __vec2x32float__ row2xy = *(const __vec2x32float__*)&src[2][0];
    __vec2x32float__ row2zw = *(const __vec2x32float__*)&src[2][2];

    *(__vec2x32float__*)&dst[0][0] = row0xy;
    *(__vec2x32float__*)&dst[0][2] = row0zw;
    *(__vec2x32float__*)&dst[1][0] = row1xy;
    *(__vec2x32float__*)&dst[1][2] = row1zw;
    *(__vec2x32float__*)&dst[2][0] = row2xy;
    *(__vec2x32float__*)&dst[2][2] = row2zw;
}

// Offset towards the camera of a layer and a priority; a position above the ground of layer 0 counts as layer 1.
static inline f32 getDepthOffset(const Vec3f* pos, s32 layer, s32 priority) {
    if (pos->z > lbl_8053CDDC && layer < 1) {
        layer++;
        priority--;
    }
    return (layer << 10) + (priority << 7);
}

// Offset towards the camera of a layer and a priority; a position above the ground of layer 0 counts as layer 1.
static inline f32 getLayerOffset(f32 z, s32 layer, s32 priority) {
    if (z > lbl_8053CDDC && layer < 1) {
        layer++;
        priority--;
    }
    return (layer << 10) + (priority << 7);
}

void fn_8013AC90(const Vec3f* pos, const GXColor* color, s32 layer, s32 priority, const Mtx baseMtx, f32 scale) {
    f32 z;
    f32 y;
    f32 x;
    Mtx mtx;
    Mtx tmp;

    mtx[0][0] = scale;
    mtx[0][1] = lbl_8053CDDC;
    mtx[0][2] = lbl_8053CDDC;
    mtx[0][3] = lbl_8053CDDC;
    mtx[1][0] = lbl_8053CDDC;
    mtx[1][1] = lbl_8053CDDC;
    mtx[1][2] = scale;
    mtx[1][3] = lbl_8053CDDC;
    mtx[2][0] = lbl_8053CDDC;
    mtx[2][1] = scale;
    mtx[2][2] = lbl_8053CDDC;
    mtx[2][3] = lbl_8053CDDC;

    if (baseMtx != NULL) {
        f32 offset = getLayerOffset(pos->z, layer, priority);

        Mtx_copy(baseMtx, tmp);
        tmp[1][3] += offset;
        tmp[2][3] += offset;
        fn_800468F8(tmp, mtx, mtx);
        x = pos->x;
        y = pos->y;
        z = pos->z;
    } else {
        f32 offset = getLayerOffset(pos->z, layer, priority);

        x = pos->x;
        y = pos->y + offset;
        z = pos->z + offset;
    }

    mtx[1][0] *= lbl_8053CDE0;
    mtx[1][1] *= lbl_8053CDE0;
    mtx[1][2] *= lbl_8053CDE0;
    mtx[2][0] *= lbl_8053CDE0;
    mtx[2][1] *= lbl_8053CDE0;
    mtx[2][2] *= lbl_8053CDE0;
    mtx[0][3] += x;
    mtx[1][3] += y;
    mtx[2][3] += z;

    fn_8030DFE8(lbl_8053AB10->unk_0x24, 0);
    fn_8030DD20(lbl_8053AB10->unk_0x24, mtx);

    fn_8005AD7C();
    fn_8005A464(9, 1);
    fn_8005ADB4(0, 9, 1, 4, 0);
    fn_8005D404(4, 1, 0, 0, 3, 2, 2);
    fn_8005D3C8(1);
    fn_8005B93C(0);
    fn_8005EBC4(1, *color);
    fn_8005EF80(0, 0xFF, 0xFF, 4);
    fn_8005EA6C(0, 0xF, 2, 0xA, 0xF);
    fn_8005EAB0(0, 7, 7, 7, 1);
    fn_8005EAF4(0, 0, 0, 0, 1, 0);
    fn_8005EB5C(0, 0, 0, 0, 1, 0);
    fn_8005EDE8(0, 0, 0);
    fn_8005E8DC(0);
    fn_8005F11C(1);
    fn_8005E8B8(0);
    fn_8005F48C(1, 4, 5, 0xF);
    fn_8005F538(1, 3, 1);
    fn_8005F56C(0);
    fn_8005EEB0(4, 0, 0, 7, 0);
    fn_8005F4E0(1);
    fn_8005F50C(0);
    fn_8005C46C(2);
    fn_8005FB40(2);
}
