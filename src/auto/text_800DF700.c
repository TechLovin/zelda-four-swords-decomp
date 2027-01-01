/* Functions from 0x800DF700 to 0x800E2998, found by decomp-toolkit. */
#include "common.h"
extern u8 lbl_8049BD4C[]; /* JSUInputStream's vtable */;

typedef struct JSUIosBase {
    /* 0x00 */ void* vtbl;
    /* 0x04 */ u8 mState;
} JSUIosBase;
extern u8 lbl_8049BD74[];

typedef struct Handler {
    /* 0x00 */ void* vtable;
} Handler;
typedef struct HandlerTable {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 unk_0x04;
    /* 0x008 */ Handler* handlers[240];
} HandlerTable;


typedef struct UnkStruct_800DF9DC {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s16 unk_0x4;
    /* 0x06 */ s16 unk_0x6;
    /* 0x08 */ s32 unk_0x8;
    /* 0x0C */ s32 unk_0xC;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ s32 unk_0x18;
    /* 0x1C */ s16 unk_0x1C;
} UnkStruct_800DF9DC;

typedef struct UnkStruct_800DFA80 {
    /* 0x0 */ s16 unk_0x0;
    /* 0x2 */ s16 unk_0x2;
    /* 0x4 */ s32 unk_0x4;
} UnkStruct_800DFA80;

typedef struct UnkStruct_800DFA98 {
    /* 0x0 */ void* vtable;
    /* 0x4 */ s16 unk_0x4;
    /* 0x6 */ s16 unk_0x6;
    /* 0x8 */ s32 unk_0x8;
} UnkStruct_800DFA98;

#pragma cplusplus on
/* names inferred from J3D */
typedef struct J3DShapeMtx {
    /* 0x08 */ virtual ~J3DShapeMtx();
    /* 0x0C */ virtual u32 getType() const;
    /* 0x10 */ virtual u16 getUseMtxNum() const;
    /* 0x14 */ virtual u16 getUseMtxIndex(u16 idx) const;
    /* 0x18 */ virtual void load() const;
    /* 0x1C */ virtual void calcNBTScale(const struct Vec& scale, f32 (*nrmMtx)[3][3], f32 (*bumpMtx)[3][3]);

    /* 0x4 */ u16 mUseMtxIndex;
} J3DShapeMtx; /* size = 0x8 */

class J3DShapeMtxConcatView : public J3DShapeMtx {
public:
    /* 0x08 */ virtual ~J3DShapeMtxConcatView();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void loadNrmMtx(s32 slot, u16 index, f32 (*mtx)[4]) const;
}; /* size = 0x8 */

class J3DShapeMtxMultiConcatView : public J3DShapeMtxConcatView {
public:
    /* 0x8 */ u16 mUseMtxNum;
    /* 0xC */ u16* mUseMtxIndexTable;
}; /* size = 0x10 */
#pragma cplusplus reset

/* fn_800E2968 returns its type, 'SMML' */
typedef struct J3DShapeMtxMulti {
    /* 0x0 */ J3DShapeMtx base;
    /* 0x8 */ u16 mUseMtxNum;
    /* 0xC */ u16* mUseMtxIndexTable;
} J3DShapeMtxMulti;

#pragma cplusplus on
typedef struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} GXColor;

struct J3DGXColor : public GXColor {
    J3DGXColor() {}
    J3DGXColor(GXColor color) : GXColor(color) {}
};

typedef struct J3DTexCoordInfo {
    /* 0x0 */ u8 mTexGenType;
    /* 0x1 */ u8 mTexGenSrc;
    /* 0x2 */ u8 mTexGenMtx;
    /* 0x3 */ u8 unk_0x3;
} J3DTexCoordInfo; /* size = 0x4 */

typedef struct J3DTexCoord : public J3DTexCoordInfo {
    J3DTexCoord() {}
    J3DTexCoord(const J3DTexCoordInfo& info) : J3DTexCoordInfo(info) { mTexMtxReg = mTexGenMtx; }

    /* 0x4 */ u16 mTexMtxReg;
} J3DTexCoord; /* size = 0x6 */

typedef struct GXColorS10 {
    /* 0x0 */ s16 r;
    /* 0x2 */ s16 g;
    /* 0x4 */ s16 b;
    /* 0x6 */ s16 a;
} GXColorS10;

struct J3DGXColorS10 : public GXColorS10 {
    J3DGXColorS10() {}
    J3DGXColorS10(GXColorS10 color) : GXColorS10(color) {}
};

typedef struct J3DTevOrderInfo {
    /* 0x0 */ u8 mTexCoord;
    /* 0x1 */ u8 mTexMap;
    /* 0x2 */ u8 mColorChan;
    /* 0x3 */ u8 unk_0x3;
} J3DTevOrderInfo; /* size = 0x4 */

typedef struct J3DTevOrder : public J3DTevOrderInfo {
    J3DTevOrder() {}
    J3DTevOrder(const J3DTevOrderInfo& info) : J3DTevOrderInfo(info) {}
} J3DTevOrder; /* size = 0x4 */
#pragma cplusplus reset

extern const J3DTevOrderInfo lbl_8053BBB4; /* j3dDefaultTevOrderInfo */

extern const J3DTexCoordInfo lbl_80463450[8]; /* j3dDefaultTexCoordInfo */

#pragma cplusplus on
typedef struct J3DTevSwapModeTableInfo {
    /* 0x0 */ u8 mR;
    /* 0x1 */ u8 mG;
    /* 0x2 */ u8 mB;
    /* 0x3 */ u8 mA;
} J3DTevSwapModeTableInfo; /* size = 0x4 */

typedef struct J3DTevSwapModeTable {
    J3DTevSwapModeTable() {}
    J3DTevSwapModeTable(const J3DTevSwapModeTableInfo& info) {
        mIdx = (info.mR << 6) + (info.mG << 4) + (info.mB << 2) + info.mA;
    }

    /* 0x0 */ u8 mIdx;
} J3DTevSwapModeTable; /* size = 0x1 */
#pragma cplusplus reset

extern const J3DTevSwapModeTableInfo lbl_8053BBD0; /* j3dDefaultTevSwapModeTable */

#pragma cplusplus on
typedef struct J3DTexMtxInfo {
    /* 0x00 */ u8 mProjection;
    /* 0x01 */ u8 mInfo;
    /* 0x04 */ f32 mCenter[3];
    /* 0x10 */ f32 mScale[2];
    /* 0x18 */ s16 mRotation;
    /* 0x1C */ f32 mTranslation[2];
    /* 0x24 */ f32 mEffectMtx[4][4];
} J3DTexMtxInfo; /* size = 0x64 */
#pragma cplusplus reset

void* fn_80084370(u32 size);                                    /* operator new */
void fn_800E4870(J3DTexMtxInfo* dst, const J3DTexMtxInfo* src); /* J3DTexMtxInfo::operator= */

#pragma cplusplus on
typedef struct J3DTexMtx : public J3DTexMtxInfo {
    J3DTexMtx(const J3DTexMtxInfo& info) { fn_800E4870(this, &info); }

    void* operator new(u32 size) { return fn_80084370(size); }

    /* 0x64 */ f32 mMtx[3][4];
} J3DTexMtx; /* size = 0x94 */
#pragma cplusplus reset

typedef struct J3DTevStageInfo {
    /* 0x00 */ u8 unk_0x00[0x14]; /* the fields are in text_800C2710.c */
} J3DTevStageInfo; /* size = 0x14 */

typedef struct J3DTevStage J3DTevStage;

J3DTevStage* fn_800BE3F0(J3DTevStage* self);                              /* J3DTevStage::J3DTevStage() */
J3DTevStage* fn_800CB4C0(J3DTevStage* self, const J3DTevStageInfo* info); /* J3DTevStage::J3DTevStage(info) */

/* The older material format's version of J3DMaterialInitData */
typedef struct J3DMaterialInitData_v21 {
    /* 0x000 */ u8 mMaterialMode;
    /* 0x001 */ u8 mCullModeIdx;
    /* 0x002 */ u8 mColorChanNumIdx;
    /* 0x003 */ u8 mTexGenNumIdx;
    /* 0x004 */ u8 mTevStageNumIdx;
    /* 0x005 */ u8 mZCompLocIdx;
    /* 0x006 */ u8 mZModeIdx;
    /* 0x007 */ u8 mDitherIdx;
    /* 0x008 */ u16 mMatColorIdx[2];
    /* 0x00C */ u16 mColorChanIdx[4];
    /* 0x014 */ u16 mTexCoordIdx[8];
    /* 0x024 */ u8 unk_0x24[0x10];
    /* 0x034 */ u16 mTexMtxIdx[8];
    /* 0x044 */ u8 unk_0x44[0x2C];
    /* 0x070 */ u16 mTexNoIdx[8];
    /* 0x080 */ u16 mTevKColorIdx[4];
    /* 0x088 */ u8 unk_0x88[0x20];
    /* 0x0A8 */ u16 mTevOrderIdx[16];
    /* 0x0C8 */ u16 mTevColorIdx[4];
    /* 0x0D0 */ u16 mTevStageIdx[16];
    /* 0x0F0 */ u8 unk_0xF0[0x20];
    /* 0x110 */ u16 mTevSwapModeTableIdx[4];
    /* 0x118 */ u8 unk_0x118[0x18];
    /* 0x130 */ u16 mFogIdx;
    /* 0x132 */ u16 mAlphaCompIdx;
    /* 0x134 */ u16 mBlendIdx;
    /* 0x136 */ u16 mNBTScaleIdx;
} J3DMaterialInitData_v21; /* size = 0x138 */

typedef struct J3DZModeInfo {
    /* 0x0 */ u8 mCompareEnable;
    /* 0x1 */ u8 mFunc;
    /* 0x2 */ u8 mUpdateEnable;
    /* 0x3 */ u8 unk_0x3;
} J3DZModeInfo; /* size = 0x4 */

extern const u16 lbl_8053BBE4; /* j3dDefaultZModeID */

static inline u16 calcZModeID(s32 compareEnable, s32 func, s32 updateEnable) {
    return func * 2 + compareEnable * 0x10 + updateEnable;
}

#pragma cplusplus on
typedef struct J3DZMode {
    J3DZMode() : mZModeID(lbl_8053BBE4) {}
    J3DZMode(const J3DZModeInfo& info) {
        mZModeID = calcZModeID(info.mCompareEnable, info.mFunc, info.mUpdateEnable);
    }

    /* 0x0 */ u16 mZModeID;
} J3DZMode;

typedef struct Vec {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec;

typedef struct J3DNBTScaleInfo {
    /* 0x0 */ u8 mbHasScale;
    /* 0x4 */ Vec mScale;

    J3DNBTScaleInfo& operator=(const J3DNBTScaleInfo& info) {
        mbHasScale = info.mbHasScale;
        mScale.x = info.mScale.x;
        mScale.y = info.mScale.y;
        mScale.z = info.mScale.z;
        return *this;
    }
} J3DNBTScaleInfo; /* size = 0x10 */

typedef struct J3DNBTScale : public J3DNBTScaleInfo {
    J3DNBTScale() {}
    J3DNBTScale(const J3DNBTScaleInfo& info) {
        J3DNBTScaleInfo::operator=(info);
    }
} J3DNBTScale; /* size = 0x10 */
#pragma cplusplus reset

extern const J3DNBTScaleInfo lbl_8046353C; /* j3dDefaultNBTScaleInfo */

static inline u16 calcAlphaCmpID(s32 comp0, s32 op, s32 comp1) {
    return (comp0 << 5) + (op << 3) + comp1;
}

#pragma cplusplus on
typedef struct J3DAlphaCompInfo {
    /* 0x0 */ u8 mComp0;
    /* 0x1 */ u8 mRef0;
    /* 0x2 */ u8 mOp;
    /* 0x3 */ u8 mComp1;
    /* 0x4 */ u8 mRef1;
    /* 0x5 */ u8 unk_0x5[3];
} J3DAlphaCompInfo; /* size = 0x8 */

typedef struct J3DAlphaComp {
    J3DAlphaComp() : mID(0xFFFF), mRef0(0), mRef1(0) {}
    J3DAlphaComp(const J3DAlphaCompInfo& info) {
        mID = calcAlphaCmpID(info.mComp0, info.mOp, info.mComp1);
        mRef0 = info.mRef0;
        mRef1 = info.mRef1;
    }

    /* 0x0 */ u16 mID;
    /* 0x2 */ u8 mRef0;
    /* 0x3 */ u8 mRef1;
} J3DAlphaComp; /* size = 0x4 */

typedef struct J3DBlendInfo {
    /* 0x0 */ u8 mType;
    /* 0x1 */ u8 mSrcFactor;
    /* 0x2 */ u8 mDstFactor;
    /* 0x3 */ u8 mOp;
} J3DBlendInfo; /* size = 0x4 */

typedef struct J3DBlend : public J3DBlendInfo {
    J3DBlend() {}
    J3DBlend(const J3DBlendInfo& info) : J3DBlendInfo(info) {}
} J3DBlend; /* size = 0x4 */
#pragma cplusplus reset

extern const J3DBlendInfo lbl_8053BBD4; /* j3dDefaultBlendInfo */

#pragma cplusplus on
struct J3DFogInfo;
extern "C" void fn_800E4910(J3DFogInfo* dst, const J3DFogInfo* src); /* J3DFogInfo::operator= */

typedef struct J3DFogInfo {
    /* 0x00 */ u8 mType;
    /* 0x01 */ u8 mAdjEnable;
    /* 0x02 */ u16 mCenter;
    /* 0x04 */ f32 mStartZ;
    /* 0x08 */ f32 mEndZ;
    /* 0x0C */ f32 mNearZ;
    /* 0x10 */ f32 mFarZ;
    /* 0x14 */ GXColor mColor;
    /* 0x18 */ u16 mFogAdjTable[10];

    void operator=(const J3DFogInfo& info) { fn_800E4910(this, &info); }
} J3DFogInfo; /* size = 0x2C */
#pragma cplusplus reset

extern const J3DFogInfo lbl_80463510; /* j3dDefaultFogInfo */

#pragma cplusplus on
typedef struct J3DFog {
    J3DFog() { mInfo = lbl_80463510; }
    ~J3DFog() {}

    void setFogInfo(J3DFogInfo info) { mInfo = info; }

    /* 0x00 */ J3DFogInfo mInfo;
} J3DFog; /* size = 0x2C */
#pragma cplusplus reset

typedef struct J3DColorChanInfo {
    /* 0x0 */ u8 mEnable;
    /* 0x1 */ u8 mMatSrc;
    /* 0x2 */ u8 mLightMask;
    /* 0x3 */ u8 mDiffuseFn;
    /* 0x4 */ u8 mAttnFn;
    /* 0x5 */ u8 mAmbSrc;
    /* 0x6 */ u8 pad[2];
} J3DColorChanInfo; /* size = 0x8 */

extern const J3DColorChanInfo lbl_8053BBD8; /* j3dDefaultColorChanInfo */

#pragma cplusplus on
static inline u32 calcColorChanID(u16 enable, u8 matSrc, u32 lightMask, u8 diffuseFn, u32 attnFn, u8 ambSrc) {
    u32 reg = 0;
    reg = (reg & ~0x0002) | (enable << 1);
    reg = (reg & ~0x0001) | matSrc;
    reg = (reg & ~0x0040) | (ambSrc << 6);
    reg = (reg & ~0x0004) | (bool(lightMask & 0x01) << 2);
    reg = (reg & ~0x0008) | (bool(lightMask & 0x02) << 3);
    reg = (reg & ~0x0010) | (bool(lightMask & 0x04) << 4);
    reg = (reg & ~0x0020) | (bool(lightMask & 0x08) << 5);
    reg = (reg & ~0x0800) | (bool(lightMask & 0x10) << 11);
    reg = (reg & ~0x1000) | (bool(lightMask & 0x20) << 12);
    reg = (reg & ~0x2000) | (bool(lightMask & 0x40) << 13);
    reg = (reg & ~0x4000) | (bool(lightMask & 0x80) << 14);
    reg = (reg & ~0x0180) | ((attnFn == 0 ? 0 : diffuseFn) << 7);
    reg = (reg & ~0x0200) | ((attnFn != 2) << 9);
    reg = (reg & ~0x0400) | ((attnFn != 0) << 10);
    return reg;
}

typedef struct J3DColorChan {
    J3DColorChan() { setColorChanInfo(lbl_8053BBD8); }
    J3DColorChan(const J3DColorChanInfo& info) {
        mColorChanID = calcColorChanID(info.mEnable, info.mMatSrc, info.mLightMask, info.mDiffuseFn, info.mAttnFn,
                                       info.mAmbSrc == 0xFF ? 0 : info.mAmbSrc);
    }

    void setColorChanInfo(const J3DColorChanInfo& info) {
        /* the original compares the u8 with 0xFFFF here, which is never true */
        mColorChanID = calcColorChanID(info.mEnable, info.mMatSrc, info.mLightMask, info.mDiffuseFn, info.mAttnFn,
                                       info.mAmbSrc == 0xFFFF ? 0 : info.mAmbSrc);
    }

    /* 0x0 */ u16 mColorChanID;
} J3DColorChan; /* size = 0x2 */
#pragma cplusplus reset

typedef struct J3DMaterialFactory_v21 {
    /* 0x00 */ u16 mMaterialNum;
    /* 0x04 */ J3DMaterialInitData_v21* mpMaterialInitData;
    /* 0x08 */ u16* mpMaterialID;
    /* 0x0C */ GXColor* mpMatColor;
    /* 0x10 */ u8* mpColorChanNum;
    /* 0x14 */ J3DColorChanInfo* mpColorChanInfo;
    /* 0x18 */ u8* mpTexGenNum;
    /* 0x1C */ J3DTexCoordInfo* mpTexCoordInfo;
    /* 0x20 */ void* unk_0x20;
    /* 0x24 */ struct J3DTexMtxInfo* mpTexMtxInfo;
    /* 0x28 */ void* unk_0x28;
    /* 0x2C */ u16* mpTexNo;
    /* 0x30 */ u32* mpCullMode;
    /* 0x34 */ J3DTevOrderInfo* mpTevOrderInfo;
    /* 0x38 */ GXColorS10* mpTevColor;
    /* 0x3C */ GXColor* mpTevKColor;
    /* 0x40 */ u8* mpTevStageNum;
    /* 0x44 */ struct J3DTevStageInfo* mpTevStageInfo;
    /* 0x48 */ void* unk_0x48;
    /* 0x4C */ struct J3DTevSwapModeTableInfo* mpTevSwapModeTableInfo;
    /* 0x50 */ J3DFogInfo* mpFogInfo;
    /* 0x54 */ J3DAlphaCompInfo* mpAlphaCompInfo;
    /* 0x58 */ J3DBlendInfo* mpBlendInfo;
    /* 0x5C */ J3DZModeInfo* mpZModeInfo;
    /* 0x60 */ u8* mpZCompLoc;
    /* 0x64 */ u8* mpDither;
    /* 0x68 */ J3DNBTScaleInfo* mpNBTScaleInfo;
} J3DMaterialFactory_v21;

/* The older material format's 'MAT2' block: offsets from its start, 0 when there's no data */
typedef struct J3DMaterialBlock_v21 {
    /* 0x00 */ u32 mType;
    /* 0x04 */ u32 mSize;
    /* 0x08 */ u16 mMaterialNum;
    /* 0x0C */ u32 mMaterialInitDataOffset;
    /* 0x10 */ u32 mMaterialIDOffset;
    /* 0x14 */ u32 mNameTableOffset;
    /* 0x18 */ u32 mCullModeOffset;
    /* 0x1C */ u32 mMatColorOffset;
    /* 0x20 */ u32 mColorChanNumOffset;
    /* 0x24 */ u32 mColorChanInfoOffset;
    /* 0x28 */ u32 mTexGenNumOffset;
    /* 0x2C */ u32 mTexCoordInfoOffset;
    /* 0x30 */ u32 unk_0x30;
    /* 0x34 */ u32 mTexMtxInfoOffset;
    /* 0x38 */ u32 unk_0x38;
    /* 0x3C */ u32 mTexNoOffset;
    /* 0x40 */ u32 mTevOrderInfoOffset;
    /* 0x44 */ u32 mTevColorOffset;
    /* 0x48 */ u32 mTevKColorOffset;
    /* 0x4C */ u32 mTevStageNumOffset;
    /* 0x50 */ u32 mTevStageInfoOffset;
    /* 0x54 */ u32 unk_0x54;
    /* 0x58 */ u32 mTevSwapModeTableInfoOffset;
    /* 0x5C */ u32 mFogInfoOffset;
    /* 0x60 */ u32 mAlphaCompInfoOffset;
    /* 0x64 */ u32 mBlendInfoOffset;
    /* 0x68 */ u32 mZModeInfoOffset;
    /* 0x6C */ u32 mZCompLocOffset;
    /* 0x70 */ u32 mDitherOffset;
    /* 0x74 */ u32 mNBTScaleInfoOffset;
} J3DMaterialBlock_v21; /* size = 0x78 */

/* JSUConvertOffsetToPtr instances: NULL when the offset is 0 */
u8* fn_800A64CC(const void* base, u32 offset);
u16* fn_800A64FC(const void* base, u32 offset);
GXColorS10* fn_800B187C(const void* base, u32 offset);
GXColor* fn_800B18F4(const void* base, u32 offset);
u32* fn_800B190C(const void* base, u32 offset);
J3DNBTScaleInfo* fn_800CBF08(const void* base, u32 offset);
J3DZModeInfo* fn_800CBF20(const void* base, u32 offset);
J3DBlendInfo* fn_800CBF38(const void* base, u32 offset);
J3DAlphaCompInfo* fn_800CBF50(const void* base, u32 offset);
J3DFogInfo* fn_800CBF68(const void* base, u32 offset);
J3DTevSwapModeTableInfo* fn_800CBF80(const void* base, u32 offset);
void* fn_800CBF98(const void* base, u32 offset);
J3DTevStageInfo* fn_800CBFB0(const void* base, u32 offset);
J3DTevOrderInfo* fn_800CBFC8(const void* base, u32 offset);
J3DTexMtxInfo* fn_800CBFE0(const void* base, u32 offset);
void* fn_800CBFF8(const void* base, u32 offset);
J3DTexCoordInfo* fn_800CC010(const void* base, u32 offset);
J3DColorChanInfo* fn_800CC040(const void* base, u32 offset);
u8* fn_800E1300(u8* base, u32 offset);

/* the GX write gather pipe */
typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
    f32 f32;
} PPCWGPipe;

#define GXWGFifo (*(volatile PPCWGPipe*)0xCC008000)

#define GX_LOAD_INDX_A 0x20
#define GX_LOAD_INDX_B 0x28

static inline void J3DFifoLoadIndx(u8 cmd, u16 index, u16 addr) {
    GXWGFifo.u8 = cmd;
    GXWGFifo.u16 = index;
    GXWGFifo.u16 = addr;
}

typedef struct J3DShapePacket {
    /* 0x00 */ u8 unk_0x00[0x30];
    /* 0x30 */ f32 (*mpBaseMtxPtr)[3][4];
} J3DShapePacket; /* only the start is known */

typedef struct J3DSys {
    /* 0x00 */ f32 mViewMtx[3][4];
    /* 0x30 */ u8 unk_0x30[0x4];
    /* 0x34 */ u32 mFlags;
    /* 0x38 */ struct J3DModel* mModel;
    /* 0x3C */ void* mMatPacket;
    /* 0x40 */ J3DShapePacket* mShapePacket;
    /* 0x44 */ u8 unk_0x44[0x14];
    /* 0x58 */ void* mTexture;
    /* 0x5C */ u8 unk_0x5C[0xA8];
    /* 0x104 */ f32 (*mModelDrawMtx)[3][4];
    /* 0x108 */ u8 unk_0x108[0x10];
    /* 0x118 */ struct Vec* mNBTScale;
} J3DSys; /* the rest isn't known yet */

#pragma cplusplus on
/* The base class, for its virtual functions, as in text_800C2710.c */
struct J3DTexGenBlock {
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void diff(u32 flags);
    /* 0x28 */ virtual void diffTexMtx();
    /* 0x2C */ virtual void diffTexGen();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual u32 getTexGenNum();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual J3DTexCoord* getTexCoord(u32 idx);
    /* 0x4C */ virtual void setTexMtx(u32 idx, J3DTexMtx* texMtx);
    /* 0x50 */ virtual J3DTexMtx* getTexMtx(u32 idx);
};
#pragma cplusplus reset

extern struct J3DTexGenBlock* lbl_8053AA20; /* J3DDifferedTexMtx::sTexGenBlock */

void fn_800468F8(const f32 (*a)[4], const f32 (*b)[4], f32 (*ab)[4]); /* PSMTXConcat */
void fn_800E149C(const f32 (*mtx)[4]);                               /* J3DDifferedTexMtx::loadExecute */

extern J3DSys lbl_80536C50;  /* j3dSys */
extern u16 lbl_80539B14[10]; /* J3DShapeMtx::sMtxLoadCache */

void fn_800BA658(J3DSys* self, s32 slot, u16 index);
void fn_800BA67C(J3DSys* self, s32 slot, u16 index);
void fn_800D3168(f32 (*mtx)[4], u32 id);
void fn_800D31E8(f32 (*mtx)[4], u32 id);

extern u8 lbl_8049AA28[];
extern u8 lbl_8049BAB0[];

typedef struct J3DDrawMtxData {
    /* 0x0 */ u16 mEntryNum;
    /* 0x4 */ u8* mDrawMtxFlag;
    /* 0x8 */ u16* mDrawMtxIndex;
} J3DDrawMtxData; /* size = 0xC */

typedef struct J3DJointTree {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[0x28];
    /* 0x2C */ f32 (*mInvJointMtx)[3][4];
    /* 0x30 */ u16* mWEvlpImportantMtxIdx; /* name inferred from J3D */
    /* 0x34 */ J3DDrawMtxData mDrawMtxData;
    /* 0x40 */ u8 unk_0x40[0x8];
} J3DJointTree; /* size = 0x48 */

typedef struct GDLObj {
    /* 0x0 */ u8* start;
    /* 0x4 */ u32 length;
    /* 0x8 */ u8* ptr;
    /* 0xC */ u8* top;
} GDLObj; /* size = 0x10 */

typedef struct J3DDisplayListObj {
    /* 0x0 */ void* mpDisplayList[2];
    /* 0x8 */ u32 mSize;
    /* 0xC */ u32 mMaxSize;
} J3DDisplayListObj; /* size = 0x10 */

/* The base class, for its virtual functions */
#pragma cplusplus on
class J3DTevBlock {
public:
    /* 0x08 */ virtual void reset(J3DTevBlock* block);
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void patchTexNo();
    /* 0x30 */ virtual void patchTevReg();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void indexToPtr();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual s32 countDLSize();
};

typedef struct J3DMaterial {
    J3DTexCoord* getTexCoord(u32 idx) { return mTexGenBlock->getTexCoord(idx); }
    J3DTexMtx* getTexMtx(u32 idx) { return mTexGenBlock->getTexMtx(idx); }
    void setTexMtx(u32 idx, J3DTexMtx* texMtx) { mTexGenBlock->setTexMtx(idx, texMtx); }

    /* values from 0xC0000000 up aren't pointers */
    struct J3DMaterialAnm* getMaterialAnm() const {
        if ((u32)mMaterialAnm < 0xC0000000) {
            return mMaterialAnm;
        } else {
            return 0;
        }
    }

    /* 0x00 */ u8 unk_0x00[0x28];
    /* 0x28 */ J3DTexGenBlock* mTexGenBlock;
    /* 0x2C */ J3DTevBlock* mTevBlock;
    /* 0x30 */ u8 unk_0x30[0xC];
    /* 0x3C */ struct J3DMaterialAnm* mMaterialAnm;
    /* 0x40 */ u8 unk_0x40[0x8];
    /* 0x48 */ J3DDisplayListObj* mSharedDLObj;
} J3DMaterial; /* size = 0x4C */

/* An animation of one of a material's values, as in text_800C2710.c */
typedef struct J3DMaterialValueAnm {
    J3DMaterialValueAnm(u16 index, const void* data) : mAnmIndex(index), mAnmFlag(1), mAnmData(data) {}

    /* 0x0 */ u16 mAnmIndex;
    /* 0x2 */ u16 mAnmFlag;
    /* 0x4 */ const void* mAnmData;
} J3DMaterialValueAnm; /* size = 0x8 */
#pragma cplusplus reset

void fn_800C76CC(struct J3DMaterialAnm* self, s32 idx, const J3DMaterialValueAnm* anm); /* setTevColorAnm */
void fn_800C770C(struct J3DMaterialAnm* self, s32 idx, const J3DMaterialValueAnm* anm); /* setTevKColorAnm */

typedef struct J3DAnmKeyTableBase {
    /* 0x0 */ u16 mMaxFrame;
    /* 0x2 */ u16 mOffset;
    /* 0x4 */ u16 mType;
} J3DAnmKeyTableBase; /* size = 0x6 */

typedef struct J3DAnmTevRegKeyTable {
    /* 0x00 */ J3DAnmKeyTableBase mRTable;
    /* 0x06 */ J3DAnmKeyTableBase mGTable;
    /* 0x0C */ J3DAnmKeyTableBase mBTable;
    /* 0x12 */ J3DAnmKeyTableBase mATable;
    /* 0x18 */ u8 mColorId;
    /* 0x19 */ u8 pad_0x19[3];
} J3DAnmTevRegKeyTable; /* size = 0x1C */

typedef struct J3DAnmTevRegKey {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ u16 mCRegUpdateMaterialNum;
    /* 0x0E */ u16 mKRegUpdateMaterialNum;
    /* 0x10 */ u8 unk_0x10[0x10];
    /* 0x20 */ u16* mCRegUpdateMaterialID;
    /* 0x24 */ u8 unk_0x24[0x10];
    /* 0x34 */ u16* mKRegUpdateMaterialID;
    /* 0x38 */ u8 unk_0x38[0x10];
    /* 0x48 */ J3DAnmTevRegKeyTable* mAnmCRegKeyTable;
    /* 0x4C */ J3DAnmTevRegKeyTable* mAnmKRegKeyTable;
    /* 0x50 */ u8 unk_0x50[0x20];
} J3DAnmTevRegKey; /* size = 0x70, the other fields are in text_800C2710.c */

#pragma cplusplus on
typedef struct J3DAnmTextureSRTKey {
    u16 getUpdateMaterialNum() const { return mTrackNum / 3; }
    u16 getUpdateMaterialID(u16 idx) const { return mUpdateMaterialID[idx]; }
    u8 getUpdateTexMtxID(u16 idx) const { return mUpdateTexMtxID[idx]; }
    Vec& getSRTCenter(u16 idx) { return mSRTCenter[idx]; }
    u32 getTexMtxCalcType() const { return mTexMtxCalcType; }

    /* 0x00 */ u8 unk_0x00[0x14];
    /* 0x14 */ u16 mTrackNum; /* three per texture matrix */
    /* 0x16 */ u8 unk_0x16[0x12];
    /* 0x28 */ u8* mUpdateTexMtxID;
    /* 0x2C */ u16* mUpdateMaterialID;
    /* 0x30 */ u8 unk_0x30[0x10];
    /* 0x40 */ Vec* mSRTCenter;
    /* 0x44 */ u8 unk_0x44[0x34];
    /* 0x78 */ u32 mTexMtxCalcType;
} J3DAnmTextureSRTKey; /* size = 0x7C, the other fields are in text_800C2710.c */
#pragma cplusplus reset

extern const J3DTexMtxInfo lbl_80463470; /* j3dDefaultTexMtxInfo */

void fn_800C768C(struct J3DMaterialAnm* self, s32 idx, const J3DMaterialValueAnm* anm); /* setTexMtxAnm */

extern GDLObj* lbl_8053A760; /* __GDCurrentDL */

BOOL OSDisableInterrupts(void);
BOOL OSRestoreInterrupts(BOOL level);
s32 OSDisableScheduler(void);
s32 OSEnableScheduler(void);
void fn_80071098(GDLObj* dl, void* start, u32 length); /* GDInitGDLObj */

#pragma cplusplus on
typedef struct J3DMaterialTable {
    J3DMaterial* getMaterialNodePointer(u16 idx) const { return mMaterialNodePointer[idx]; }
    bool isLocked() const { return unk_0x1C == 1; }
    inline s32 createTexMtxForAnimator(J3DAnmTextureSRTKey* anm);

    /* 0x00 */ void* vtable;
    /* 0x04 */ u16 mMaterialNum;
    /* 0x06 */ u16 unk_0x06;
    /* 0x08 */ J3DMaterial** mMaterialNodePointer;
    /* 0x0C */ void* unk_0x0C;
    /* 0x10 */ void* unk_0x10;
    /* 0x14 */ void* mTexture;
    /* 0x18 */ void* mTextureName;
    /* 0x1C */ u16 unk_0x1C;
} J3DMaterialTable; /* size = 0x20 */
#pragma cplusplus reset

typedef struct J3DShapeTable {
    /* 0x0 */ void* vtable;
    /* 0x4 */ u16 mShapeNum;
    /* 0x8 */ struct J3DShape** mShapeNodePointer;
    /* 0xC */ void* mShapeName;
} J3DShapeTable; /* size = 0x10 */

typedef struct J3DVertexData {
    /* 0x00 */ u8 unk_0x00[0x5C]; /* the fields are in text_800BB618.c */
} J3DVertexData; /* size = 0x5C */

void fn_800BB618(J3DVertexData* self);         /* J3DVertexData::J3DVertexData */
J3DJointTree* fn_800E34CC(J3DJointTree* self); /* J3DJointTree::J3DJointTree */

typedef struct J3DModelData {
    /* 0x00 */ void* vtable;
    /* 0x04 */ const void* unk_0x04;
    /* 0x08 */ u32 mFlags;
    /* 0x0C */ u16 mbHasBumpArray;
    /* 0x0E */ u16 mbHasBillboard;
    /* 0x10 */ J3DJointTree mJointTree;
    /* 0x58 */ J3DMaterialTable mMaterialTable;
    /* 0x78 */ J3DShapeTable mShapeTable;
    /* 0x88 */ J3DVertexData mVertexData;
} J3DModelData; /* size = 0xE4 */

typedef struct J3DMtxBuffer {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ f32 (*mpWeightEvlpMtx)[3][4];
    /* 0x14 */ u8 unk_0x14[0x20];
    /* 0x34 */ f32 (*mpUserAnmMtx)[3][4];
} J3DMtxBuffer; /* the rest isn't known yet */

typedef struct J3DModel {
    /* 0x00 */ void* vtable;
    /* 0x04 */ J3DModelData* mModelData;
    /* 0x08 */ u8 unk_0x08[0x7C];
    /* 0x84 */ J3DMtxBuffer* mMtxBuffer;
} J3DModel; /* the rest isn't known yet */

#define GX_POS_MTX_ARRAY 0x15

void fn_8005B620(s32 attr, const void* base, u8 stride); /* GXSetArray */

static inline void J3DSys_setModelDrawMtx(J3DSys* self, f32 (*mtx)[3][4]) {
    self->mModelDrawMtx = mtx;
    fn_8005B620(GX_POS_MTX_ARRAY, self->mModelDrawMtx, sizeof(*mtx));
}

#pragma cplusplus on
typedef void (J3DShapeMtx::*J3DShapeMtxLoadFunc)(s32 slot, u16 index) const;
typedef void (J3DShapeMtxConcatView::*J3DShapeMtxConcatViewLoadFunc)(s32 slot, u16 index) const;
#pragma cplusplus reset

extern J3DShapeMtxLoadFunc lbl_8049BAF0[4];           /* J3DShapeMtx::sMtxLoadPipeline */
extern J3DShapeMtxConcatViewLoadFunc lbl_8049BB50[4]; /* J3DShapeMtxConcatView::sMtxLoadPipeline */
extern J3DShapeMtxConcatViewLoadFunc lbl_8049BBB0[4]; /* J3DShapeMtxConcatView::sMtxLoadLODPipeline */
extern u8 lbl_8053AA11;                               /* J3DShapeMtx::sLODFlag */
extern u32 lbl_8053AA08;                              /* J3DShapeMtx::sCurrentPipeline */
extern f32 (*lbl_8053AA18[2])[3][4];                  /* J3DShapeMtxConcatView::sMtxPtrTbl */
extern u32 lbl_8053AA14;                              /* J3DShapeMtx::sTexMtxLoadType */

#define GX_TEXMTX0 30

void fn_800D32C0(f32 (*mtx)[4], u32 id);

void fn_800BBF48(f32 (*mtx)[3], const Vec* scale); /* J3DScaleNrmMtx33 */
void fn_800BBEE4(f32 (*mtx)[4], const Vec* scale); /* J3DScaleNrmMtx */
void fn_800BB7E8(f32 (*mtx)[4]);                   /* J3DCalcBBoardMtx */

static inline f32 (*J3DSys_getModelDrawMtx(J3DSys* self, u16 index))[4] {
    return self->mModelDrawMtx[index];
}

static inline f32 (*J3DModelData_getInvJointMtx(J3DModelData* self, s32 index))[4] {
    return self->mJointTree.mInvJointMtx[index];
}

extern u8* lbl_8053AA0C; /* J3DShapeMtx::sMtxScaleFlag? 1: uniform scale, no inverse transpose needed */
extern u8 lbl_8053AA10;  /* J3DShapeMtx::sNBTFlag */

void fn_800BBA14(const f32 (*src)[4], f32 (*dst)[3]); /* J3DPSCalcInverseTranspose */
void fn_800D3254(f32 (*mtx)[3], u32 id);
void fn_800D3358(f32 (*mtx)[3], u32 id);

/* The rotation part of a 3x4 matrix */
static inline void Mtx34_copyTo33(const f32 (*src)[4], f32 (*dst)[3]) {
    __vec2x32float__ row0 = *(const __vec2x32float__*)src[0];
    f32 z0 = src[0][2];
    __vec2x32float__ row1 = *(const __vec2x32float__*)src[1];
    f32 z1 = src[1][2];
    __vec2x32float__ row2 = *(const __vec2x32float__*)src[2];
    f32 z2 = src[2][2];

    *(__vec2x32float__*)dst[0] = row0;
    dst[0][2] = z0;
    *(__vec2x32float__*)dst[1] = row1;
    dst[1][2] = z1;
    *(__vec2x32float__*)dst[2] = row2;
    dst[2][2] = z2;
}

static inline u8 J3DModelData_getDrawMtxFlag(const J3DModelData* self, u16 index) {
    return self->mJointTree.mDrawMtxData.mDrawMtxFlag[index];
}

static inline u16 J3DModelData_getDrawMtxIndex(const J3DModelData* self, u16 index) {
    return self->mJointTree.mDrawMtxData.mDrawMtxIndex[index];
}

/* J3DPSMtx33Copy */
static inline void Mtx33_copy(const f32 (*src)[3], f32 (*dst)[3]) {
    const __vec2x32float__* from = (const __vec2x32float__*)src;
    __vec2x32float__* to = (__vec2x32float__*)dst;
    __vec2x32float__ a = from[0];
    __vec2x32float__ b = from[1];
    __vec2x32float__ c = from[2];
    __vec2x32float__ d = from[3];
    f32 last = src[2][2];

    to[0] = a;
    to[1] = b;
    to[2] = c;
    to[3] = d;
    dst[2][2] = last;
}

extern u8 lbl_8049BAA4[]; /* J3DModelData's vtable */
extern u8 lbl_8049BDE4[]; /* J3DJointTree's vtable */

void* fn_800BB7AC(void* self, s16 shouldDelete); /* J3DDrawMtxData::~J3DDrawMtxData */
void* fn_800DFA38(void* self, s16 flag);

extern u8 lbl_8049BA98[]; /* J3DShapeTable's vtable */
void dtor_80084580(void* ptr);
void fn_800DFA04(J3DMaterialTable* self);

/* J3DShapeTable::J3DShapeTable */
static inline void J3DShapeTable_ct(J3DShapeTable* self) {
    self->vtable = lbl_8049BA98;
    self->mShapeNum = 0;
    self->mShapeNodePointer = NULL;
    self->mShapeName = NULL;
}

void fn_800DF700(J3DModelData* self) {
    self->unk_0x04 = NULL;
    self->mFlags = 0;
    self->mbHasBumpArray = 0;
    self->mbHasBillboard = 0;
}

J3DModelData* fn_800DF718(J3DModelData* self) {
    self->vtable = lbl_8049BAA4;
    fn_800E34CC(&self->mJointTree);
    fn_800DFA04(&self->mMaterialTable);
    J3DShapeTable_ct(&self->mShapeTable);
    fn_800BB618(&self->mVertexData);
    fn_800DF700(self);
    return self;
}

void* fn_800DF798(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_8049BA98;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

J3DJointTree* fn_800DF7E0(J3DJointTree* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049BDE4;
        fn_800BB7AC(&self->mDrawMtxData, -1);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_800DF844(J3DModelData* self) {
    lbl_80536C50.mTexture = self->mMaterialTable.mTexture;

    static BOOL sInterruptFlag = OSDisableInterrupts();
    OSDisableScheduler();

    GDLObj dl;
    u16 materialNum = self->mMaterialTable.mMaterialNum;
    J3DMaterial* material;
    for (u16 i = 0; i < materialNum; i++) {
        material = self->mMaterialTable.mMaterialNodePointer[i];
        J3DDisplayListObj* dlObj = material->mSharedDLObj;
        fn_80071098(&dl, dlObj->mpDisplayList[0], dlObj->mSize);
        lbl_8053A760 = &dl;
        material->mTevBlock->indexToPtr();
    }
    lbl_8053A760 = 0;

    OSEnableScheduler();
    OSRestoreInterrupts(sInterruptFlag);
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

void fn_800DF908(J3DModelData* self) {
    if (self->mFlags & 0x20) {
        lbl_80536C50.mFlags |= 0x40000000;
    } else {
        lbl_80536C50.mFlags &= ~0x40000000;
    }
}

J3DModelData* fn_800DF944(J3DModelData* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049BAA4;
        if (&self->mShapeTable != NULL) {
            self->mShapeTable.vtable = lbl_8049BA98;
        }
        fn_800DFA38(&self->mMaterialTable, -1);
        if (&self->mJointTree != NULL) {
            self->mJointTree.vtable = lbl_8049BDE4;
            fn_800BB7AC(&self->mJointTree.mDrawMtxData, -1);
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

/* J3DMaterialTable::clear */
void fn_800DF9DC(J3DMaterialTable* self) {
    self->mMaterialNum = 0;
    self->unk_0x06 = 0;
    self->mMaterialNodePointer = NULL;
    self->unk_0x0C = NULL;
    self->unk_0x10 = NULL;
    self->mTexture = NULL;
    self->mTextureName = NULL;
    self->unk_0x1C = 0;
}

/* J3DMaterialTable::J3DMaterialTable */
void fn_800DFA04(J3DMaterialTable* self) {
    self->vtable = lbl_8049BAB0;
    self->mMaterialNum = 0;
    self->unk_0x06 = 0;
    self->mMaterialNodePointer = NULL;
    self->unk_0x0C = NULL;
    self->unk_0x10 = NULL;
    self->mTexture = NULL;
    self->mTextureName = NULL;
    self->unk_0x1C = 0;
}

void* fn_800DFA38(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_8049BAB0;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_800DFA80(UnkStruct_800DFA80* self) {
    self->unk_0x0 = 0;
    self->unk_0x2 = 1;
    self->unk_0x4 = 0;
}

void fn_800DFA98(UnkStruct_800DFA98* self) {
    self->vtable = lbl_8049AA28;
    self->unk_0x4 = 0;
    self->unk_0x6 = 1;
    self->unk_0x8 = 0;
}

void fn_800DFABC(UnkStruct_800DFA80* self) {
    self->unk_0x0 = 0;
    self->unk_0x2 = 1;
    self->unk_0x4 = 0;
}

void fn_800DFAD4(UnkStruct_800DFA80* self) {
    self->unk_0x0 = 0;
    self->unk_0x2 = 1;
    self->unk_0x4 = 0;
}

void fn_800DFAEC(UnkStruct_800DFA80* self) {
    self->unk_0x0 = 0;
    self->unk_0x2 = 1;
    self->unk_0x4 = 0;
}

#pragma cplusplus on
#pragma use_lmw_stmw on
inline s32 J3DMaterialTable::createTexMtxForAnimator(J3DAnmTextureSRTKey* anm) {
    u16 i;
    s32 result = 0;
    u16 updateNum = anm->getUpdateMaterialNum();

    if (isLocked()) {
        result = 2;
    } else {
        for (i = 0; i < updateNum; i++) {
            u16 materialID = anm->getUpdateMaterialID(i);
            if (materialID != 0xFFFF) {
                J3DMaterial* material = getMaterialNodePointer(materialID);
                u8 texMtxID = anm->getUpdateTexMtxID(i);
                if (material->getMaterialAnm() == 0) {
                    result = 1;
                } else if (texMtxID != 0xFF) {
                    if (material->getTexMtx(texMtxID) == 0) {
                        J3DTexMtx* texMtx = new J3DTexMtx(lbl_80463470);
                        result = 4;
                        material->setTexMtx(texMtxID, texMtx);
                    }
                }
            }
        }
    }
    return result;
}

/* J3DMaterialTable::entryTexMtxAnimator */
extern "C" s32 fn_800DFB04(J3DMaterialTable* self, J3DAnmTextureSRTKey* anm) {
    s32 createResult = 0;
    u16 updateNum = anm->getUpdateMaterialNum();

    if (self->isLocked()) {
        createResult = 2;
    } else {
        for (u16 i = 0; i < updateNum; i++) {
            u16 materialID = anm->getUpdateMaterialID(i);
            if (materialID != 0xFFFF) {
                J3DMaterial* material = self->getMaterialNodePointer(materialID);
                u8 texMtxID = anm->getUpdateTexMtxID(i);
                if (material->getMaterialAnm() == 0) {
                    createResult = 1;
                } else if (texMtxID != 0xFF) {
                    if (material->getTexMtx(texMtxID) == 0) {
                        J3DTexMtx* texMtx = new J3DTexMtx(lbl_80463470);
                        createResult = 4;
                        material->setTexMtx(texMtxID, texMtx);
                    }
                }
            }
        }
    }

    s32 result = createResult;
    if (result != 0) {
        return result;
    }
    if (self->isLocked()) {
        return 2;
    }

    for (u16 i = 0; i < updateNum; i++) {
        u16 materialID = anm->getUpdateMaterialID(i);
        if (materialID != 0xFFFF) {
            J3DMaterial* material = self->getMaterialNodePointer(materialID);
            J3DMaterialAnm* materialAnm = material->getMaterialAnm();
            u8 texMtxID = anm->getUpdateTexMtxID(i);
            if (materialAnm == 0) {
                result = 1;
            } else if (texMtxID != 0xFF) {
                if (material->getTexCoord(texMtxID) != 0) {
                    material->getTexCoord(texMtxID)->mTexGenMtx = texMtxID * 3 + GX_TEXMTX0;
                }
                J3DTexMtx* texMtx = material->getTexMtx(texMtxID);
                texMtx->mInfo = (texMtx->mInfo & 0x3F) | (anm->getTexMtxCalcType() << 7);
                texMtx->mCenter[0] = anm->getSRTCenter(i).x;
                texMtx->mCenter[1] = anm->getSRTCenter(i).y;
                texMtx->mCenter[2] = anm->getSRTCenter(i).z;
                J3DMaterialValueAnm texMtxAnm(i, anm);
                fn_800C768C(materialAnm, texMtxID, &texMtxAnm);
            }
        }
    }
    return result;
}

extern "C" s32 fn_800DFD94(J3DMaterialTable* self, J3DAnmTevRegKey* anm) {
    u16 cRegNum = anm->mCRegUpdateMaterialNum;
    u16 kRegNum = anm->mKRegUpdateMaterialNum;
    s32 result = 0;

    if (self->unk_0x1C == 1) {
        return 2;
    }

    for (u16 i = 0; i < cRegNum; i++) {
        u16 materialID = anm->mCRegUpdateMaterialID[i];
        if (materialID != 0xFFFF) {
            J3DMaterialAnm* materialAnm = self->mMaterialNodePointer[materialID]->getMaterialAnm();
            u8 colorId = anm->mAnmCRegKeyTable[i].mColorId;
            if (materialAnm == 0) {
                result = 1;
            } else {
                J3DMaterialValueAnm colorAnm(i, anm);
                fn_800C76CC(materialAnm, colorId, &colorAnm);
            }
        }
    }

    for (u16 i = 0; i < kRegNum; i++) {
        u16 materialID = anm->mKRegUpdateMaterialID[i];
        if (materialID != 0xFFFF) {
            J3DMaterialAnm* materialAnm = self->mMaterialNodePointer[materialID]->getMaterialAnm();
            u8 colorId = anm->mAnmKRegKeyTable[i].mColorId;
            if (materialAnm == 0) {
                result = 1;
            } else {
                J3DMaterialValueAnm colorAnm(i, anm);
                fn_800C770C(materialAnm, colorId, &colorAnm);
            }
        }
    }
    return result;
}

extern "C" J3DMaterialFactory_v21* fn_800DFEFC(J3DMaterialFactory_v21* __restrict self, const J3DMaterialBlock_v21* __restrict block) {
    self->mMaterialNum = block->mMaterialNum;
    self->mpMaterialInitData = (J3DMaterialInitData_v21*)fn_800E1300((u8*)block, block->mMaterialInitDataOffset);
    self->mpMaterialID = fn_800A64FC(block, block->mMaterialIDOffset);
    self->mpCullMode = fn_800B190C(block, block->mCullModeOffset);
    self->mpMatColor = fn_800B18F4(block, block->mMatColorOffset);
    self->mpColorChanNum = fn_800A64CC(block, block->mColorChanNumOffset);
    self->mpColorChanInfo = fn_800CC040(block, block->mColorChanInfoOffset);
    self->mpTexGenNum = fn_800A64CC(block, block->mTexGenNumOffset);
    self->mpTexCoordInfo = fn_800CC010(block, block->mTexCoordInfoOffset);
    self->unk_0x20 = fn_800CBFF8(block, block->unk_0x30);
    self->mpTexMtxInfo = fn_800CBFE0(block, block->mTexMtxInfoOffset);
    self->unk_0x28 = fn_800CBFE0(block, block->unk_0x38);
    self->mpTexNo = fn_800A64FC(block, block->mTexNoOffset);
    self->mpTevOrderInfo = fn_800CBFC8(block, block->mTevOrderInfoOffset);
    self->mpTevColor = fn_800B187C(block, block->mTevColorOffset);
    self->mpTevKColor = fn_800B18F4(block, block->mTevKColorOffset);
    self->mpTevStageNum = fn_800A64CC(block, block->mTevStageNumOffset);
    self->mpTevStageInfo = fn_800CBFB0(block, block->mTevStageInfoOffset);
    self->unk_0x48 = fn_800CBF98(block, block->unk_0x54);
    self->mpTevSwapModeTableInfo = fn_800CBF80(block, block->mTevSwapModeTableInfoOffset);
    self->mpFogInfo = fn_800CBF68(block, block->mFogInfoOffset);
    self->mpAlphaCompInfo = fn_800CBF50(block, block->mAlphaCompInfoOffset);
    self->mpBlendInfo = fn_800CBF38(block, block->mBlendInfoOffset);
    self->mpZModeInfo = fn_800CBF20(block, block->mZModeInfoOffset);
    self->mpZCompLoc = fn_800A64CC(block, block->mZCompLocOffset);
    self->mpDither = fn_800A64CC(block, block->mDitherOffset);
    self->mpNBTScaleInfo = fn_800CBF08(block, block->mNBTScaleInfoOffset);
    return self;
}

#pragma use_lmw_stmw reset
#pragma cplusplus reset

u16 fn_800E00DC(const J3DMaterialFactory_v21* self) {
    u16 i;

    for (i = 0; i < self->mMaterialNum; i++) {
    }
    return i;
}

#pragma cplusplus on
extern "C" J3DGXColor fn_800E0960(J3DMaterialFactory_v21* factory, s32 idx, s32 no) {
    J3DGXColor defaultColor((GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    J3DMaterialInitData_v21* initData = &factory->mpMaterialInitData[factory->mpMaterialID[idx]];

    if (initData->mMatColorIdx[no] != 0xFFFF) {
        return factory->mpMatColor[initData->mMatColorIdx[no]];
    }
    return defaultColor;
}

#pragma cplusplus on
extern "C" u8 fn_800E09B8(J3DMaterialFactory_v21* factory, s32 idx) {
    u16 materialID = factory->mpMaterialID[idx];
    J3DMaterialInitData_v21* initData = &factory->mpMaterialInitData[materialID];

    if (initData->mColorChanNumIdx != 0xFF) {
        return factory->mpColorChanNum[initData->mColorChanNumIdx];
    }
    return 0;
}

extern "C" J3DColorChan fn_800E09F0(J3DMaterialFactory_v21* factory, s32 idx, s32 no) {
    J3DMaterialInitData_v21* initData = &factory->mpMaterialInitData[factory->mpMaterialID[idx]];

    if (initData->mColorChanIdx[no] != 0xFFFF) {
        return J3DColorChan(factory->mpColorChanInfo[initData->mColorChanIdx[no]]);
    }
    return J3DColorChan();
}

#pragma cplusplus on
extern "C" u8 fn_800E0B84(J3DMaterialFactory_v21* factory, s32 idx) {
    u16 materialID = factory->mpMaterialID[idx];
    J3DMaterialInitData_v21* initData = &factory->mpMaterialInitData[materialID];

    if (initData->mTexGenNumIdx != 0xFF) {
        return factory->mpTexGenNum[initData->mTexGenNumIdx];
    }
    return 0;
}

#pragma cplusplus on
extern "C" J3DTexCoord fn_800E0BBC(J3DMaterialFactory_v21* factory, s32 idx, s32 no) {
    u16 materialID = factory->mpMaterialID[idx];
    J3DMaterialInitData_v21* initData = &factory->mpMaterialInitData[materialID];

    if (initData->mTexCoordIdx[no] != 0xFFFF) {
        return J3DTexCoord(factory->mpTexCoordInfo[initData->mTexCoordIdx[no]]);
    }
    return J3DTexCoord(lbl_80463450[0]);
}

#pragma cplusplus on
extern "C" J3DTexMtx* fn_800E0C1C(J3DMaterialFactory_v21* factory, s32 idx, s32 no) {
    J3DTexMtx* texMtx = 0;
    u16 materialID = factory->mpMaterialID[idx];
    J3DMaterialInitData_v21* initData = &factory->mpMaterialInitData[materialID];

    if (initData->mTexMtxIdx[no] != 0xFFFF) {
        texMtx = new J3DTexMtx(factory->mpTexMtxInfo[initData->mTexMtxIdx[no]]);
    }
    return texMtx;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" u8 fn_800E0CB4(J3DMaterialFactory_v21* factory, s32 idx) {
    u16 materialID = factory->mpMaterialID[idx];
    J3DMaterialInitData_v21* initData = &factory->mpMaterialInitData[materialID];

    if (initData->mCullModeIdx != 0xFF) {
        return factory->mpCullMode[initData->mCullModeIdx];
    }
    return 0xFF;
}
#pragma cplusplus on
extern "C" u16 fn_800E0CF4(J3DMaterialFactory_v21* factory, s32 idx, s32 no) {
    u16 materialID = factory->mpMaterialID[idx];
    J3DMaterialInitData_v21* initData = &factory->mpMaterialInitData[materialID];

    if (initData->mTexNoIdx[no] != 0xFFFF) {
        return factory->mpTexNo[initData->mTexNoIdx[no]];
    }
    return 0xFFFF;
}
#pragma cplusplus reset
extern "C" J3DTevOrder fn_800E0D3C(J3DMaterialFactory_v21* factory, s32 idx, s32 no) {
    u16 materialID = factory->mpMaterialID[idx];
    J3DMaterialInitData_v21* initData = &factory->mpMaterialInitData[materialID];

    if (initData->mTevOrderIdx[no] != 0xFFFF) {
        return factory->mpTevOrderInfo[initData->mTevOrderIdx[no]];
    }
    return lbl_8053BBB4;
}

#pragma cplusplus on
extern "C" J3DGXColorS10 fn_800E0D88(J3DMaterialFactory_v21* factory, s32 idx, s32 no) {
    GXColorS10 defaultColor = {0, 0, 0, 0};
    J3DMaterialInitData_v21* initData = &factory->mpMaterialInitData[factory->mpMaterialID[idx]];

    if (initData->mTevColorIdx[no] != 0xFFFF) {
        return factory->mpTevColor[initData->mTevColorIdx[no]];
    }
    return defaultColor;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" J3DGXColor fn_800E0DF8(J3DMaterialFactory_v21* factory, s32 idx, s32 no) {
    J3DGXColor defaultColor = (GXColor){0xFF, 0xFF, 0xFF, 0xFF};
    u16 materialID = factory->mpMaterialID[idx];
    J3DMaterialInitData_v21* initData = &factory->mpMaterialInitData[materialID];

    if (initData->mTevKColorIdx[no] != 0xFFFF) {
        return factory->mpTevKColor[initData->mTevKColorIdx[no]];
    }
    return defaultColor;
}
#pragma cplusplus reset

extern "C" u8 fn_800E0E50(J3DMaterialFactory_v21* factory, s32 idx) {
    u16 materialID = factory->mpMaterialID[idx];
    J3DMaterialInitData_v21* initData = &factory->mpMaterialInitData[materialID];

    if (initData->mTevStageNumIdx != 0xFF) {
        return factory->mpTevStageNum[initData->mTevStageNumIdx];
    }
    return 0xFF;
}

extern "C" void fn_800E0E88(J3DTevStage* stage, J3DMaterialFactory_v21* factory, s32 idx, s32 no) {
    J3DMaterialInitData_v21* initData = &factory->mpMaterialInitData[factory->mpMaterialID[idx]];

    if (initData->mTevStageIdx[no] != 0xFFFF) {
        fn_800CB4C0(stage, &factory->mpTevStageInfo[initData->mTevStageIdx[no]]);
    } else {
        fn_800BE3F0(stage);
    }
}

extern "C" J3DTevSwapModeTable fn_800E0EE8(J3DMaterialFactory_v21* factory, s32 idx, s32 no) {
    J3DMaterialInitData_v21* initData = &factory->mpMaterialInitData[factory->mpMaterialID[idx]];

    if (initData->mTevSwapModeTableIdx[no] != 0xFFFF) {
        return J3DTevSwapModeTable(factory->mpTevSwapModeTableInfo[initData->mTevSwapModeTableIdx[no]]);
    }
    return J3DTevSwapModeTable(lbl_8053BBD0);
}

#pragma cplusplus on
extern "C" J3DFog fn_800E0F84(J3DMaterialFactory_v21* factory, s32 idx) {
    J3DFog fog;
    J3DMaterialInitData_v21* initData = &factory->mpMaterialInitData[factory->mpMaterialID[idx]];

    if (initData->mFogIdx != 0xFFFF) {
        fog.setFogInfo(factory->mpFogInfo[initData->mFogIdx]);
    }
    return fog;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" J3DAlphaComp fn_800E10C4(J3DMaterialFactory_v21* factory, s32 idx) {
    u16 materialID = factory->mpMaterialID[idx];
    J3DMaterialInitData_v21* initData = &factory->mpMaterialInitData[materialID];

    if (initData->mAlphaCompIdx != 0xFFFF) {
        return J3DAlphaComp(factory->mpAlphaCompInfo[initData->mAlphaCompIdx]);
    }
    return J3DAlphaComp();
}
#pragma cplusplus reset

extern "C" J3DBlend fn_800E1144(J3DMaterialFactory_v21* factory, s32 idx) {
    u16 materialID = factory->mpMaterialID[idx];
    J3DMaterialInitData_v21* initData = &factory->mpMaterialInitData[materialID];

    if (initData->mBlendIdx != 0xFFFF) {
        return factory->mpBlendInfo[initData->mBlendIdx];
    }
    return lbl_8053BBD4;
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
extern "C" J3DZMode fn_800E1188(J3DMaterialFactory_v21* factory, s32 idx) {
    u16 materialID = factory->mpMaterialID[idx];
    J3DMaterialInitData_v21* initData = &factory->mpMaterialInitData[materialID];

    if (initData->mZModeIdx != 0xFF) {
        return J3DZMode(factory->mpZModeInfo[initData->mZModeIdx]);
    }
    return J3DZMode();
}
#pragma cplusplus reset

extern "C" u8 fn_800E11E8(J3DMaterialFactory_v21* factory, s32 idx) {
    u16 materialID = factory->mpMaterialID[idx];
    J3DMaterialInitData_v21* initData = &factory->mpMaterialInitData[materialID];

    if (initData->mZCompLocIdx != 0xFF) {
        return factory->mpZCompLoc[initData->mZCompLocIdx];
    }
    return 0;
}

extern "C" u8 fn_800E1220(J3DMaterialFactory_v21* factory, s32 idx) {
    u16 materialID = factory->mpMaterialID[idx];
    J3DMaterialInitData_v21* initData = &factory->mpMaterialInitData[materialID];

    if (initData->mDitherIdx != 0xFF) {
        return factory->mpDither[initData->mDitherIdx];
    }
    return 1;
}

#pragma cplusplus on
extern "C" J3DNBTScale fn_800E1258(J3DMaterialFactory_v21* factory, s32 idx) {
    J3DMaterialInitData_v21* initData = &factory->mpMaterialInitData[factory->mpMaterialID[idx]];
    J3DNBTScale defaultScale = lbl_8046353C;

    if (initData->mNBTScaleIdx != 0xFFFF) {
        return factory->mpNBTScaleInfo[initData->mNBTScaleIdx];
    }
    return defaultScale;
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

u8* fn_800E1300(u8* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return base + offset;
}

void fn_800E1318(void) {
    lbl_80539B14[0] = lbl_80539B14[1] = lbl_80539B14[2] = lbl_80539B14[3] = lbl_80539B14[4] =
        lbl_80539B14[5] = lbl_80539B14[6] = lbl_80539B14[7] = lbl_80539B14[8] = lbl_80539B14[9] = 0xFFFF;
}

void fn_800E1354(J3DShapeMtx* self, s32 slot, u16 index) {
    J3DFifoLoadIndx(GX_LOAD_INDX_A, index, 0xB000 | (u16)(slot * 0xC));
    J3DFifoLoadIndx(GX_LOAD_INDX_B, index, 0x8000 | (u16)(slot * 9 + 0x400));
}

void fn_800E1398(J3DShapeMtx* self, s32 slot, u16 index) {
    fn_800D3168(*lbl_80536C50.mShapePacket->mpBaseMtxPtr, slot * 3);
    fn_800BA67C(&lbl_80536C50, slot, index);
}

void fn_800E13F8(J3DShapeMtx* self, s32 slot, u16 index) {
    fn_800BA658(&lbl_80536C50, slot, index);
    fn_800D31E8(*lbl_80536C50.mShapePacket->mpBaseMtxPtr, slot * 3);
}

void fn_800E1444(J3DShapeMtx* self, s32 slot, u16 index) {
    fn_800D3168(*lbl_80536C50.mShapePacket->mpBaseMtxPtr, slot * 3);
    fn_800D31E8(*lbl_80536C50.mShapePacket->mpBaseMtxPtr, slot * 3);
}

#pragma cplusplus on
extern "C" void fn_800E1A7C(const J3DShapeMtxConcatView* self, s32 slot, u16 index) {
    f32 mtx[3][4];

    fn_800468F8(*lbl_80536C50.mShapePacket->mpBaseMtxPtr, lbl_80536C50.mModelDrawMtx[index], mtx);
    if (lbl_8053AA20 != NULL) {
        fn_800E149C(mtx);
    }
    fn_800D3168(mtx, slot * 3);
    self->loadNrmMtx(slot, index, mtx);
}

extern "C" void fn_800E1B24(const J3DShapeMtxConcatView* self, s32 slot, u16 index) {
    f32 mtx[3][4];

    fn_800468F8(*lbl_80536C50.mShapePacket->mpBaseMtxPtr, lbl_80536C50.mModelDrawMtx[index], mtx);
    if (lbl_8053AA20 != NULL) {
        fn_800E149C(mtx);
    }
    fn_800D3168(*lbl_80536C50.mShapePacket->mpBaseMtxPtr, slot * 3);
    self->loadNrmMtx(slot, index, mtx);
}

extern "C" void fn_800E1BD8(const J3DShapeMtxConcatView* self, s32 slot, u16 index) {
    f32 mtx[3][4];

    fn_800468F8(*lbl_80536C50.mShapePacket->mpBaseMtxPtr, lbl_80536C50.mModelDrawMtx[index], mtx);
    if (lbl_8053AA20 != NULL) {
        fn_800E149C(mtx);
    }
    fn_800D3168(mtx, slot * 3);
    fn_800D31E8(*lbl_80536C50.mShapePacket->mpBaseMtxPtr, slot * 3);
    if (lbl_8053AA14 == 0x2000) {
        fn_800D32C0(*lbl_80536C50.mShapePacket->mpBaseMtxPtr, slot * 3 + GX_TEXMTX0);
    }
}

extern "C" void fn_800E1C80(const J3DShapeMtxConcatView* self, s32 slot, u16 index) {
    f32 mtx[3][4];

    if (lbl_8053AA20 != NULL) {
        fn_800468F8(*lbl_80536C50.mShapePacket->mpBaseMtxPtr, lbl_80536C50.mModelDrawMtx[index], mtx);
        fn_800E149C(mtx);
    }
    fn_800D3168(*lbl_80536C50.mShapePacket->mpBaseMtxPtr, slot * 3);
    fn_800D31E8(*lbl_80536C50.mShapePacket->mpBaseMtxPtr, slot * 3);
    if (lbl_8053AA14 == 0x2000) {
        fn_800D32C0(*lbl_80536C50.mShapePacket->mpBaseMtxPtr, slot * 3 + GX_TEXMTX0);
    }
}

#pragma cplusplus on
extern "C" void fn_800E1D34(const J3DShapeMtxConcatView* self, s32 slot, u16 index) {
    f32 mtx[3][4];

    fn_800468F8(*lbl_80536C50.mShapePacket->mpBaseMtxPtr, lbl_80536C50.mModelDrawMtx[index], mtx);
    fn_800468F8(mtx, J3DModelData_getInvJointMtx(lbl_80536C50.mModel->mModelData, index), mtx);
    if (lbl_8053AA20 != NULL) {
        fn_800E149C(mtx);
    }
    fn_800D3168(mtx, slot * 3);
    self->loadNrmMtx(slot, index, mtx);
}
#pragma cplusplus on
extern "C" void fn_800E1E08(J3DShapeMtx* self) {
    J3DShapeMtxLoadFunc func = lbl_8049BAF0[lbl_8053AA08];
    (self->*func)(0, self->mUseMtxIndex);
}
#pragma cplusplus reset
extern "C" void fn_800E1E64(J3DShapeMtx* self, const Vec* scale, f32 (*nrmMtx)[3][3], f32 (*bumpMtx)[3][3]) {
    Mtx33_copy(nrmMtx[self->mUseMtxIndex], bumpMtx[self->mUseMtxIndex]);
    fn_800BBF48(bumpMtx[self->mUseMtxIndex], scale);
}

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800E1EC8(const J3DShapeMtxConcatView* self) {
    lbl_8053AA18[0] = lbl_80536C50.mModel->mMtxBuffer->mpUserAnmMtx;
    lbl_8053AA18[1] = lbl_80536C50.mModel->mMtxBuffer->mpWeightEvlpMtx;
    J3DShapeMtxConcatViewLoadFunc func = lbl_8049BB50[lbl_8053AA08];
    J3DSys_setModelDrawMtx(&lbl_80536C50,
        lbl_8053AA18[lbl_80536C50.mModel->mModelData->mJointTree.mDrawMtxData.mDrawMtxFlag[self->mUseMtxIndex]]);
    (self->*func)(0, lbl_80536C50.mModel->mModelData->mJointTree.mDrawMtxData.mDrawMtxIndex[self->mUseMtxIndex]);
}

extern "C" void fn_800E1F9C(const J3DShapeMtxConcatView* self, s32 slot, u16 index, f32 (*mtx)[4]) {
    if (lbl_8053AA0C[index] == 1) {
        if (lbl_8053AA14 == 0x2000) {
            fn_800D32C0(mtx, GX_TEXMTX0);
        }
        if (lbl_8053AA10 == 0) {
            fn_800D31E8(mtx, 0);
        } else {
            f32 nrmMtx[3][3];
            Mtx34_copyTo33(mtx, nrmMtx);
            fn_800BBF48(nrmMtx, lbl_80536C50.mNBTScale);
            fn_800D3254(nrmMtx, 0);
        }
    } else {
        f32 nrmMtx[3][3];
        fn_800BBA14(mtx, nrmMtx);
        if (lbl_8053AA14 == 0x2000) {
            fn_800D3358(nrmMtx, GX_TEXMTX0);
        }
        if (lbl_8053AA10 == 0) {
            fn_800D3254(nrmMtx, 0);
        } else {
            fn_800BBF48(nrmMtx, lbl_80536C50.mNBTScale);
            fn_800D3254(nrmMtx, 0);
        }
    }
}

#pragma cplusplus on
extern "C" void fn_800E20C0(const J3DShapeMtxMulti* self) {
    J3DShapeMtxLoadFunc func = lbl_8049BAF0[lbl_8053AA08];
    s32 useMtxNum = self->mUseMtxNum;
    const u16* indexTable = self->mUseMtxIndexTable;

    for (s32 i = 0; i < useMtxNum; i++) {
        if (indexTable[i] != 0xFFFF) {
            (self->base.*func)(i, indexTable[i]);
        }
    }
}
#pragma cplusplus reset

#pragma push
#pragma use_lmw_stmw on
extern "C" void fn_800E216C(J3DShapeMtxMulti* self, const Vec* scale, f32 (*nrmMtx)[3][3], f32 (*bumpMtx)[3][3]) {
    s32 i;
    u16 num = self->mUseMtxNum;

    for (i = 0; i < num; i++) {
        if (self->mUseMtxIndexTable[i] != 0xFFFF) {
            Mtx33_copy(nrmMtx[self->mUseMtxIndexTable[i]], bumpMtx[self->mUseMtxIndexTable[i]]);
            fn_800BBF48(bumpMtx[self->mUseMtxIndexTable[i]], scale);
        }
    }
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_800E221C(const J3DShapeMtxMultiConcatView* self) {
    s32 i;
    s32 useMtxNum;
    u16 drawMtxIndex;
    u16* indexTable;

    lbl_8053AA18[0] = lbl_80536C50.mModel->mMtxBuffer->mpUserAnmMtx;
    lbl_8053AA18[1] = lbl_80536C50.mModel->mMtxBuffer->mpWeightEvlpMtx;

    if (lbl_8053AA11 == 0) {
        J3DShapeMtxConcatViewLoadFunc func = lbl_8049BB50[lbl_8053AA08];

        indexTable = self->mUseMtxIndexTable;
        useMtxNum = self->mUseMtxNum;
        for (i = 0; i < useMtxNum; i++) {
            if (*indexTable != 0xFFFF) {
                drawMtxIndex = lbl_80536C50.mModel->mModelData->mJointTree.mDrawMtxData.mDrawMtxIndex[*indexTable];
                J3DSys_setModelDrawMtx(
                    &lbl_80536C50,
                    lbl_8053AA18[lbl_80536C50.mModel->mModelData->mJointTree.mDrawMtxData.mDrawMtxFlag[*indexTable]]);
                (self->*func)(i, drawMtxIndex);
            }
            indexTable++;
        }
    } else {
        u16* importantMtxIndex = lbl_80536C50.mModel->mModelData->mJointTree.mWEvlpImportantMtxIdx;

        J3DSys_setModelDrawMtx(&lbl_80536C50, lbl_8053AA18[0]);
        indexTable = self->mUseMtxIndexTable;
        useMtxNum = self->mUseMtxNum;
        for (i = 0; i < useMtxNum; i++) {
            J3DShapeMtxConcatViewLoadFunc func = lbl_8049BBB0[lbl_8053AA08];
            if (*indexTable != 0xFFFF) {
                drawMtxIndex = importantMtxIndex[*indexTable];
                if (drawMtxIndex != lbl_80539B14[i]) {
                    if (lbl_80536C50.mModel->mModelData->mJointTree.mDrawMtxData.mDrawMtxFlag[*indexTable] == 0) {
                        func = lbl_8049BB50[lbl_8053AA08];
                    }
                    (self->*func)(i, drawMtxIndex);
                    lbl_80539B14[i] = drawMtxIndex;
                }
            }
            indexTable++;
        }
    }
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma use_lmw_stmw reset

#pragma cplusplus on
extern "C" void fn_800E2408(const J3DShapeMtxMulti* self, s32 slot, u16 index, f32 (*mtx)[4]) {
    if (lbl_8053AA0C[index] == 1) {
        if (lbl_8053AA14 == 0x2000) {
            fn_800D32C0(mtx, slot * 3 + GX_TEXMTX0);
        }
        if (lbl_8053AA10 == 0) {
            fn_800D31E8(mtx, slot * 3);
        } else {
            f32 nrmMtx[3][3];
            Mtx34_copyTo33(mtx, nrmMtx);
            fn_800BBF48(nrmMtx, lbl_80536C50.mNBTScale);
            fn_800D3254(nrmMtx, 0);
        }
    } else {
        f32 nrmMtx[3][3];
        fn_800BBA14(mtx, nrmMtx);
        if (lbl_8053AA14 == 0x2000) {
            fn_800D3358(nrmMtx, slot * 3 + GX_TEXMTX0);
        }
        if (lbl_8053AA10 == 0) {
            fn_800D3254(nrmMtx, slot * 3);
        } else {
            fn_800BBF48(nrmMtx, lbl_80536C50.mNBTScale);
            fn_800D3254(nrmMtx, slot * 3);
        }
    }
}

#pragma cplusplus on
extern "C" void fn_800E2540(const J3DShapeMtx* self) {
    f32 mtx[3][4];
    J3DModel* model = lbl_80536C50.mModel;
    J3DModelData* modelData = model->mModelData;
    u16 drawMtxIndex = modelData->mJointTree.mDrawMtxData.mDrawMtxIndex[self->mUseMtxIndex];

    if (modelData->mJointTree.mDrawMtxData.mDrawMtxFlag[self->mUseMtxIndex] == 0) {
        fn_800468F8(lbl_80536C50.mViewMtx, model->mMtxBuffer->mpUserAnmMtx[drawMtxIndex], mtx);
    } else {
        fn_800468F8(lbl_80536C50.mViewMtx, model->mMtxBuffer->mpWeightEvlpMtx[drawMtxIndex], mtx);
    }

    fn_800BB7E8(mtx);
    fn_800D3168(mtx, 0);

    mtx[0][0] = 1.0f / mtx[0][0];
    mtx[1][1] = 1.0f / mtx[1][1];
    mtx[2][2] = 1.0f / mtx[2][2];
    mtx[0][3] = 0.0f;
    mtx[1][3] = 0.0f;
    mtx[2][3] = 0.0f;

    if (!lbl_8053AA10) {
        fn_800D31E8(mtx, 0);
    } else {
        fn_800BBEE4(mtx, lbl_80536C50.mNBTScale);
        fn_800D31E8(mtx, 0);
    }
}
#pragma cplusplus reset

#pragma cplusplus reset

void fn_800BB8D8(f32 (*mtx)[4]);                          /* J3DCalcYBBoardMtx */
void fn_800BBA14(const f32 (*src)[4], f32 (*dst)[3]);     /* J3DPSCalcInverseTranspose */
void fn_800BBEE4(f32 (*mtx)[4], const Vec* scale);        /* J3DScaleNrmMtx */
void fn_800D3254(f32 (*mtx)[3], u32 id);                  /* J3DFifoLoadNrmMtxImm3x3 */
extern "C" void fn_800BB8D8(f32 (*mtx)[4]);                   /* J3DCalcYBBoardMtx */
extern "C" void fn_800BBEE4(f32 (*mtx)[4], const Vec* scale); /* J3DScaleNrmMtx */
extern "C" void fn_800E2648(const J3DShapeMtx* self) {
    f32 mtx[3][4];
    f32 nrmMtx[3][3];
    J3DModel* model = lbl_80536C50.mModel;
    J3DModelData* modelData = model->mModelData;
    u16 drawMtxIndex = J3DModelData_getDrawMtxIndex(modelData, self->mUseMtxIndex);

    if (J3DModelData_getDrawMtxFlag(modelData, self->mUseMtxIndex) == 0) {
        fn_800468F8(lbl_80536C50.mViewMtx, model->mMtxBuffer->mpUserAnmMtx[drawMtxIndex], mtx);
    } else {
        fn_800468F8(lbl_80536C50.mViewMtx, model->mMtxBuffer->mpWeightEvlpMtx[drawMtxIndex], mtx);
    }

    fn_800BB8D8(mtx);
    fn_800D3168(mtx, 0);

    if (lbl_8053AA0C[self->mUseMtxIndex] == 1) {
        if (!lbl_8053AA10) {
            fn_800D31E8(mtx, 0);
        } else {
            fn_800BBEE4(mtx, lbl_80536C50.mNBTScale);
            fn_800D31E8(mtx, 0);
        }
    } else {
        fn_800BBA14(mtx, nrmMtx);
        if (!lbl_8053AA10) {
            fn_800D3254(nrmMtx, 0);
        } else {
            fn_800BBF48(nrmMtx, lbl_80536C50.mNBTScale);
            fn_800D3254(nrmMtx, 0);
        }
    }
}

#pragma pop

#pragma cplusplus reset

extern u8 lbl_8049BCB4[]; /* JSURandomInputStream's vtable */
JSUIosBase* fn_800E2784(JSUIosBase* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtbl = lbl_8049BCB4;
        if (self != NULL) {
            self->vtbl = lbl_8049BD4C;
            if (self != NULL) {
                self->vtbl = lbl_8049BD74;
            }
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

s32 fn_800E27F0(void) {
    return 0x534D5942;
}

void fn_800E27FC(void) {

}

extern u8 lbl_8049BCDC[]; /* JSURandomInputStream's vtable */
extern u8 lbl_8049BD4C[]; /* JSUInputStream's vtable */
JSUIosBase* fn_800E2800(JSUIosBase* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtbl = lbl_8049BCDC;
        if (self != NULL) {
            self->vtbl = lbl_8049BD4C;
            if (self != NULL) {
                self->vtbl = lbl_8049BD74;
            }
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

u32 fn_800E286C(void) {
    return 'SMBB';
}

extern u8 lbl_8049BD04[]; /* JSURandomInputStream's vtable */
JSUIosBase* fn_800E2878(JSUIosBase* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtbl = lbl_8049BD04;
        if (self != NULL) {
            self->vtbl = lbl_8049BD4C;
            if (self != NULL) {
                self->vtbl = lbl_8049BD74;
            }
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

u32 fn_800E28E4(void) {
    return 'SMMC';
}

u16 fn_800E28F0(void *arg0) {
    return M2C_FIELD(arg0, u16 *, 8);
}

u16 fn_800E28F8(J3DShapeMtxMulti* self, u16 idx) {
    return self->mUseMtxIndexTable[idx];
}

void fn_800E2908(void) {

}

extern u8 lbl_8049BD2C[];
extern u8 lbl_8049BD74[];
HandlerTable* fn_800E290C(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049BD2C;
        if (self != NULL) {
            self->vtable = lbl_8049BD74;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

u32 fn_800E2968(void) {
    return 'SMML';
}

u16 fn_800E2974(void *arg0) {
    return M2C_FIELD(arg0, u16 *, 8);
}

u16 fn_800E297C(J3DShapeMtxMulti* self, u16 idx) {
    return self->mUseMtxIndexTable[idx];
}

s32 fn_800E298C(void) {
    return 0x534D4356;
}

