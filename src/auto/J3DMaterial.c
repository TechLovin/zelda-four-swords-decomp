/* Functions from 0x800BDA0C to 0x800C262C: J3DMaterial, and what follows it (not divided yet). */
#include "common.h"
typedef struct Handler {
    /* 0x00 */ void* vtable;
} Handler;
typedef struct HandlerTable {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 unk_0x04;
    /* 0x008 */ Handler* handlers[240];
} HandlerTable;
extern u8 lbl_8049A5E4[];


/* J3D's material blocks. */
typedef struct J3DTevOrder {
    /* 0x00 */ u8 mTexCoord;
    /* 0x01 */ u8 mTexMap;
    /* 0x02 */ u8 mColorChan;
    /* 0x03 */ u8 pad;
} J3DTevOrder; // size 0x4

typedef struct J3DTevSwapModeInfo {
    /* 0x0 */ u8 mRasSel;
    /* 0x1 */ u8 mTexSel;
    /* 0x2 */ u8 unk_0x2[2];
} J3DTevSwapModeInfo; // size 0x4

typedef struct J3DTevStage {
    /* 0x0 */ u8 unk_0x0;
    /* 0x1 */ u8 mTevColorOp;
    /* 0x2 */ u8 mTevColorAB;
    /* 0x3 */ u8 mTevColorCD;
    /* 0x4 */ u8 unk_0x4;
    /* 0x5 */ u8 mTevAlphaOp;
    /* 0x6 */ u8 mTevAlphaAB;
    /* 0x7 */ u8 mTevSwapModeInfo;
} J3DTevStage; // size 0x8

typedef struct J3DTevStageInfo {
    /* 0x00 */ u8 mTevMode;
    /* 0x01 */ u8 mTevColorA;
    /* 0x02 */ u8 mTevColorB;
    /* 0x03 */ u8 mTevColorC;
    /* 0x04 */ u8 mTevColorD;
    /* 0x05 */ u8 mTevColorOp;
    /* 0x06 */ u8 mTevColorBias;
    /* 0x07 */ u8 mTevColorScale;
    /* 0x08 */ u8 mTevColorClamp;
    /* 0x09 */ u8 mTevColorReg;
    /* 0x0A */ u8 mTevAlphaA;
    /* 0x0B */ u8 mTevAlphaB;
    /* 0x0C */ u8 mTevAlphaC;
    /* 0x0D */ u8 mTevAlphaD;
    /* 0x0E */ u8 mTevAlphaOp;
    /* 0x0F */ u8 mTevAlphaBias;
    /* 0x10 */ u8 mTevAlphaScale;
    /* 0x11 */ u8 mTevAlphaClamp;
    /* 0x12 */ u8 mTevAlphaReg;
    /* 0x13 */ u8 unk_0x13;
} J3DTevStageInfo; // size 0x14

typedef struct J3DTexCoordInfo {
    /* 0x0 */ u8 mTexGenType;
    /* 0x1 */ u8 mTexGenSrc;
    /* 0x2 */ u8 mTexGenMtx;
    /* 0x3 */ u8 pad;
} J3DTexCoordInfo; // size 0x4

#pragma cplusplus on
typedef struct J3DTexCoord {
    u8 getTexGenMtx() { return mInfo.mTexGenMtx; }
    u8 getTexMtxReg() { return mTexMtxReg; }

    /* 0x0 */ J3DTexCoordInfo mInfo;
    /* 0x4 */ u16 mTexMtxReg;
} J3DTexCoord; // size 0x6
#pragma cplusplus reset

typedef struct J3DColorChanInfo {
    /* 0x0 */ u8 mEnable;
    /* 0x1 */ u8 mMatSrc;
    /* 0x2 */ u8 mLightMask;
    /* 0x3 */ u8 mDiffuseFn;
    /* 0x4 */ u8 mAttnFn;
    /* 0x5 */ u8 mAmbSrc;
    /* 0x6 */ u8 pad[2];
} J3DColorChanInfo; // size 0x8

typedef struct J3DColorChan {
    /* 0x0 */ u16 mColorChanID;
} J3DColorChan; // size 0x2

typedef struct J3DTexCoordTableEntry {
    /* 0x0 */ u8 mTexGenType;
    /* 0x1 */ u8 mTexGenSrc;
    /* 0x2 */ u8 mTexGenMtx;
} J3DTexCoordTableEntry; // size 0x3

extern J3DTexCoordTableEntry lbl_80536E8C[11 * 21 * 11]; /* j3dTexCoordTable */

extern const J3DTevStageInfo lbl_804634F0;    /* j3dDefaultTevStageInfo */
extern J3DTevSwapModeInfo lbl_8053BBCC;       /* j3dDefaultTevSwapMode */
extern const J3DTexCoordInfo lbl_80463450[8]; /* j3dDefaultTexCoordInfo */
extern const J3DColorChanInfo lbl_8053BBD8;   /* j3dDefaultColorChanInfo */

void fn_800BE458(J3DTevStage* self, const J3DTevStageInfo* info); /* J3DTevStage::setTevStageInfo */

static inline void J3DTevStage_setTevColorOp(J3DTevStage* self, u8 op, u8 bias, u8 scale, u8 clamp, u8 reg) {
    self->mTevColorOp = (self->mTevColorOp & ~0x04) | (op << 2);
    if (op <= 1) {
        self->mTevColorOp = (self->mTevColorOp & ~0x30) | (scale << 4);
        self->mTevColorOp = (self->mTevColorOp & ~0x03) | bias;
    } else {
        self->mTevColorOp = (self->mTevColorOp & ~0x30) | ((op >> 1 & 3) << 4);
        self->mTevColorOp = (self->mTevColorOp & ~0x03) | 3;
    }
    self->mTevColorOp = (self->mTevColorOp & ~0x08) | (clamp << 3);
    self->mTevColorOp = (self->mTevColorOp & ~0xC0) | (reg << 6);
}

static inline void J3DTevStage_setTevColorAB(J3DTevStage* self, u32 a, u32 b) {
    self->mTevColorAB = (a << 4) | b;
}

static inline void J3DTevStage_setTevColorCD(J3DTevStage* self, u32 c, u32 d) {
    self->mTevColorCD = (c << 4) | d;
}

static inline void J3DTevStage_setAlphaABCD(J3DTevStage* self, u32 a, u8 b, u8 c, u8 d) {
    self->mTevAlphaAB = (self->mTevAlphaAB & ~0xE0) | (a << 5);
    self->mTevAlphaAB = (self->mTevAlphaAB & ~0x1C) | (b << 2);
    self->mTevAlphaAB = (self->mTevAlphaAB & ~0x03) | (c >> 1);
    self->mTevSwapModeInfo = (self->mTevSwapModeInfo & ~0x80) | (c << 7);
    self->mTevSwapModeInfo = (self->mTevSwapModeInfo & ~0x70) | (d << 4);
}

static inline void J3DTevStage_setTevAlphaOp(J3DTevStage* self, u8 op, u8 bias, u8 scale, u8 clamp, u8 reg) {
    self->mTevAlphaOp = (self->mTevAlphaOp & ~0x04) | (op << 2);
    if (op <= 1) {
        self->mTevAlphaOp = (self->mTevAlphaOp & ~0x03) | bias;
        self->mTevAlphaOp = (self->mTevAlphaOp & ~0x30) | (scale << 4);
    } else {
        self->mTevAlphaOp = (self->mTevAlphaOp & ~0x30) | ((op >> 1 & 3) << 4);
        self->mTevAlphaOp = (self->mTevAlphaOp & ~0x03) | 3;
    }
    self->mTevAlphaOp = (self->mTevAlphaOp & ~0x08) | (clamp << 3);
    self->mTevAlphaOp = (self->mTevAlphaOp & ~0xC0) | (reg << 6);
}

/* J3DTevStage::setTevSwapModeInfo */
static inline void J3DTevStage_setTevSwapModeInfo(J3DTevStage* self, const J3DTevSwapModeInfo* info) {
    self->mTevSwapModeInfo = (self->mTevSwapModeInfo & ~0x0C) | (info->mTexSel << 2);
    self->mTevSwapModeInfo = (self->mTevSwapModeInfo & ~0x03) | info->mRasSel;
}

static inline u32 calcColorChanID(u16 enable, u8 matSrc, u32 lightMask, u8 ambSrc, u32 diffuseFn, u32 attnFn) {
    u32 reg = 0;
    reg = (reg & ~0x0002) | (enable << 1);
    reg = (reg & ~0x0001) | matSrc;
    reg = (reg & ~0x0040) | (ambSrc << 6);
    reg = (reg & ~0x0004) | ((lightMask & 0x01 ? 1 : 0) << 2);
    reg = (reg & ~0x0008) | ((lightMask & 0x02 ? 1 : 0) << 3);
    reg = (reg & ~0x0010) | ((lightMask & 0x04 ? 1 : 0) << 4);
    reg = (reg & ~0x0020) | ((lightMask & 0x08 ? 1 : 0) << 5);
    reg = (reg & ~0x0800) | ((lightMask & 0x10 ? 1 : 0) << 11);
    reg = (reg & ~0x1000) | ((lightMask & 0x20 ? 1 : 0) << 12);
    reg = (reg & ~0x2000) | ((lightMask & 0x40 ? 1 : 0) << 13);
    reg = (reg & ~0x4000) | ((lightMask & 0x80 ? 1 : 0) << 14);
    reg = (reg & ~0x0180) | ((attnFn == 0 ? 0 : diffuseFn) << 7);
    reg = (reg & ~0x0200) | ((attnFn != 2) << 9);
    reg = (reg & ~0x0400) | ((attnFn != 0) << 10);
    return reg;
}

#pragma cplusplus on
static inline void setColorChanInfo(J3DColorChan* self, const J3DColorChanInfo& info) {
    u32 ambSrc = info.mAmbSrc == 0xFFFF ? 0 : info.mAmbSrc;
    self->mColorChanID = calcColorChanID(info.mEnable, info.mMatSrc, info.mLightMask, ambSrc, info.mDiffuseFn, info.mAttnFn);
}
#pragma cplusplus reset


typedef struct J3DIndTevStageInfo {
    /* 0x00 */ u8 mIndStage;
    /* 0x01 */ u8 mIndFormat;
    /* 0x02 */ u8 mBiasSel;
    /* 0x03 */ u8 mMtxSel;
    /* 0x04 */ u8 mWrapS;
    /* 0x05 */ u8 mWrapT;
    /* 0x06 */ u8 mPrev;
    /* 0x07 */ u8 mLod;
    /* 0x08 */ u8 mAlphaSel;
    /* 0x09 */ u8 pad[3];
} J3DIndTevStageInfo; // size 0xC

typedef struct J3DIndTevStage {
    /* 0x00 */ u32 mInfo;
} J3DIndTevStage; // size 0x4

typedef struct J3DIndTexOrder {
    /* 0x00 */ u8 mCoord;
    /* 0x01 */ u8 mMap;
    /* 0x02 */ u8 pad[2];
} J3DIndTexOrder; // size 0x4

typedef struct J3DIndTexMtx {
    /* 0x00 */ f32 mOffsetMtx[2][3];
    /* 0x18 */ s8 mScaleExp;
} J3DIndTexMtx; // size 0x1C

typedef struct J3DIndTexCoordScale {
    /* 0x00 */ u8 mScaleS;
    /* 0x01 */ u8 mScaleT;
    /* 0x02 */ u8 pad[2];
} J3DIndTexCoordScale; // size 0x4

typedef struct J3DIndBlock {
    /* 0x00 */ struct J3DIndBlockVtbl* vtbl;
} J3DIndBlock; // size 0x4, also J3DIndBlockNull

typedef struct J3DIndBlockFull {
    /* 0x00 */ J3DIndBlock base;
    /* 0x04 */ u8 mIndTexStageNum;
    /* 0x05 */ J3DIndTexOrder mIndTexOrder[4];
    /* 0x18 */ J3DIndTexMtx mIndTexMtx[3];
    /* 0x6C */ J3DIndTexCoordScale mIndTexCoordScale[4];
} J3DIndBlockFull; // size 0x7C

typedef struct J3DDisplayListObj {
    /* 0x00 */ void* mpDisplayList[2];
    /* 0x08 */ u32 mSize;
    /* 0x0C */ u32 mMaxSize;
} J3DDisplayListObj; // size 0x10

typedef struct J3DIndBlockVtbl {
    /* 0x00 */ void* unk_0x00[5];
    /* 0x14 */ s32 (*countDLSize)(J3DIndBlock* self);
} J3DIndBlockVtbl;

#pragma cplusplus on
typedef struct J3DCurrentMtx {
    void setCurrentTexMtx(u8 mtx0, u8 mtx1, u8 mtx2, u8 mtx3, u8 mtx4, u8 mtx5, u8 mtx6, u8 mtx7) {
        mMtxIdxRegA = mtx0 << 6 | mtx1 << 12 | mtx2 << 18 | mtx3 << 24;
        mMtxIdxRegB = mtx4 | mtx5 << 6 | mtx6 << 12 | mtx7 << 18;
    }

    /* 0x00 */ u32 mMtxIdxRegA;
    /* 0x04 */ u32 mMtxIdxRegB;
} J3DCurrentMtx; // size 0x8
#pragma cplusplus reset


typedef struct J3DShape {
    /* 0x00 */ u8 unk_0x00[0x40];
    /* 0x40 */ J3DCurrentMtx mCurrentMtx;
} J3DShape;

/* The blocks' base classes, for their virtual functions */
#pragma cplusplus on
class J3DColorBlock {
public:
    /* 0x08 */ virtual void load();
    /* 0x0C */ virtual void reset(J3DColorBlock* block);
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void diff(u32 diffFlags);
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual s32 countDLSize();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual u8 getColorChanNum();
    /* 0x54 */ virtual void unkVirtual_0x54();
    /* 0x58 */ virtual void unkVirtual_0x58();
    /* 0x5C */ virtual void unkVirtual_0x5C();
    /* 0x60 */ virtual void unkVirtual_0x60();
    /* 0x64 */ virtual void unkVirtual_0x64();
    /* 0x68 */ virtual void unkVirtual_0x68();
    /* 0x6C */ virtual void unkVirtual_0x6C();
    /* 0x70 */ virtual u8 getCullMode();
    /* 0x74 */ virtual void unkVirtual_0x74();
    /* 0x78 */ virtual void unkVirtual_0x78();
    /* 0x7C */ virtual void unkVirtual_0x7C();
    /* 0x80 */ virtual void unkVirtual_0x80();
    /* 0x84 */ virtual ~J3DColorBlock();
};

class J3DTexGenBlock {
public:
    /* 0x08 */ virtual void reset(J3DTexGenBlock* block);
    /* 0x0C */ virtual void unkVirtual_0x0C(const f32 (*mtx)[4]);
    /* 0x10 */ virtual void calc(const f32 (*mtx)[4]);
    /* 0x14 */ virtual void unkVirtual_0x14(const f32 (*mtx)[4]);
    /* 0x18 */ virtual void calcPostTexMtx(const f32 (*mtx)[4]);
    /* 0x1C */ virtual void load();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void diff(u32 diffFlags);
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual s32 countDLSize();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual u32 getTexGenNum();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual J3DTexCoord* getTexCoord(u32 index);
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual void unkVirtual_0x50();
    /* 0x54 */ virtual void unkVirtual_0x54();
    /* 0x58 */ virtual void unkVirtual_0x58();
    /* 0x5C */ virtual struct J3DNBTScale* getNBTScale();
    /* 0x60 */ virtual void unkVirtual_0x60();
    /* 0x64 */ virtual void unkVirtual_0x64();
    /* 0x68 */ virtual ~J3DTexGenBlock();
};

class J3DTevBlock {
public:
    /* 0x08 */ virtual void reset(J3DTevBlock* block);
    /* 0x0C */ virtual void load();
    /* 0x10 */ virtual void diff(u32 diffFlags);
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
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual s32 countDLSize();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual u16 getTexNo(u32 index);
    /* 0x54 */ virtual void unkVirtual_0x54();
    /* 0x58 */ virtual void unkVirtual_0x58();
    /* 0x5C */ virtual void unkVirtual_0x5C();
    /* 0x60 */ virtual void unkVirtual_0x60();
    /* 0x64 */ virtual void unkVirtual_0x64();
    /* 0x68 */ virtual void unkVirtual_0x68();
    /* 0x6C */ virtual void unkVirtual_0x6C();
    /* 0x70 */ virtual void unkVirtual_0x70();
    /* 0x74 */ virtual void unkVirtual_0x74();
    /* 0x78 */ virtual void unkVirtual_0x78();
    /* 0x7C */ virtual void unkVirtual_0x7C();
    /* 0x80 */ virtual void unkVirtual_0x80();
    /* 0x84 */ virtual void unkVirtual_0x84();
    /* 0x88 */ virtual void unkVirtual_0x88();
    /* 0x8C */ virtual void unkVirtual_0x8C();
    /* 0x90 */ virtual void unkVirtual_0x90();
    /* 0x94 */ virtual void unkVirtual_0x94();
    /* 0x98 */ virtual u8 getTevStageNum();
    /* 0x9C */ virtual void unkVirtual_0x9C();
    /* 0xA0 */ virtual void unkVirtual_0xA0();
    /* 0xA4 */ virtual void unkVirtual_0xA4();
    /* 0xA8 */ virtual void unkVirtual_0xA8();
    /* 0xAC */ virtual void unkVirtual_0xAC();
    /* 0xB0 */ virtual void unkVirtual_0xB0();
    /* 0xB4 */ virtual void unkVirtual_0xB4();
    /* 0xB8 */ virtual void unkVirtual_0xB8();
    /* 0xBC */ virtual void unkVirtual_0xBC();
    /* 0xC0 */ virtual void unkVirtual_0xC0();
    /* 0xC4 */ virtual void unkVirtual_0xC4();
    /* 0xC8 */ virtual void unkVirtual_0xC8();
    /* 0xCC */ virtual void unkVirtual_0xCC();
    /* 0xD0 */ virtual void setTexNoOffset(u32 offset);
    /* 0xD4 */ virtual void setTevRegOffset(u32 offset);
    /* 0xD8 */ virtual ~J3DTevBlock();
};

/* J3DIndBlock itself is a C struct, for the constructors below */
class J3DIndBlockBase {
public:
    /* 0x08 */ virtual void reset(J3DIndBlockBase* block);
    /* 0x0C */ virtual void diff(u32 diffFlags);
    /* 0x10 */ virtual void load();
    /* 0x14 */ virtual s32 countDLSize();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual u8 getIndTexStageNum();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual ~J3DIndBlockBase();
};

class J3DPEBlock {
public:
    /* 0x08 */ virtual void reset(J3DPEBlock* block);
    /* 0x0C */ virtual void load();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void diff(u32 diffFlags);
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual s32 countDLSize();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual void unkVirtual_0x50();
    /* 0x54 */ virtual void unkVirtual_0x54();
    /* 0x58 */ virtual void unkVirtual_0x58();
    /* 0x5C */ virtual void unkVirtual_0x5C();
    /* 0x60 */ virtual void unkVirtual_0x60();
    /* 0x64 */ virtual void unkVirtual_0x64();
    /* 0x68 */ virtual void unkVirtual_0x68();
    /* 0x6C */ virtual void unkVirtual_0x6C();
    /* 0x70 */ virtual void unkVirtual_0x70();
    /* 0x74 */ virtual void unkVirtual_0x74();
    /* 0x78 */ virtual ~J3DPEBlock();
};

typedef struct J3DMaterial {
    J3DTexCoord* getTexCoord(u32 index) { return mTexGenBlock->getTexCoord(index); }

    /* 0x00 */ void* vtbl;
    /* 0x04 */ struct J3DMaterial* mNext;
    /* 0x08 */ J3DShape* mShape;
    /* 0x0C */ void* mJoint;
    /* 0x10 */ u32 mMaterialMode;
    /* 0x14 */ u16 mIndex;
    /* 0x18 */ u32 mInvalid;
    /* 0x1C */ u32 unk_0x1C;
    /* 0x20 */ u32 mDiffFlag;
    /* 0x24 */ J3DColorBlock* mColorBlock;
    /* 0x28 */ J3DTexGenBlock* mTexGenBlock;
    /* 0x2C */ J3DTevBlock* mTevBlock;
    /* 0x30 */ J3DIndBlockBase* mIndBlock;
    /* 0x34 */ J3DPEBlock* mPEBlock;
    /* 0x38 */ struct J3DMaterial* mpOrigMaterial;
    /* 0x3C */ void* mpMaterialAnm;
    /* 0x40 */ J3DCurrentMtx mCurrentMtx;
    /* 0x48 */ J3DDisplayListObj* mSharedDLObj;
} J3DMaterial;

static inline void J3DMaterial_copy(J3DMaterial* self, J3DMaterial* other) {
    self->mColorBlock->reset(other->mColorBlock);
    self->mTexGenBlock->reset(other->mTexGenBlock);
    self->mTevBlock->reset(other->mTevBlock);
    self->mIndBlock->reset(other->mIndBlock);
    self->mPEBlock->reset(other->mPEBlock);
}

class J3DMatPacket;

/* header of a BTI texture */
typedef struct ResTIMG {
    /* 0x00 */ u8 format;
    /* 0x01 */ u8 alphaEnabled;
    /* 0x02 */ u16 width;
    /* 0x04 */ u16 height;
    /* 0x06 */ u8 wrapS;
    /* 0x07 */ u8 wrapT;
    /* 0x08 */ u8 indexTexture;
    /* 0x09 */ u8 colorFormat;
    /* 0x0A */ u16 numColors;
    /* 0x0C */ u32 paletteOffset;
    /* 0x10 */ u8 mipmapEnabled;
    /* 0x11 */ u8 doEdgeLOD;
    /* 0x12 */ u8 biasClamp;
    /* 0x13 */ u8 maxAnisotropy;
    /* 0x14 */ u8 minFilter;
    /* 0x15 */ u8 magFilter;
    /* 0x16 */ s8 minLOD;
    /* 0x17 */ s8 maxLOD;
    /* 0x18 */ u8 mipmapCount;
    /* 0x1A */ s16 LODBias;
    /* 0x1C */ u32 imageOffset;
} ResTIMG; // size 0x20

class J3DTexture {
public:
    ResTIMG* getResTIMG(u16 index) const { return &mpRes[index]; }

    /* 0x00 */ u16 mNum;
    /* 0x02 */ u16 unk_0x02;
    /* 0x04 */ ResTIMG* mpRes;
};

typedef struct J3DSys {
    /* 0x00 */ f32 mViewMtx[3][4];
    /* 0x30 */ u8 unk_0x30[4];
    /* 0x34 */ u32 mFlags;
    /* 0x38 */ u8 unk_0x38[4];
    /* 0x3C */ J3DMatPacket* mMatPacket;
    /* 0x40 */ u8 unk_0x40[0x14];
    /* 0x54 */ u32 mMaterialMode;
    /* 0x58 */ J3DTexture* mTexture;
    /* 0x5C */ u8 unk_0x5C[0xBC];
    /* 0x118 */ f32* mNBTScale;
} J3DSys;
#pragma cplusplus reset

static inline void J3DSys_setNBTScale(J3DSys* self, f32* scale) {
    self->mNBTScale = scale;
}

typedef struct J3DNBTScale {
    /* 0x0 */ u8 mbHasScale;
    /* 0x4 */ f32 mScale[3];
} J3DNBTScale; // size 0x10

void fn_800D1DB4(u32 texMap, u32 imageRaw);   /* J3DGDSetTexImgPtrRaw */
extern u8 lbl_805393B4[0x400];                /* j3dTevSwapTableTable */

extern J3DSys lbl_80536C50;                   /* j3dSys */
extern const J3DIndTexMtx lbl_804634D4;       /* j3dDefaultIndTexMtxInfo */
extern J3DIndTevStageInfo lbl_80463504;       /* j3dDefaultIndTevStageInfo */
extern const J3DTevOrder lbl_8053BBB4;        /* j3dDefaultTevOrderInfo */
extern const J3DIndTexOrder lbl_8053BBB8;     /* j3dDefaultIndTexOrderInfo */
extern const J3DIndTexCoordScale lbl_8053BBC4; /* j3dDefaultIndTexCoordScaleInfo */
extern J3DIndBlockVtbl lbl_8049A54C;          /* J3DIndBlockNull's vtable */
extern J3DIndBlockVtbl lbl_8049A598;          /* J3DIndBlock's vtable */
extern J3DIndBlockVtbl lbl_8049B8E4;          /* J3DIndBlockFull's vtable */

void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */
void* fn_80084370(u32 size);                                                /* operator new */
void dtor_80084580(void* ptr);                                              /* operator delete */
extern u8 lbl_8049A650[];
extern u8 lbl_8049BA0C[];
s32 fn_800BC19C(J3DDisplayListObj* self, u32 maxSize); /* J3DDisplayListObj::newDisplayList */
void fn_800BC2DC(J3DDisplayListObj* self);             /* J3DDisplayListObj::callDL */
void fn_800BC3C4(J3DDisplayListObj* self);             /* J3DDisplayListObj::beginPatch */
u32 fn_800BC424(J3DDisplayListObj* self);              /* J3DDisplayListObj::endPatch */
void fn_800BF700(J3DMaterial* self);
void fn_800BF718(J3DMaterial* self);                   /* J3DMaterial::setCurrentMtx */
void fn_800C1978(J3DNBTScale* scale);                  /* loadNBTScale */
void fn_800D3DB4(J3DIndBlockFull* self);
void fn_800E48EC(J3DIndTexMtx* dst, const J3DIndTexMtx* src);
J3DIndTexCoordScale* fn_800BE76C(J3DIndTexCoordScale* self, s16 shouldDelete);
J3DIndTexCoordScale* fn_800BE7A8(J3DIndTexCoordScale* self);
J3DIndTexMtx* fn_800BE7B4(J3DIndTexMtx* self, s16 shouldDelete);
J3DIndTexMtx* fn_800BE7F0(J3DIndTexMtx* self);
J3DIndTexOrder* fn_800BE828(J3DIndTexOrder* self);

typedef struct GXColor {
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ u8 a;
} GXColor; // size 0x4

typedef struct Vec {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} Vec; // size 0xC

typedef struct J3DLightInfo {
    /* 0x00 */ Vec mLightPosition;
    /* 0x0C */ Vec mLightDirection;
    /* 0x18 */ GXColor mColor;
    /* 0x1C */ Vec mCosAtten;
    /* 0x28 */ Vec mDistAtten;
} J3DLightInfo; // size 0x34

typedef struct GDLObj {
    /* 0x0 */ u8* start;
    /* 0x4 */ u32 length;
    /* 0x8 */ u8* ptr;
    /* 0xC */ u8* top;
} GDLObj;

extern GDLObj* lbl_8053A760; /* __GDCurrentDL */

void fn_800711D4(void);                                                          /* GDOverflowed */
void fn_800D09BC(u32 light, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2);     /* J3DGDSetLightAttn */
void fn_800D0CD4(u32 light, GXColor color);                                      /* J3DGDSetLightColor */
void fn_800D0DE4(u32 light, f32 x, f32 y, f32 z);                                /* J3DGDSetLightPos */
void fn_800D0FD0(u32 light, f32 x, f32 y, f32 z);                                /* J3DGDSetLightDir */
/* J3DGDSetTexLookupMode */
void fn_800D1AD0(u32 texMap, u8 wrapS, u8 wrapT, u8 minFilter, u8 magFilter, f32 minLOD, f32 maxLOD, f32 LODBias,
                 u8 biasClamp, u8 doEdgeLOD, u8 maxAnisotropy);
void fn_800D1C7C(u32 texMap, u16 width, u16 height, u32 format); /* J3DGDSetTexImgAttr */
void fn_800D1D24(u32 texMap, void* image);                       /* J3DGDSetTexImgPtr */
void fn_800D1E88(u32 texMap, u32 tmemAddr, u32 format);          /* J3DGDSetTexTlut */
void fn_800D1F20(void* tlut, u32 tmemAddr, u32 size);            /* J3DGDLoadTlut */

typedef struct J3DTexCoordScaleInfo {
    /* 0x0 */ u16 mScaleS;
    /* 0x2 */ u16 mScaleT;
    /* 0x4 */ u16 mWrapS;
    /* 0x6 */ u16 mWrapT;
} J3DTexCoordScaleInfo; // size 0x8

extern J3DTexCoordScaleInfo lbl_80536E3C[8]; /* J3DSys::sTexCoordScaleTable */

static inline void GDOverflowCheck(u32 size) {
    if (lbl_8053A760->ptr + size > lbl_8053A760->top) {
        fn_800711D4();
    }
}

static inline void GDWrite_u8(u8 data) {
    *lbl_8053A760->ptr++ = data;
}

static inline void GDWrite_u16(u16 data) {
    GDWrite_u8((data >> 8) & 0xFF);
    GDWrite_u8(data & 0xFF);
}

static inline void GDWrite_u32(u32 data) {
    GDWrite_u8((data >> 24) & 0xFF);
    GDWrite_u8((data >> 16) & 0xFF);
    GDWrite_u8((data >> 8) & 0xFF);
    GDWrite_u8(data & 0xFF);
}

static inline void GDWrite_f32(f32 data) {
    union {
        f32 f;
        u32 u;
    } value;
    value.f = data;
    GDWrite_u32(value.u);
}

static inline void GDWriteXFCmdHdr(u16 addr, u8 len) {
    GDWrite_u8(0x10);
    GDWrite_u16(len - 1);
    GDWrite_u16(addr);
}

static inline void GDWriteXFCmd(u16 addr, u32 val) {
    GDWrite_u8(0x10);
    GDWrite_u16(0);
    GDWrite_u16(addr);
    GDWrite_u32(val);
}

static inline void J3DGDSetNumChans(u8 numChans) {
    GDWriteXFCmd(0x1009, numChans);
}

static inline void J3DGDSetNumTexGens(u8 numTexGens) {
    GDWriteXFCmd(0x103F, numTexGens);
}

typedef struct J3DTextureSRTInfo {
    /* 0x00 */ f32 mScaleX;
    /* 0x04 */ f32 mScaleY;
    /* 0x08 */ s16 mRotation;
    /* 0x0C */ f32 mTranslationX;
    /* 0x10 */ f32 mTranslationY;
} J3DTextureSRTInfo; // size 0x14

typedef struct J3DTexMtxInfo {
    /* 0x00 */ u8 mProjection;
    /* 0x01 */ u8 mInfo;
    /* 0x04 */ Vec mCenter;
    /* 0x10 */ J3DTextureSRTInfo mSRT;
    /* 0x24 */ f32 mEffectMtx[4][4];
} J3DTexMtxInfo; // size 0x64

typedef struct J3DTexMtx {
    /* 0x00 */ J3DTexMtxInfo mTexMtxInfo;
    /* 0x64 */ f32 mMtx[3][4];
} J3DTexMtx; // size 0x94

void fn_800468F8(const f32 (*a)[4], const f32 (*b)[4], f32 (*ab)[4]);                     /* PSMTXConcat */
void fn_800BBC3C(const J3DTextureSRTInfo* srt, const Vec* center, f32 (*dst)[4]);         /* J3DGetTextureMtx */
void fn_800BBCE8(const J3DTextureSRTInfo* srt, const Vec* center, f32 (*dst)[4]);         /* J3DGetTextureMtxOld */
void fn_800BBD94(const J3DTextureSRTInfo* srt, f32 (*dst)[4]);                            /* J3DGetTextureMtxMaya */
void fn_800BBE3C(const J3DTextureSRTInfo* srt, f32 (*dst)[4]);                            /* J3DGetTextureMtxMayaOld */
void fn_800BBF9C(const f32 (*mtx)[4], const f32 (*proj)[4], f32 (*dst)[4]);               /* J3DMtxProjConcat */

/* J3DTexMtx::calcTexMtx's and calcPostTexMtx's own copies of the texture matrices */
extern f32 lbl_8049A6D8[3][4]; /* qMtx */
extern f32 lbl_8049A708[3][4]; /* qMtx2 */
extern f32 lbl_8049A768[3][4]; /* qMtx */
extern f32 lbl_8049A798[3][4]; /* qMtx2 */

void fn_800C0558(const J3DTexMtx* self, u32 idx);        /* J3DTexMtx::loadTexMtx */
void fn_800C05BC(const f32 (*mtx)[4], u32 id, s32 type); /* J3DGDLoadTexMtxImm */
void fn_800C0B3C(const J3DTexMtx* self, u32 idx);        /* J3DTexMtx::loadPostTexMtx */
void fn_800C0B9C(const f32 (*mtx)[4], u32 id);           /* J3DGDLoadPostTexMtxImm */

static inline void J3DIndTevStage_setInfo(J3DIndTevStage* self, const J3DIndTevStageInfo* info) {
    self->mInfo = (self->mInfo & ~0x3) | info->mIndStage;
    self->mInfo = (self->mInfo & ~0xC) | (info->mIndFormat << 2);
    self->mInfo = (self->mInfo & ~0x70) | (info->mBiasSel << 4);
    self->mInfo = (self->mInfo & ~0x1E00) | (info->mMtxSel << 9);
    self->mInfo = (self->mInfo & ~0xE000) | (info->mWrapS << 13);
    self->mInfo = (self->mInfo & ~0x70000) | (info->mWrapT << 16);
    self->mInfo = (self->mInfo & ~0x100000) | (info->mPrev << 20);
    self->mInfo = (self->mInfo & ~0x80000) | (info->mLod << 19);
    self->mInfo = (self->mInfo & ~0x180) | (info->mAlphaSel << 7);
}

typedef struct J3DFog {
    /* 0x00 */ u8 mType;
    /* 0x01 */ u8 mAdjEnable;
    /* 0x02 */ u16 mCenter;
    /* 0x04 */ f32 mStartZ;
    /* 0x08 */ f32 mEndZ;
    /* 0x0C */ f32 mNearZ;
    /* 0x10 */ f32 mFarZ;
    /* 0x14 */ GXColor mColor;
    /* 0x18 */ u16 mFogAdjTable[10];
} J3DFog; // size 0x2C

typedef struct J3DBlendInfo {
    /* 0x0 */ u8 mType;
    /* 0x1 */ u8 mSrcFactor;
    /* 0x2 */ u8 mDstFactor;
    /* 0x3 */ u8 mOp;
} J3DBlendInfo; // size 0x4

extern const J3DFog lbl_80463510;       /* j3dDefaultFogInfo */
extern J3DBlendInfo lbl_8053BBD4;       /* j3dDefaultBlendInfo */
extern const u16 lbl_8053BBE2;          /* j3dDefaultAlphaCmpID */
extern const u16 lbl_8053BBE4;          /* j3dDefaultZModeID */
extern u8 lbl_8049A4D0[];               /* J3DPEBlock's vtable */
extern u8 lbl_8049AFD8[];               /* J3DPEBlockFull's vtable */
extern u8 lbl_8049B054[];               /* J3DPEBlockFogOff's vtable */
extern u8 lbl_8049B770[];               /* J3DPEBlockXlu's vtable */
extern u8 lbl_8049B7EC[];               /* J3DPEBlockTexEdge's vtable */
extern u8 lbl_8049B868[];               /* J3DPEBlockOpa's vtable */

void fn_800D3DC0(void* self);                     /* J3DPEBlockFogOff::initialize */
void fn_800D3DE4(void* self);                     /* J3DPEBlockFull::initialize */
void fn_800E4910(J3DFog* dst, const J3DFog* src); /* J3DFog::operator= */

void fn_800BDD1C(void);                           /* GXColor's default constructor */
J3DColorChan* fn_800BDC68(J3DColorChan* self);    /* J3DColorChan::J3DColorChan */
void fn_800D3470(void* self);                     /* J3DColorBlockLightOff::initialize */
void fn_800D34D8(void* self);                     /* J3DColorBlockAmbientOn::initialize */
void fn_800D358C(void* self);                     /* J3DColorBlockLightOn::initialize */

#pragma cplusplus on
void* operator new(u32 size);

class J3DColorBlockLightOffObj : public J3DColorBlock {
public:
    J3DColorBlockLightOffObj() {
        fn_80066FFC(mMatColor, (void*)fn_800BDD1C, 0, sizeof(GXColor), 2);
        fn_80066FFC(mColorChan, (void*)fn_800BDC68, 0, sizeof(J3DColorChan), 4);
        fn_800D3470(this);
    }
    /* 0x0C */ virtual void reset(J3DColorBlock* block);
    virtual ~J3DColorBlockLightOffObj();

    /* 0x04 */ GXColor mMatColor[2];
    /* 0x0C */ u8 mColorChanNum;
    /* 0x0E */ J3DColorChan mColorChan[4];
    /* 0x16 */ u8 mCullMode;
    /* 0x18 */ u32 mMatColorOffset;
    /* 0x1C */ u32 mColorChanOffset;
}; // size 0x20

class J3DColorBlockAmbientOnObj : public J3DColorBlockLightOffObj {
public:
    J3DColorBlockAmbientOnObj() {
        fn_80066FFC(mAmbColor, (void*)fn_800BDD1C, 0, sizeof(GXColor), 2);
        fn_800D34D8(this);
    }
    /* 0x0C */ virtual void reset(J3DColorBlock* block);
    virtual ~J3DColorBlockAmbientOnObj();

    /* 0x20 */ GXColor mAmbColor[2];
}; // size 0x28

class J3DColorBlockLightOnObj : public J3DColorBlock {
public:
    J3DColorBlockLightOnObj() {
        fn_80066FFC(mMatColor, (void*)fn_800BDD1C, 0, sizeof(GXColor), 2);
        fn_80066FFC(mAmbColor, (void*)fn_800BDD1C, 0, sizeof(GXColor), 2);
        fn_80066FFC(mColorChan, (void*)fn_800BDC68, 0, sizeof(J3DColorChan), 4);
        fn_800D358C(this);
    }
    /* 0x0C */ virtual void reset(J3DColorBlock* block);
    virtual ~J3DColorBlockLightOnObj();

    /* 0x04 */ GXColor mMatColor[2];
    /* 0x0C */ GXColor mAmbColor[2];
    /* 0x14 */ u8 mColorChanNum;
    /* 0x16 */ J3DColorChan mColorChan[4];
    /* 0x20 */ struct J3DLightObj* mLight[8];
    /* 0x40 */ u8 mCullMode;
    /* 0x44 */ u32 mMatColorOffset;
    /* 0x48 */ u32 mColorChanOffset;
}; // size 0x4C

class J3DIndBlockNullObj : public J3DIndBlockBase {
public:
    /* 0x08 */ virtual void reset(J3DIndBlockBase* block);
    virtual ~J3DIndBlockNullObj();
};

class J3DIndBlockFullObj : public J3DIndBlockBase {
public:
    J3DIndBlockFullObj() {
        fn_80066FFC(mIndTexOrder, (void*)fn_800BE828, 0, sizeof(J3DIndTexOrder), 4);
        fn_80066FFC(mIndTexMtx, (void*)fn_800BE7F0, (void*)fn_800BE7B4, sizeof(J3DIndTexMtx), 3);
        fn_80066FFC(mIndTexCoordScale, (void*)fn_800BE7A8, (void*)fn_800BE76C, sizeof(J3DIndTexCoordScale), 4);
        fn_800D3DB4((J3DIndBlockFull*)this);
    }
    /* 0x08 */ virtual void reset(J3DIndBlockBase* block);
    virtual ~J3DIndBlockFullObj();

    /* 0x04 */ u8 mIndTexStageNum;
    /* 0x05 */ J3DIndTexOrder mIndTexOrder[4];
    /* 0x18 */ J3DIndTexMtx mIndTexMtx[3];
    /* 0x6C */ J3DIndTexCoordScale mIndTexCoordScale[4];
};

struct J3DFogObj {
    J3DFogObj() { fn_800E4910(&mInfo, &lbl_80463510); }
    ~J3DFogObj() {}

    /* 0x00 */ J3DFog mInfo;
};

struct J3DAlphaCompObj {
    J3DAlphaCompObj() : mID(lbl_8053BBE2), mRef0(0), mRef1(0) {}

    /* 0x0 */ u16 mID;
    /* 0x2 */ u8 mRef0;
    /* 0x3 */ u8 mRef1;
};

struct J3DBlendObj {
    J3DBlendObj() : mInfo(lbl_8053BBD4) {}

    /* 0x0 */ J3DBlendInfo mInfo;
};

struct J3DZModeObj {
    J3DZModeObj() : mZModeID(lbl_8053BBE4) {}

    /* 0x0 */ u16 mZModeID;
};

class J3DPEBlockOpaObj : public J3DPEBlock {
public:
    /* 0x08 */ virtual void reset(J3DPEBlock* block);
    virtual ~J3DPEBlockOpaObj();
};

class J3DPEBlockTexEdgeObj : public J3DPEBlock {
public:
    /* 0x08 */ virtual void reset(J3DPEBlock* block);
    virtual ~J3DPEBlockTexEdgeObj();
};

class J3DPEBlockXluObj : public J3DPEBlock {
public:
    /* 0x08 */ virtual void reset(J3DPEBlock* block);
    virtual ~J3DPEBlockXluObj();
};

class J3DPEBlockFogOffObj : public J3DPEBlock {
public:
    J3DPEBlockFogOffObj() { fn_800D3DC0(this); }
    /* 0x08 */ virtual void reset(J3DPEBlock* block);
    virtual ~J3DPEBlockFogOffObj();

    /* 0x4 */ J3DAlphaCompObj mAlphaComp;
    /* 0x8 */ J3DBlendObj mBlend;
    /* 0xC */ J3DZModeObj mZMode;
    /* 0xE */ u8 mZCompLoc;
    /* 0xF */ u8 mDither;
};

class J3DPEBlockFullObj : public J3DPEBlock {
public:
    J3DPEBlockFullObj() { fn_800D3DE4(this); }
    /* 0x08 */ virtual void reset(J3DPEBlock* block);
    virtual ~J3DPEBlockFullObj();

    /* 0x04 */ J3DFogObj mFog;
    /* 0x30 */ J3DAlphaCompObj mAlphaComp;
    /* 0x34 */ J3DBlendObj mBlend;
    /* 0x38 */ J3DZModeObj mZMode;
    /* 0x3A */ u8 mZCompLoc;
    /* 0x3B */ u8 mDither;
    /* 0x3C */ u32 mFogOffset;
};
#pragma cplusplus reset

typedef struct J3DTexGenBlockPatched {
    /* 0x00 */ void* vtbl;
    /* 0x04 */ u32 mTexGenNum;
    /* 0x08 */ J3DTexCoord mTexCoord[8];
    /* 0x38 */ J3DTexMtx* mTexMtx[8];
    /* 0x58 */ u32 unk_0x58;
} J3DTexGenBlockPatched; // size 0x5C

typedef struct J3DTexGenBlockBasic {
    /* 0x00 */ J3DTexGenBlockPatched base;
    /* 0x5C */ J3DNBTScale mNBTScale;
} J3DTexGenBlockBasic; // size 0x6C, also J3DTexGenBlock4

extern J3DNBTScale lbl_8046353C; /* j3dDefaultNBTScaleInfo */
extern u8 lbl_8049B51C[];        /* J3DTexGenBlockBasic's vtable */
extern u8 lbl_8049B588[];        /* J3DTexGenBlock4's vtable */
extern u8 lbl_8049B5F4[];        /* J3DTexGenBlockPatched's vtable */

J3DTexCoord* fn_800BDF28(J3DTexCoord* self);
void fn_800D3660(J3DTexGenBlockPatched* self); /* J3DTexGenBlockPatched::initialize */
void fn_800D3690(J3DTexGenBlockBasic* self);   /* J3DTexGenBlock4::initialize */
void fn_800D36B0(J3DTexGenBlockBasic* self);   /* J3DTexGenBlockBasic::initialize */

#pragma cplusplus on
struct J3DNBTScaleObj {
    J3DNBTScaleObj(const J3DNBTScale& info) {
        mInfo.mbHasScale = info.mbHasScale;
        mInfo.mScale[0] = info.mScale[0];
        mInfo.mScale[1] = info.mScale[1];
        mInfo.mScale[2] = info.mScale[2];
    }

    /* 0x0 */ J3DNBTScale mInfo;
}; // size 0x10

class J3DTexGenBlockPatchedObj : public J3DTexGenBlock {
public:
    J3DTexGenBlockPatchedObj() {
        fn_80066FFC(mTexCoord, (void*)fn_800BDF28, 0, sizeof(J3DTexCoord), 8);
        fn_800D3660((J3DTexGenBlockPatched*)this);
    }
    /* 0x08 */ virtual void reset(J3DTexGenBlock* block);
    virtual ~J3DTexGenBlockPatchedObj();

    /* 0x04 */ u32 mTexGenNum;
    /* 0x08 */ J3DTexCoord mTexCoord[8];
    /* 0x38 */ J3DTexMtx* mTexMtx[8];
    /* 0x58 */ u32 unk_0x58;
}; // size 0x5C

class J3DTexGenBlock4Obj : public J3DTexGenBlockPatchedObj {
public:
    J3DTexGenBlock4Obj() : mNBTScale(lbl_8046353C) { fn_800D3690((J3DTexGenBlockBasic*)this); }
    /* 0x08 */ virtual void reset(J3DTexGenBlock* block);
    virtual ~J3DTexGenBlock4Obj();

    /* 0x5C */ J3DNBTScaleObj mNBTScale;
}; // size 0x6C

class J3DTexGenBlockBasicObj : public J3DTexGenBlockPatchedObj {
public:
    J3DTexGenBlockBasicObj() : mNBTScale(lbl_8046353C) { fn_800D36B0((J3DTexGenBlockBasic*)this); }
    /* 0x08 */ virtual void reset(J3DTexGenBlock* block);
    virtual ~J3DTexGenBlockBasicObj();

    /* 0x5C */ J3DNBTScaleObj mNBTScale;
}; // size 0x6C
#pragma cplusplus reset

typedef struct J3DGXColorS10 {
    /* 0x0 */ s16 r;
    /* 0x2 */ s16 g;
    /* 0x4 */ s16 b;
    /* 0x6 */ s16 a;
} J3DGXColorS10; // size 0x8

typedef struct J3DTevSwapModeTable {
    /* 0x0 */ u8 mIdx;
} J3DTevSwapModeTable; // size 0x1

void fn_800BE2FC(u8* self);                        /* J3DTevSwapModeTable::J3DTevSwapModeTable */
void fn_800BE308(void);                            /* J3DGXColorS10's default constructor */
J3DIndTevStage* fn_800BE30C(J3DIndTevStage* self); /* J3DIndTevStage::J3DIndTevStage */
J3DTevStage* fn_800BE3F0(J3DTevStage* self);       /* J3DTevStage::J3DTevStage */
J3DTevOrder* fn_800BE630(J3DTevOrder* self);       /* J3DTevOrder::J3DTevOrder */
void fn_800D3898(void* self);                      /* J3DTevBlock1::initialize */
void fn_800D38C0(void* self);                      /* J3DTevBlock2::initialize */
void fn_800D39E0(void* self);                      /* J3DTevBlock4::initialize */
void fn_800D3B40(void* self);                      /* J3DTevBlock16::initialize */

#pragma cplusplus on
class J3DTevBlock1Obj : public J3DTevBlock {
public:
    J3DTevBlock1Obj() {
        fn_80066FFC(mTevOrder, (void*)fn_800BE630, 0, sizeof(J3DTevOrder), 1);
        fn_80066FFC(mTevStage, (void*)fn_800BE3F0, 0, sizeof(J3DTevStage), 1);
        fn_80066FFC(mIndTevStage, (void*)fn_800BE30C, 0, sizeof(J3DIndTevStage), 1);
        fn_800D3898(this);
    }
    /* 0x08 */ virtual void reset(J3DTevBlock* block);
    virtual ~J3DTevBlock1Obj();

    /* 0x04 */ u32 mTexNoOffset;
    /* 0x08 */ u16 mTexNo[1];
    /* 0x0A */ J3DTevOrder mTevOrder[1];
    /* 0x0E */ J3DTevStage mTevStage[1];
    /* 0x18 */ J3DIndTevStage mIndTevStage[1];
}; // size 0x1C

class J3DTevBlock2Obj : public J3DTevBlock {
public:
    J3DTevBlock2Obj() {
        fn_80066FFC(mTevOrder, (void*)fn_800BE630, 0, sizeof(J3DTevOrder), 2);
        fn_80066FFC(mTevColor, (void*)fn_800BE308, 0, sizeof(J3DGXColorS10), 4);
        fn_80066FFC(mTevStage, (void*)fn_800BE3F0, 0, sizeof(J3DTevStage), 2);
        fn_80066FFC(mTevKColor, (void*)fn_800BDD1C, 0, sizeof(GXColor), 4);
        fn_80066FFC(mTevSwapModeTable, (void*)fn_800BE2FC, 0, sizeof(J3DTevSwapModeTable), 4);
        fn_80066FFC(mIndTevStage, (void*)fn_800BE30C, 0, sizeof(J3DIndTevStage), 2);
        fn_800D38C0(this);
    }
    /* 0x08 */ virtual void reset(J3DTevBlock* block);
    virtual ~J3DTevBlock2Obj();

    /* 0x04 */ u32 mTexNoOffset;
    /* 0x08 */ u16 mTexNo[2];
    /* 0x0C */ J3DTevOrder mTevOrder[2];
    /* 0x14 */ J3DGXColorS10 mTevColor[4];
    /* 0x34 */ u8 mTevStageNum;
    /* 0x35 */ J3DTevStage mTevStage[2];
    /* 0x45 */ GXColor mTevKColor[4];
    /* 0x55 */ u8 mTevKColorSel[2];
    /* 0x57 */ u8 mTevKAlphaSel[2];
    /* 0x59 */ J3DTevSwapModeTable mTevSwapModeTable[4];
    /* 0x60 */ J3DIndTevStage mIndTevStage[2];
    /* 0x68 */ u32 mTevRegOffset;
}; // size 0x6C

class J3DTevBlock4Obj : public J3DTevBlock {
public:
    J3DTevBlock4Obj() {
        fn_80066FFC(mTevOrder, (void*)fn_800BE630, 0, sizeof(J3DTevOrder), 4);
        fn_80066FFC(mTevStage, (void*)fn_800BE3F0, 0, sizeof(J3DTevStage), 4);
        fn_80066FFC(mTevColor, (void*)fn_800BE308, 0, sizeof(J3DGXColorS10), 4);
        fn_80066FFC(mTevKColor, (void*)fn_800BDD1C, 0, sizeof(GXColor), 4);
        fn_80066FFC(mTevSwapModeTable, (void*)fn_800BE2FC, 0, sizeof(J3DTevSwapModeTable), 4);
        fn_80066FFC(mIndTevStage, (void*)fn_800BE30C, 0, sizeof(J3DIndTevStage), 4);
        fn_800D39E0(this);
    }
    /* 0x08 */ virtual void reset(J3DTevBlock* block);
    virtual ~J3DTevBlock4Obj();

    /* 0x04 */ u32 mTexNoOffset;
    /* 0x08 */ u16 mTexNo[4];
    /* 0x10 */ J3DTevOrder mTevOrder[4];
    /* 0x20 */ u8 mTevStageNum;
    /* 0x21 */ J3DTevStage mTevStage[4];
    /* 0x42 */ J3DGXColorS10 mTevColor[4];
    /* 0x62 */ GXColor mTevKColor[4];
    /* 0x72 */ u8 mTevKColorSel[4];
    /* 0x76 */ u8 mTevKAlphaSel[4];
    /* 0x7A */ J3DTevSwapModeTable mTevSwapModeTable[4];
    /* 0x80 */ J3DIndTevStage mIndTevStage[4];
    /* 0x90 */ u32 mTevRegOffset;
}; // size 0x94

class J3DTevBlock16Obj : public J3DTevBlock {
public:
    J3DTevBlock16Obj() {
        fn_80066FFC(mTevOrder, (void*)fn_800BE630, 0, sizeof(J3DTevOrder), 16);
        fn_80066FFC(mTevStage, (void*)fn_800BE3F0, 0, sizeof(J3DTevStage), 16);
        fn_80066FFC(mTevColor, (void*)fn_800BE308, 0, sizeof(J3DGXColorS10), 4);
        fn_80066FFC(mTevKColor, (void*)fn_800BDD1C, 0, sizeof(GXColor), 4);
        fn_80066FFC(mTevSwapModeTable, (void*)fn_800BE2FC, 0, sizeof(J3DTevSwapModeTable), 4);
        fn_80066FFC(mIndTevStage, (void*)fn_800BE30C, 0, sizeof(J3DIndTevStage), 16);
        fn_800D3B40(this);
    }
    /* 0x08 */ virtual void reset(J3DTevBlock* block);
    virtual ~J3DTevBlock16Obj();

    /* 0x004 */ u32 mTexNoOffset;
    /* 0x008 */ u16 mTexNo[8];
    /* 0x018 */ J3DTevOrder mTevOrder[16];
    /* 0x058 */ u8 mTevStageNum;
    /* 0x059 */ J3DTevStage mTevStage[16];
    /* 0x0DA */ J3DGXColorS10 mTevColor[4];
    /* 0x0FA */ GXColor mTevKColor[4];
    /* 0x10A */ u8 mTevKColorSel[16];
    /* 0x11A */ u8 mTevKAlphaSel[16];
    /* 0x12A */ J3DTevSwapModeTable mTevSwapModeTable[4];
    /* 0x130 */ J3DIndTevStage mIndTevStage[16];
    /* 0x170 */ u32 mTevRegOffset;
}; // size 0x174
#pragma cplusplus reset

/* J3DDrawBuffer and the packets it sorts */
#pragma cplusplus on
class J3DDrawBuffer;

class J3DPacket {
public:
    /* 0x00 vtable */
    /* 0x08 */ virtual int entry(J3DDrawBuffer* buffer);
    /* 0x0C */ virtual void draw();

    void drawClear() {
        mpNextPacket = 0;
        mpFirstChild = 0;
    }

    /* 0x04 */ J3DPacket* mpNextPacket;
    /* 0x08 */ J3DPacket* mpFirstChild;
    /* 0x0C */ void* mpUserData;
}; // size 0x10

class J3DDrawPacket : public J3DPacket {
public:
    enum Flag {
        LOCKED = 0x1
    };

    u32 checkFlag(u32 flag) const { return mFlags & flag; }

    /* 0x10 */ u32 mFlags;
    /* 0x14 */ u8 unk_0x14[0xC];
    /* 0x20 */ J3DDisplayListObj* mpDisplayListObj;
    /* 0x24 */ u8 unk_0x24[4];
}; // size 0x28

class J3DMatPacket : public J3DDrawPacket {
public:
    /* 0x28 */ J3DDrawPacket* mpInitShapePacket;
    /* 0x2C */ J3DPacket* mpShapePacket;
    /* 0x30 */ J3DMaterial* mpMaterial;
    /* 0x34 */ u32 mDiffFlag;
    /* 0x38 */ u32 unk_0x38;
    /* 0x3C */ void* mpMaterialAnm;

    u32 isChanged() const { return mDiffFlag & 0x80000000; }
};

class J3DDrawBuffer {
public:
    typedef void (J3DDrawBuffer::*DrawFunc)() const;

    void calcZRatio() { mZRatio = (mZFar - mZNear) / (f32)mEntryTableSize; }

    /* 0x00 */ J3DPacket** mpBuffer;
    /* 0x04 */ u32 mEntryTableSize;
    /* 0x08 */ u32 mDrawMode;
    /* 0x0C */ u32 mSortMode;
    /* 0x10 */ f32 mZNear;
    /* 0x14 */ f32 mZFar;
    /* 0x18 */ f32 mZRatio;
    /* 0x1C */ f32 (*mpZMtx)[4];
    /* 0x20 */ J3DPacket* mpCallBackPacket;
};

extern "C" {
extern J3DDrawBuffer::DrawFunc lbl_8049A8A0[2];       /* J3DDrawBuffer::drawFuncTable */
void fn_800BC468(J3DPacket* self, J3DPacket* packet); /* J3DPacket::addChildPacket */
void fn_800BC764(J3DMatPacket* self, J3DPacket* packet);           /* J3DMatPacket::addShapePacket */
void fn_800BC784(J3DMatPacket* self);                 /* J3DMatPacket::beginDiff */
u32 fn_800BC7E8(J3DMatPacket* self);                  /* J3DMatPacket::endDiff */
void fn_800BC308(J3DDisplayListObj* self);            /* J3DDisplayListObj::beginDL */
u32 fn_800BC368(J3DDisplayListObj* self);             /* J3DDisplayListObj::endDL */
void fn_800D06F0(u8 texGenNum, u8 colorChanNum, u8 tevStageNum, u8 indTexStageNum, s32 cullMode); /* J3DGDSetGenMode */
void fn_800D0860(u8 texGenNum, u8 tevStageNum, u8 indTexStageNum); /* J3DGDSetGenMode_3Param */
bool fn_800BC848(const J3DMatPacket* self, const J3DMatPacket* other); /* J3DMatPacket::isSame */
void* fn_800844C4(u32 size, s32 alignment);           /* operator new[] */
void fn_800C1EA4(J3DDrawBuffer* self);                /* J3DDrawBuffer::frameInit */
u32 fn_80067334(f64 value);                           /* __cvt_fp2unsigned */
}

static inline f32 J3DCalcZValue(const f32 (*mtx)[4], Vec v) {
    return mtx[2][0] * v.x + mtx[2][1] * v.y + mtx[2][2] * v.z + mtx[2][3];
}
#pragma cplusplus reset

extern u8 lbl_8049BA0C[];
#pragma cplusplus on
extern "C" J3DColorBlock* fn_800BDA0C(u32 flags) {
    J3DColorBlock* block = 0;

    switch ((s32)flags) {
        case 0:
            block = new J3DColorBlockLightOffObj;
            break;
        case 0x40000000:
            block = new J3DColorBlockLightOnObj;
            break;
        case 0x80000000:
            block = new J3DColorBlockAmbientOnObj;
            break;
    }
    return block;
}
#pragma cplusplus reset

HandlerTable* fn_800BDC0C(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049BA0C;
        if (self != NULL) {
            self->vtable = lbl_8049A650;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus on
extern "C" J3DColorChan* fn_800BDC68(J3DColorChan* self) {
    setColorChanInfo(self, lbl_8053BBD8);
    return self;
}
#pragma cplusplus reset
void fn_800BDD1C(void) {

}

void* fn_800BDD20(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_8049A650;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

/* J3DMaterial::createTexGenBlock */
#pragma cplusplus on
extern "C" J3DTexGenBlock* fn_800BDD68(s32 flags) {
    switch (flags) {
        case 0x08000000:
            return new J3DTexGenBlock4Obj;
        case 0:
        default:
            return new J3DTexGenBlockBasicObj;
    }
}
#pragma cplusplus reset
extern u8 lbl_8049B5F4[];
HandlerTable* fn_800BDECC(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049B5F4;
        if (self != NULL) {
            self->vtable = lbl_8049A5E4;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

J3DTexCoord* fn_800BDF28(J3DTexCoord* self) {
    self->mInfo = lbl_80463450[0];
    self->mTexMtxReg = self->mInfo.mTexGenMtx;
    return self;
}

extern u8 lbl_8049A5E4[];
void* fn_800BDF40(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_8049A5E4;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus on
extern "C" J3DTevBlock* fn_800BDF88(s32 tevStageNum) {
    J3DTevBlock* block = 0;

    if (tevStageNum <= 1) {
        block = new J3DTevBlock1Obj;
    } else if (tevStageNum == 2) {
        block = new J3DTevBlock2Obj;
    } else if (tevStageNum <= 4) {
        block = new J3DTevBlock4Obj;
    } else if (tevStageNum <= 16) {
        block = new J3DTevBlock16Obj;
    }
    return block;
}
#pragma cplusplus reset

void fn_800BE2FC(u8 *arg0) {
    extern u8 lbl_8053BBE0;
    *arg0 = lbl_8053BBE0;
}

void fn_800BE308(void) {

}

J3DIndTevStage* fn_800BE30C(J3DIndTevStage* self) {
    self->mInfo = 0;
    J3DIndTevStage_setInfo(self, &lbl_80463504);
    return self;
}

J3DTevStage* fn_800BE3F0(J3DTevStage* self) {
    fn_800BE458(self, &lbl_804634F0);
    J3DTevStage_setTevSwapModeInfo(self, &lbl_8053BBCC);
    return self;
}

#pragma cplusplus on
void fn_800BE458(void *arg0, void *arg1) {
    u8 temp_r0;
    u8 temp_r12;
    u8 temp_r6;

    temp_r6 = M2C_FIELD(arg1, u8 *, 5);
    M2C_FIELD(arg0, u8 *, 1) = (u8) ((M2C_FIELD(arg0, u8 *, 1) & 0xFFFFFFFB) | ((temp_r6 * 4) & 0x3FC));
    if (temp_r6 <= 1U) {
        M2C_FIELD(arg0, u8 *, 1) = (u8) ((M2C_FIELD(arg0, u8 *, 1) & 0xFFFFFFCF) | ((M2C_FIELD(arg1, u8 *, 7) * 0x10) & 0xFF0));
        M2C_FIELD(arg0, u8 *, 1) = (u8) ((M2C_FIELD(arg0, u8 *, 1) & 0xFFFFFFFC) | M2C_FIELD(arg1, u8 *, 6));
    } else {
        M2C_FIELD(arg0, u8 *, 1) = (u8) ((M2C_FIELD(arg0, u8 *, 1) & ~0x30) | ((temp_r6 << 3) & 0x30));
        M2C_FIELD(arg0, u8 *, 1) = (u8) ((M2C_FIELD(arg0, u8 *, 1) & 0xFFFFFFFC) | 3);
    }
    temp_r12 = M2C_FIELD(arg1, u8 *, 0xC);
    temp_r0 = M2C_FIELD(arg1, u8 *, 0xE);
    M2C_FIELD(arg0, u8 *, 1) = (u8) ((M2C_FIELD(arg0, u8 *, 1) & 0xFFFFFFF7) | ((M2C_FIELD(arg1, u8 *, 8) * 8) & 0x7F8));
    M2C_FIELD(arg0, u8 *, 1) = (u8) (((M2C_FIELD(arg1, u8 *, 9) << 6) & 0x3FC0 & ~0x3F) | (M2C_FIELD(arg0, u8 *, 1) & 0x3F));
    M2C_FIELD(arg0, s8 *, 2) = (s8) ((M2C_FIELD(arg1, u8 *, 1) * 0x10) | M2C_FIELD(arg1, u8 *, 2));
    M2C_FIELD(arg0, s8 *, 3) = (s8) ((M2C_FIELD(arg1, u8 *, 3) * 0x10) | M2C_FIELD(arg1, u8 *, 4));
    M2C_FIELD(arg0, u8 *, 6) = (u8) (((M2C_FIELD(arg1, u8 *, 0xA) << 5) & ~0x1F) | (M2C_FIELD(arg0, u8 *, 6) & 0x1F));
    M2C_FIELD(arg0, u8 *, 6) = (u8) ((M2C_FIELD(arg0, u8 *, 6) & 0xFFFFFFE3) | ((M2C_FIELD(arg1, u8 *, 0xB) * 4) & 0x3FC));
    M2C_FIELD(arg0, u8 *, 6) = (u8) ((M2C_FIELD(arg0, u8 *, 6) & 0xFFFFFFFC) | ((temp_r12 >> 1U) & 0x7F));
    M2C_FIELD(arg0, u8 *, 7) = (u8) (((temp_r12 << 7) & 0x7F80 & ~0x7F) | (M2C_FIELD(arg0, u8 *, 7) & 0x7F));
    M2C_FIELD(arg0, u8 *, 7) = (u8) ((M2C_FIELD(arg0, u8 *, 7) & 0xFFFFFF8F) | ((M2C_FIELD(arg1, u8 *, 0xD) * 0x10) & 0xFF0));
    M2C_FIELD(arg0, u8 *, 5) = (u8) ((M2C_FIELD(arg0, u8 *, 5) & 0xFFFFFFFB) | ((temp_r0 * 4) & 0x3FC));
    if (temp_r0 <= 1U) {
        M2C_FIELD(arg0, u8 *, 5) = (u8) ((M2C_FIELD(arg0, u8 *, 5) & 0xFFFFFFFC) | M2C_FIELD(arg1, u8 *, 0xF));
        M2C_FIELD(arg0, u8 *, 5) = (u8) ((M2C_FIELD(arg0, u8 *, 5) & 0xFFFFFFCF) | ((M2C_FIELD(arg1, u8 *, 0x10) * 0x10) & 0xFF0));
    } else {
        M2C_FIELD(arg0, u8 *, 5) = (u8) ((M2C_FIELD(arg0, u8 *, 5) & ~0x30) | ((temp_r0 << 3) & 0x30));
        M2C_FIELD(arg0, u8 *, 5) = (u8) ((M2C_FIELD(arg0, u8 *, 5) & 0xFFFFFFFC) | 3);
    }
    M2C_FIELD(arg0, u8 *, 5) = (u8) ((M2C_FIELD(arg0, u8 *, 5) & 0xFFFFFFF7) | ((M2C_FIELD(arg1, u8 *, 0x11) * 8) & 0x7F8));
    M2C_FIELD(arg0, u8 *, 5) = (u8) (((M2C_FIELD(arg1, u8 *, 0x12) << 6) & 0x3FC0 & ~0x3F) | (M2C_FIELD(arg0, u8 *, 5) & 0x3F));
}
#pragma cplusplus reset
J3DTevOrder* fn_800BE630(J3DTevOrder* self) {
    *self = lbl_8053BBB4;
    return self;
}

extern u8 lbl_8049B930[];
void* fn_800BE63C(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_8049B930;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus on
extern "C" J3DIndBlockBase* fn_800BE684(s32 flags) {
    if (flags != 0) {
        return new J3DIndBlockFullObj;
    }
    return new J3DIndBlockNullObj;
}
#pragma cplusplus reset
J3DIndTexCoordScale* fn_800BE76C(J3DIndTexCoordScale* self, s16 shouldDelete) {
    if (self != NULL) {
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

J3DIndTexCoordScale* fn_800BE7A8(J3DIndTexCoordScale* self) {
    *self = lbl_8053BBC4;
    return self;
}

J3DIndTexMtx* fn_800BE7B4(J3DIndTexMtx* self, s16 shouldDelete) {
    if (self != NULL) {
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

J3DIndTexMtx* fn_800BE7F0(J3DIndTexMtx* self) {
    fn_800E48EC(self, &lbl_804634D4);
    return self;
}

J3DIndTexOrder* fn_800BE828(J3DIndTexOrder* self) {
    *self = lbl_8053BBB8;
    return self;
}

J3DIndBlock* fn_800BE834(J3DIndBlock* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtbl = &lbl_8049A598;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus on
extern "C" J3DPEBlock* fn_800BE87C(u32 peFlag, u32 materialMode) {
    J3DPEBlock* block = 0;

    if (peFlag == 0) {
        if (materialMode & 1) {
            return new J3DPEBlockOpaObj;
        } else if (materialMode & 2) {
            return new J3DPEBlockTexEdgeObj;
        } else if (materialMode & 4) {
            return new J3DPEBlockXluObj;
        }
    }

    if (peFlag == 0x10000000) {
        block = new J3DPEBlockFullObj;
    } else if (peFlag == 0x20000000) {
        block = new J3DPEBlockFogOffObj;
    }
    return block;
}
#pragma cplusplus reset
extern u8 lbl_8049A4D0[];
void* fn_800BEA24(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_8049A4D0;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

s32 fn_800BEA6C(s32 flags) {
    s32 size = 0;

    switch (flags) {
        case 0:
            size = 0x20;
            break;
        case 0x40000000:
            size = 0x4C;
            break;
        case 0x80000000:
            size = 0x28;
            break;
    }
    return size;
}

s32 fn_800BEABC(s32 flags) {
    switch (flags) {
        case 0x08000000:
            return 0x6C;
        case 0:
        default:
            return 0x6C;
    }
}

s32 fn_800BEAE8(s32 tevStageNum) {
    s32 size = 0;

    if (tevStageNum <= 1) {
        size = 0x1C;
    } else if (tevStageNum == 2) {
        size = 0x6C;
    } else if (tevStageNum <= 4) {
        size = 0x94;
    } else if (tevStageNum <= 16) {
        size = 0x174;
    }
    return size;
}

s32 fn_800BEB30(s32 flags) {
    if (flags != 0) {
        return 0x7C;
    }
    return 4;
}

u32 fn_800BEB44(u32 peFlag, u32 materialMode) {
    u32 size = 0;

    if (peFlag == 0) {
        if (materialMode & 1) {
            size = 4;
        } else if (materialMode & 2) {
            size = 4;
        } else if (materialMode & 4) {
            size = 4;
        }
    } else if (peFlag == 0x10000000) {
        size = 0x40;
    } else if (peFlag == 0x20000000) {
        size = 0x10;
    }
    return size;
}

void fn_800BEBAC(J3DMaterial* self) {
    self->mShape = NULL;
    self->mNext = NULL;
    self->mJoint = NULL;
    self->mMaterialMode = 1;
    self->mIndex = 0xFFFF;
    self->mInvalid = 0;
    self->mDiffFlag = 0;
    self->mColorBlock = NULL;
    self->mTexGenBlock = NULL;
    self->mTevBlock = NULL;
    self->mIndBlock = NULL;
    self->mPEBlock = NULL;
    self->mpOrigMaterial = NULL;
    self->mpMaterialAnm = NULL;
    self->mSharedDLObj = NULL;
}

/* J3DMaterial::countDLSize */
#pragma cplusplus on
extern "C" u32 fn_800BEBFC(J3DMaterial* self) {
    return (self->mColorBlock->countDLSize() + self->mTexGenBlock->countDLSize() + self->mTevBlock->countDLSize()
            + self->mIndBlock->countDLSize() + self->mPEBlock->countDLSize() + 0x1F) & ~0x1F;
}
#pragma cplusplus reset

s32 fn_800BECB8(void) {
    return 0;
}

s32 fn_800BECC0(void) {
    return 0;
}

s32 fn_800BECC8(void) {
    return 0;
}

s32 fn_800BECD0(void) {
    return 0;
}

s32 fn_800BECD8(void) {
    return 0;
}

void fn_800BECE0(void) {

}

s32 fn_800BECE4(void) {
    return 2;
}

s32 fn_800BECEC(void) {
    return 0;
}

s32 fn_800BECF4(void) {
    return 0;
}

void fn_800BECFC(void) {

}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_800BED00(J3DMaterial* self) {
    if (!lbl_80536C50.mMatPacket->checkFlag(J3DDrawPacket::LOCKED)) {
        lbl_80536C50.mMatPacket->mDiffFlag = self->mDiffFlag;

        J3DDisplayListObj* dlObj = lbl_80536C50.mMatPacket->mpDisplayListObj;

        fn_800BC308(dlObj);
        self->mTevBlock->load();
        self->mIndBlock->load();
        self->mPEBlock->load();
        fn_800D06F0(self->mTexGenBlock->getTexGenNum(), self->mColorBlock->getColorChanNum(),
                    self->mTevBlock->getTevStageNum(), self->mIndBlock->getIndTexStageNum(),
                    self->mColorBlock->getCullMode());
        self->mTexGenBlock->load();
        self->mColorBlock->load();
        J3DGDSetNumChans(self->mColorBlock->getColorChanNum());
        J3DGDSetNumTexGens(self->mTexGenBlock->getTexGenNum());
        fn_800BC368(dlObj);
    }
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_800BEFF8(J3DMaterial* self) {
    J3DDisplayListObj* dlObj = self->mSharedDLObj;

    fn_800BC308(dlObj);
    self->mTevBlock->load();
    self->mIndBlock->load();
    self->mPEBlock->load();
    fn_800D06F0(self->mTexGenBlock->getTexGenNum(), self->mColorBlock->getColorChanNum(),
                self->mTevBlock->getTevStageNum(), self->mIndBlock->getIndTexStageNum(),
                self->mColorBlock->getCullMode());
    self->mTexGenBlock->load();
    self->mColorBlock->load();
    J3DGDSetNumChans(self->mColorBlock->getColorChanNum());
    J3DGDSetNumTexGens(self->mTexGenBlock->getTexGenNum());
    fn_800BC368(dlObj);
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800BF2CC(J3DMaterial* self) {
    lbl_80536C50.mMaterialMode = self->mMaterialMode;
    if (lbl_80536C50.mFlags & 2) {
        return;
    }
    fn_800C1978(self->mTexGenBlock->getNBTScale());
}
#pragma cplusplus reset

s32 fn_800BF31C(void) {
    return 0;
}

#pragma cplusplus on
extern "C" void fn_800BF324(J3DMaterial* self) {
    lbl_80536C50.mMaterialMode = self->mMaterialMode;
    if (lbl_80536C50.mFlags & 2) {
        return;
    }
    fn_800BC2DC(self->mSharedDLObj);
    fn_800C1978(self->mTexGenBlock->getNBTScale());
}

#pragma cplusplus on
extern "C" void fn_800BF388(J3DMaterial* self) {
    lbl_80536C50.mMatPacket->mDiffFlag = self->mDiffFlag;
    fn_800BC3C4(lbl_80536C50.mMatPacket->mpDisplayListObj);
    self->mTevBlock->unkVirtual_0x28();
    self->mColorBlock->unkVirtual_0x10();
    self->mTexGenBlock->unkVirtual_0x20();
    fn_800BC424(lbl_80536C50.mMatPacket->mpDisplayListObj);
}
#pragma cplusplus reset

#pragma cplusplus reset

void fn_800BF420(void) {

}

void fn_800BF424(void) {

}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_800BF428(J3DMaterial* self, u32 diffFlags) {
    if (lbl_80536C50.mMatPacket->mpInitShapePacket->mpDisplayListObj != NULL) {
        fn_800BC784(lbl_80536C50.mMatPacket);
        self->mTevBlock->diff(diffFlags);
        self->mIndBlock->diff(diffFlags);
        self->mPEBlock->diff(diffFlags);
        if (diffFlags & 0x02000000) {
            fn_800D0860(self->mTexGenBlock->getTexGenNum(), self->mTevBlock->getTevStageNum(),
                        self->mIndBlock->getIndTexStageNum());
            J3DGDSetNumTexGens(self->mTexGenBlock->getTexGenNum());
        }
        self->mTexGenBlock->diff(diffFlags);
        self->mColorBlock->diff(diffFlags);
        fn_800BC7E8(lbl_80536C50.mMatPacket);
    }
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

void fn_800BF624(void) {

}

void fn_800BF628(void) {

}

#pragma cplusplus on
extern "C" void fn_800BF62C(J3DMaterial* self, const f32 (*mtx)[4]) {
    if (lbl_80536C50.mFlags & 0x40000000) {
        self->mTexGenBlock->unkVirtual_0x14(mtx);
    } else {
        self->mTexGenBlock->unkVirtual_0x0C(mtx);
    }
    fn_800BF718(self);
    fn_800BF700(self);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800BF6A4(J3DMaterial* self, const f32 (*mtx)[4]) {
    if (lbl_80536C50.mFlags & 0x40000000) {
        self->mTexGenBlock->calcPostTexMtx(mtx);
    } else {
        self->mTexGenBlock->calc(mtx);
    }
}
#pragma cplusplus reset

void fn_800BF700(J3DMaterial* self) {
    J3DShape* shape = self->mShape;

    shape->mCurrentMtx.mMtxIdxRegA = self->mCurrentMtx.mMtxIdxRegA;
    shape->mCurrentMtx.mMtxIdxRegB = self->mCurrentMtx.mMtxIdxRegB;
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_800BF718(J3DMaterial* self) {
    if (!(lbl_80536C50.mFlags & 0x40000000)) {
        self->mCurrentMtx.setCurrentTexMtx(
            self->getTexCoord(0)->getTexGenMtx(), self->getTexCoord(1)->getTexGenMtx(),
            self->getTexCoord(2)->getTexGenMtx(), self->getTexCoord(3)->getTexGenMtx(),
            self->getTexCoord(4)->getTexGenMtx(), self->getTexCoord(5)->getTexGenMtx(),
            self->getTexCoord(6)->getTexGenMtx(), self->getTexCoord(7)->getTexGenMtx());
    } else {
        self->mCurrentMtx.setCurrentTexMtx(
            self->getTexCoord(0)->getTexMtxReg(), self->getTexCoord(1)->getTexMtxReg(),
            self->getTexCoord(2)->getTexMtxReg(), self->getTexCoord(3)->getTexMtxReg(),
            self->getTexCoord(4)->getTexMtxReg(), self->getTexCoord(5)->getTexMtxReg(),
            self->getTexCoord(6)->getTexMtxReg(), self->getTexCoord(7)->getTexMtxReg());
    }
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

s32 fn_800BF9AC(void) {
    return 0;
}

void fn_800BF9B4(void) {

}

void fn_800BF9B8(void) {

}

void fn_800BF9BC(void) {

}

void fn_800BF9C0(void) {

}

void fn_800BF9C4(void) {

}

#pragma cplusplus on
extern "C" void fn_800BF9C8(J3DMaterial* self) {
    if ((~self->mDiffFlag & 0x80000000) == 0) {
        self->mDiffFlag &= ~0x80000000;
        self->mMaterialMode = self->mpOrigMaterial->mMaterialMode;
        self->mInvalid = self->mpOrigMaterial->mInvalid;
        self->mpMaterialAnm = NULL;
        J3DMaterial_copy(self, self->mpOrigMaterial);
    }
}
#pragma cplusplus reset

void fn_800BFAAC(J3DMaterial* self) {
    if ((self->mDiffFlag & 0xC0000000) == 0) {
        self->mDiffFlag |= 0x80000000;
        self->mpMaterialAnm = NULL;
    }
}

s32 fn_800BFACC(J3DMaterial* self, u32 maxSize) {
    if (self->mSharedDLObj == NULL) {
        s32 error;
        J3DDisplayListObj* dlObj = fn_80084370(sizeof(J3DDisplayListObj));
        if (dlObj != NULL) {
            dlObj->mpDisplayList[0] = NULL;
            dlObj->mpDisplayList[1] = NULL;
            dlObj->mSize = 0;
            dlObj->mMaxSize = 0;
        }
        self->mSharedDLObj = dlObj;
        if (self->mSharedDLObj == NULL) {
            return 4;
        }
        error = fn_800BC19C(self->mSharedDLObj, maxSize);
        if (error != 0) {
            return error;
        }
    }
    return 0;
}

s32 fn_800BC1FC(J3DDisplayListObj* self, u32 maxSize); /* J3DDisplayListObj::newDisplayList */
s32 fn_800BFB60(J3DMaterial* self, u32 maxSize) {
    if (self->mSharedDLObj == NULL) {
        s32 error;
        J3DDisplayListObj* dlObj = fn_80084370(sizeof(J3DDisplayListObj));
        if (dlObj != NULL) {
            dlObj->mpDisplayList[0] = NULL;
            dlObj->mpDisplayList[1] = NULL;
            dlObj->mSize = 0;
            dlObj->mMaxSize = 0;
        }
        self->mSharedDLObj = dlObj;
        if (self->mSharedDLObj == NULL) {
            return 4;
        }
        error = fn_800BC1FC(self->mSharedDLObj, maxSize);
        if (error != 0) {
            return error;
        }
    }
    return 0;
}

void fn_800BFBF4(J3DMaterial* self) {
    self->mShape = NULL;
    self->mNext = NULL;
    self->mJoint = NULL;
    self->mMaterialMode = 1;
    self->mIndex = 0xFFFF;
    self->mInvalid = 0;
    self->mDiffFlag = 0;
    self->mColorBlock = NULL;
    self->mTexGenBlock = NULL;
    self->mTevBlock = NULL;
    self->mIndBlock = NULL;
    self->mPEBlock = NULL;
    self->mpOrigMaterial = NULL;
    self->mpMaterialAnm = NULL;
    self->mSharedDLObj = NULL;
}

void fn_800BFC44(void) {

}

void fn_800BFC48(void) {

}

void fn_800BFC4C(J3DMaterial* self) {
    lbl_80536C50.mMaterialMode = self->mMaterialMode;
    if (lbl_80536C50.mFlags & 2) {
        return;
    }
}

void fn_800BFC68(J3DMaterial* self) {
    lbl_80536C50.mMaterialMode = self->mMaterialMode;
    if (lbl_80536C50.mFlags & 2) {
        return;
    }
    fn_800BC2DC(self->mSharedDLObj);
}

void fn_800BFCA8(void) {

}

void fn_800BFCAC(void) {

}

void fn_800BFCB0(J3DMaterial* self) {
    self->mShape = NULL;
    self->mNext = NULL;
    self->mJoint = NULL;
    self->mMaterialMode = 1;
    self->mIndex = 0xFFFF;
    self->mInvalid = 0;
    self->mDiffFlag = 0;
    self->mColorBlock = NULL;
    self->mTexGenBlock = NULL;
    self->mTevBlock = NULL;
    self->mIndBlock = NULL;
    self->mPEBlock = NULL;
    self->mpOrigMaterial = NULL;
    self->mpMaterialAnm = NULL;
    self->mSharedDLObj = NULL;
}

void fn_800BFD00(void) {

}

void fn_800BFD04(void) {

}

void fn_800BFD08(J3DMaterial* self) {
    lbl_80536C50.mMaterialMode = self->mMaterialMode;
    if (lbl_80536C50.mFlags & 2) {
        return;
    }
}

void fn_800BFD24(J3DMaterial* self) {
    lbl_80536C50.mMaterialMode = self->mMaterialMode;
    if (lbl_80536C50.mFlags & 2) {
        return;
    }
    fn_800BC2DC(self->mSharedDLObj);
}

void fn_800BFD64(void) {

}

void fn_800BFD68(void) {

}

void fn_800BFD6C(void) {

}

void fn_800BFD70(void) {

}

void fn_800BFD74(void) {

}

void fn_800BFD78(void) {

}

void fn_800BFD7C(void) {

}

void fn_800BFD80(void) {

}

void fn_800BFD84(void) {

}

void fn_800BFD88(void) {

}

s32 fn_800BFD8C(void) {
    return 0;
}

void fn_800BFD94(void) {

}

void fn_800BFD98(void) {

}

s32 fn_800BFD9C(void) {
    return 0;
}

void fn_800BFDA4(void) {

}

void fn_800BFDA8(void) {

}

s32 fn_800BFDAC(void) {
    return 0;
}

void fn_800BFDB4(void) {

}

void fn_800BFDB8(void) {

}

s32 fn_800BFDBC(void) {
    return 0;
}

void fn_800BFDC4(void) {

}

void fn_800BFDC8(void) {

}

s32 fn_800BFDCC(void) {
    return 0;
}

void fn_800BFDD4(void) {

}

void fn_800BFDD8(void) {

}

s32 fn_800BFDDC(void) {
    return 0;
}

s32 fn_800BFDE4(void) {
    return 0;
}

void fn_800BFDEC(void) {

}

void fn_800BFDF0(void) {

}

void fn_800BFDF4(void) {

}

void fn_800BFDF8(void) {

}

s32 fn_800BFDFC(void) {
    return 0x49424C4E;
}

J3DIndBlock* fn_800BFE08(J3DIndBlock* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtbl = &lbl_8049A54C;
        if (self != NULL) {
            self->vtbl = &lbl_8049A598;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_800BFE64(void) {

}

void fn_800BFE68(void) {

}

void fn_800BFE6C(void) {

}

s32 fn_800BFE70(void) {
    return 0;
}

void fn_800BFE78(void) {

}

void fn_800BFE7C(void) {

}

s32 fn_800BFE80(void) {
    return 0;
}

void fn_800BFE88(void) {

}

void fn_800BFE8C(void) {

}

s32 fn_800BFE90(void) {
    return 0;
}

void fn_800BFE98(void) {

}

void fn_800BFE9C(void) {

}

void fn_800BFEA0(void) {

}

void fn_800BFEA4(void) {

}

s32 fn_800BFEA8(void) {
    return 0;
}

void fn_800BFEB0(void) {

}

void fn_800BFEB4(void) {

}

s32 fn_800BFEB8(void) {
    return 0;
}

void fn_800BFEC0(void) {

}

void fn_800BFEC4(void) {

}

void fn_800BFEC8(void) {

}

void fn_800BFECC(void) {

}

void fn_800BFED0(void) {

}

void fn_800BFED4(void) {

}

void fn_800BFED8(void) {

}

s32 fn_800BFEDC(void) {
    return 0;
}

void fn_800BFEE4(void) {

}

void fn_800BFEE8(void) {

}

s32 fn_800BFEEC(void) {
    return 0;
}

void fn_800BFEF4(void) {

}

void fn_800BFEF8(void) {

}

void fn_800BFEFC(void) {

}

void fn_800BFF00(void) {

}

s32 fn_800BFF04(void) {
    return 0;
}

void fn_800BFF0C(void) {

}

s32 fn_800BFF10(void) {
    return 0;
}

void fn_800BFF18(void) {

}

void fn_800BFF1C(void) {

}

s32 fn_800BFF20(void) {
    return 0;
}

s32 fn_800BFF28(void) {
    return 0;
}

void fn_800BFF30(void) {

}

void fn_800BFF34(void) {

}

void fn_800BFF38(const J3DLightInfo* self, u32 lightNo) {
    u32 light;

    GDOverflowCheck(0x48);
    light = 1 << lightNo;
    fn_800D0DE4(light, self->mLightPosition.x, self->mLightPosition.y, self->mLightPosition.z);
    fn_800D09BC(light, self->mCosAtten.x, self->mCosAtten.y, self->mCosAtten.z, self->mDistAtten.x,
                self->mDistAtten.y, self->mDistAtten.z);
    fn_800D0CD4(light, self->mColor);
    fn_800D0FD0(light, self->mLightDirection.x, self->mLightDirection.y, self->mLightDirection.z);
}

void fn_800C051C(const J3DTexMtx* self, u32 idx) {
    if (lbl_80536C50.mFlags & 0x40000000) {
        fn_800C0B3C(self, idx);
    } else {
        fn_800C0558(self, idx);
    }
}

void fn_800C0558(const J3DTexMtx* self, u32 idx) {
    GDOverflowCheck(0x35);
    fn_800C05BC(self->mMtx, idx * 3 + 30, self->mTexMtxInfo.mProjection);
}

void fn_800C05BC(const f32 (*mtx)[4], u32 id, s32 type) {
    u16 addr = id * 4;
    u8 count = type == 1 ? 8 : 12;

    GDWriteXFCmdHdr(addr, count);
    GDWrite_f32(mtx[0][0]);
    GDWrite_f32(mtx[0][1]);
    GDWrite_f32(mtx[0][2]);
    GDWrite_f32(mtx[0][3]);
    GDWrite_f32(mtx[1][0]);
    GDWrite_f32(mtx[1][1]);
    GDWrite_f32(mtx[1][2]);
    GDWrite_f32(mtx[1][3]);
    if (type == 0) {
        GDWrite_f32(mtx[2][0]);
        GDWrite_f32(mtx[2][1]);
        GDWrite_f32(mtx[2][2]);
        GDWrite_f32(mtx[2][3]);
    }
}

void fn_800C0B3C(const J3DTexMtx* self, u32 idx) {
    GDOverflowCheck(0x35);
    fn_800C0B9C(self->mMtx, idx * 3 + 0x40);
}

void fn_800C1128(J3DTexMtx* self, const f32 (*mtx)[4]); /* J3DTexMtx::calcTexMtx */

void fn_800C1108(J3DTexMtx* self, const f32 (*mtx)[4]) {
    fn_800C1128(self, mtx);
}

void fn_800C1128(J3DTexMtx* self, const f32 (*mtx)[4]) {
    f32 texMtx[4][4];
    f32 srtMtx[4][4];
    u32 mode = self->mTexMtxInfo.mInfo & 0x3F;
    u32 maya = (self->mTexMtxInfo.mInfo >> 7) & 1;

    switch (mode) {
    case 8:
    case 9:
    case 11:
        if (maya == 0) {
            fn_800BBC3C(&self->mTexMtxInfo.mSRT, &self->mTexMtxInfo.mCenter, srtMtx);
        } else if (maya == 1) {
            fn_800BBD94(&self->mTexMtxInfo.mSRT, srtMtx);
        }
        fn_800468F8(srtMtx, lbl_8049A6D8, srtMtx);
        fn_800BBF9C(srtMtx, self->mTexMtxInfo.mEffectMtx, texMtx);
        fn_800468F8(texMtx, mtx, self->mMtx);
        break;
    case 7:
        if (maya == 0) {
            fn_800BBC3C(&self->mTexMtxInfo.mSRT, &self->mTexMtxInfo.mCenter, texMtx);
        } else if (maya == 1) {
            fn_800BBD94(&self->mTexMtxInfo.mSRT, texMtx);
        }
        fn_800468F8(texMtx, lbl_8049A6D8, texMtx);
        fn_800468F8(texMtx, mtx, self->mMtx);
        break;
    case 10:
        if (maya == 0) {
            fn_800BBCE8(&self->mTexMtxInfo.mSRT, &self->mTexMtxInfo.mCenter, srtMtx);
        } else if (maya == 1) {
            fn_800BBE3C(&self->mTexMtxInfo.mSRT, srtMtx);
        }
        fn_800468F8(srtMtx, lbl_8049A708, srtMtx);
        fn_800BBF9C(srtMtx, self->mTexMtxInfo.mEffectMtx, texMtx);
        fn_800468F8(texMtx, mtx, self->mMtx);
        break;
    case 6:
        if (maya == 0) {
            fn_800BBCE8(&self->mTexMtxInfo.mSRT, &self->mTexMtxInfo.mCenter, texMtx);
        } else if (maya == 1) {
            fn_800BBE3C(&self->mTexMtxInfo.mSRT, texMtx);
        }
        fn_800468F8(texMtx, lbl_8049A708, texMtx);
        fn_800468F8(texMtx, mtx, self->mMtx);
        break;
    case 1:
        if (maya == 0) {
            fn_800BBCE8(&self->mTexMtxInfo.mSRT, &self->mTexMtxInfo.mCenter, texMtx);
        } else if (maya == 1) {
            fn_800BBE3C(&self->mTexMtxInfo.mSRT, texMtx);
        }
        fn_800468F8(texMtx, mtx, self->mMtx);
        break;
    case 2:
    case 3:
    case 5:
        if (maya == 0) {
            fn_800BBCE8(&self->mTexMtxInfo.mSRT, &self->mTexMtxInfo.mCenter, srtMtx);
        } else if (maya == 1) {
            fn_800BBE3C(&self->mTexMtxInfo.mSRT, srtMtx);
        }
        fn_800BBF9C(srtMtx, self->mTexMtxInfo.mEffectMtx, texMtx);
        fn_800468F8(texMtx, mtx, self->mMtx);
        break;
    case 4:
        if (maya == 0) {
            fn_800BBCE8(&self->mTexMtxInfo.mSRT, &self->mTexMtxInfo.mCenter, srtMtx);
        } else if (maya == 1) {
            fn_800BBE3C(&self->mTexMtxInfo.mSRT, srtMtx);
        }
        fn_800BBF9C(srtMtx, self->mTexMtxInfo.mEffectMtx, self->mMtx);
        break;
    case 0:
    default:
        if (maya == 0) {
            fn_800BBCE8(&self->mTexMtxInfo.mSRT, &self->mTexMtxInfo.mCenter, self->mMtx);
        } else if (maya == 1) {
            fn_800BBE3C(&self->mTexMtxInfo.mSRT, self->mMtx);
        }
        break;
    }
}

void fn_800C1414(J3DTexMtx* self, const f32 (*mtx)[4]) {
    f32 texMtx[4][4];
    f32 srtMtx[4][4];
    u32 mode = self->mTexMtxInfo.mInfo & 0x3F;
    u32 maya = (self->mTexMtxInfo.mInfo >> 7) & 1;

    switch (mode) {
    case 8:
    case 11:
        if (maya == 0) {
            fn_800BBC3C(&self->mTexMtxInfo.mSRT, &self->mTexMtxInfo.mCenter, srtMtx);
        } else if (maya == 1) {
            fn_800BBD94(&self->mTexMtxInfo.mSRT, srtMtx);
        }
        fn_800468F8(srtMtx, lbl_8049A768, srtMtx);
        fn_800BBF9C(srtMtx, self->mTexMtxInfo.mEffectMtx, texMtx);
        fn_800468F8(texMtx, mtx, self->mMtx);
        break;
    case 9:
        if (maya == 0) {
            fn_800BBC3C(&self->mTexMtxInfo.mSRT, &self->mTexMtxInfo.mCenter, srtMtx);
        } else if (maya == 1) {
            fn_800BBD94(&self->mTexMtxInfo.mSRT, srtMtx);
        }
        fn_800468F8(srtMtx, lbl_8049A768, srtMtx);
        fn_800BBF9C(srtMtx, self->mTexMtxInfo.mEffectMtx, self->mMtx);
        break;
    case 7:
        if (maya == 0) {
            fn_800BBC3C(&self->mTexMtxInfo.mSRT, &self->mTexMtxInfo.mCenter, texMtx);
        } else if (maya == 1) {
            fn_800BBD94(&self->mTexMtxInfo.mSRT, texMtx);
        }
        fn_800468F8(texMtx, lbl_8049A768, self->mMtx);
        break;
    case 10:
        if (maya == 0) {
            fn_800BBCE8(&self->mTexMtxInfo.mSRT, &self->mTexMtxInfo.mCenter, srtMtx);
        } else if (maya == 1) {
            fn_800BBE3C(&self->mTexMtxInfo.mSRT, srtMtx);
        }
        fn_800468F8(srtMtx, lbl_8049A798, srtMtx);
        fn_800BBF9C(srtMtx, self->mTexMtxInfo.mEffectMtx, texMtx);
        fn_800468F8(texMtx, mtx, self->mMtx);
        break;
    case 6:
        if (maya == 0) {
            fn_800BBCE8(&self->mTexMtxInfo.mSRT, &self->mTexMtxInfo.mCenter, texMtx);
        } else if (maya == 1) {
            fn_800BBE3C(&self->mTexMtxInfo.mSRT, texMtx);
        }
        fn_800468F8(texMtx, lbl_8049A798, self->mMtx);
        break;
    case 1:
        if (maya == 0) {
            fn_800BBCE8(&self->mTexMtxInfo.mSRT, &self->mTexMtxInfo.mCenter, self->mMtx);
        } else if (maya == 1) {
            fn_800BBE3C(&self->mTexMtxInfo.mSRT, self->mMtx);
        }
        break;
    case 2:
    case 5:
        if (maya == 0) {
            fn_800BBCE8(&self->mTexMtxInfo.mSRT, &self->mTexMtxInfo.mCenter, srtMtx);
        } else if (maya == 1) {
            fn_800BBE3C(&self->mTexMtxInfo.mSRT, srtMtx);
        }
        fn_800BBF9C(srtMtx, self->mTexMtxInfo.mEffectMtx, texMtx);
        fn_800468F8(texMtx, mtx, self->mMtx);
        break;
    case 3:
        if (maya == 0) {
            fn_800BBCE8(&self->mTexMtxInfo.mSRT, &self->mTexMtxInfo.mCenter, srtMtx);
        } else if (maya == 1) {
            fn_800BBE3C(&self->mTexMtxInfo.mSRT, srtMtx);
        }
        fn_800BBF9C(srtMtx, self->mTexMtxInfo.mEffectMtx, self->mMtx);
        break;
    case 4:
        if (maya == 0) {
            fn_800BBCE8(&self->mTexMtxInfo.mSRT, &self->mTexMtxInfo.mCenter, srtMtx);
        } else if (maya == 1) {
            fn_800BBE3C(&self->mTexMtxInfo.mSRT, srtMtx);
        }
        fn_800BBF9C(srtMtx, self->mTexMtxInfo.mEffectMtx, self->mMtx);
        break;
    case 0:
    default:
        if (maya == 0) {
            fn_800BBCE8(&self->mTexMtxInfo.mSRT, &self->mTexMtxInfo.mCenter, self->mMtx);
        } else if (maya == 1) {
            fn_800BBE3C(&self->mTexMtxInfo.mSRT, self->mMtx);
        }
        break;
    }
}

u8 fn_800C176C(void* reg) {
    u8 cmd = ((u8*)reg)[1];
    if (cmd >= 0x80 && cmd <= 0xBB) {
        return TRUE;
    }
    return FALSE;
}

u16 fn_800C1790(void *arg0) {
    return (u16) M2C_FIELD(arg0, s32 *, 1);
}

#pragma cplusplus on
extern "C" void fn_800C179C(u32 texMap, const u16* texNo) {
    ResTIMG* timg = &lbl_80536C50.mTexture->mpRes[*texNo];

    lbl_80536E3C[texMap].mScaleS = timg->width;
    lbl_80536E3C[texMap].mScaleT = timg->height;

    GDOverflowCheck(0x14);
    fn_800D1D24(texMap, (u8*)timg + timg->imageOffset);
    fn_800D1C7C(texMap, timg->width, timg->height, timg->format & 0xF);
    fn_800D1AD0(texMap, timg->wrapS, timg->wrapT, timg->minFilter, timg->magFilter, timg->minLOD * 0.125f,
                timg->maxLOD * 0.125f, timg->LODBias * 0.01f, timg->biasClamp, timg->doEdgeLOD, timg->maxAnisotropy);

    if (timg->indexTexture == 1) {
        u32 tlutSize = 1;
        if (timg->numColors > 16) {
            tlutSize = 16;
        }
        GDOverflowCheck(0x14);
        u32 tmemAddr = (texMap << 13) + 0xF0000;
        fn_800D1F20((u8*)timg + timg->paletteOffset, tmemAddr, tlutSize);
        fn_800D1E88(texMap, tmemAddr, timg->colorFormat);
    }
}
#pragma cplusplus reset

void fn_800C1954(u32 texMap, const u16* texNo) {
    fn_800D1DB4(texMap, *texNo);
}

void fn_800C1978(J3DNBTScale* scale) {
    if (scale->mbHasScale == 1) {
        J3DSys_setNBTScale(&lbl_80536C50, scale->mScale);
    } else {
        J3DSys_setNBTScale(&lbl_80536C50, NULL);
    }
}

#pragma push
#pragma use_lmw_stmw on
void fn_800C19AC(void) {
    u8 texMtx[] = { 30, 33, 36, 39, 42, 45, 48, 51, 54, 57, 60 };
    u32 i;
    u32 j;
    int k;

    for (i = 0; i < 11; i++) {
        for (j = 0; j < 21; j++) {
            for (k = 0; k < 11; k++) {
                u32 idx = i * 231 + j * 11 + k;
                lbl_80536E8C[idx].mTexGenType = i;
                lbl_80536E8C[idx].mTexGenSrc = j;
                lbl_80536E8C[idx].mTexGenMtx = texMtx[k];
            }
        }
    }
}
#pragma pop

extern u8 lbl_805397B4[0x300]; /* j3dAlphaCmpTable */
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_800C1B0C(void) {
    u32 i;
    int j;
    u32 k;

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 8; k++) {
                lbl_805397B4[(i * 32 + j * 8 + k) * 3 + 0] = i;
                lbl_805397B4[(i * 32 + j * 8 + k) * 3 + 1] = j;
                lbl_805397B4[(i * 32 + j * 8 + k) * 3 + 2] = k;
            }
        }
    }
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset
extern u8 lbl_80539AB4[]; /* j3dZModeTable */

static inline u32 calcZModeID(u32 compareEnable, u32 func, u32 updateEnable) {
    return func * 2 + compareEnable * 0x10 + updateEnable;
}

#pragma cplusplus on
extern "C" void fn_800C1C3C(void) {
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 8; j++) {
            for (int k = 0; k < 2; k++) {
                u32 index = calcZModeID(i, j, k);

                lbl_80539AB4[index * 3 + 0] = i;
                lbl_80539AB4[index * 3 + 1] = j;
                lbl_80539AB4[index * 3 + 2] = k;
            }
        }
    }
}
#pragma cplusplus reset
void fn_800C1D74(void) {
    u8* table = lbl_805393B4;
    s32 i = 0;
    do {
        table[0] = i >> 6;
        table[1] = (i >> 4) & 3;
        table[2] = (i >> 2) & 3;
        table[3] = i & 3;
        table += 4;
        i++;
    } while (i < 256);
}

#pragma cplusplus on
extern "C" void fn_800C1DB8(J3DDrawBuffer* self) {
    self->mDrawMode = 0;
    self->mSortMode = 0;
    self->mZNear = 1.0f;
    self->mZFar = 10000.0f;
    self->mpZMtx = 0;
    self->mpCallBackPacket = 0;
    self->mEntryTableSize = 0x20;
    self->calcZRatio();
}

#pragma cplusplus on
extern "C" int fn_800C1E20(J3DDrawBuffer* self, u32 size) {
    self->mpBuffer = (J3DPacket**)fn_800844C4(size * sizeof(J3DPacket*), 0x20);
    self->mEntryTableSize = size;
    fn_800C1EA4(self);
    self->calcZRatio();
    return 0;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800C1EA4(J3DDrawBuffer* self) {
    u32 size = self->mEntryTableSize;
    for (u32 i = 0; i < size; i++) {
        self->mpBuffer[i] = 0;
    }
    self->mpCallBackPacket = 0;
}

#pragma cplusplus on
extern "C" int fn_800C1F90(J3DDrawBuffer* self, J3DMatPacket* packet) {
    packet->drawClear();
    packet->mpShapePacket->drawClear();

    if (packet->isChanged()) {
        packet->mpNextPacket = self->mpBuffer[0];
        self->mpBuffer[0] = packet;
        return 1;
    }

    J3DTexture* texture = lbl_80536C50.mTexture;
    u16 texNo = packet->mpMaterial->mTevBlock->getTexNo(0);
    u32 hash;
    if (texNo == 0xFFFF) {
        hash = 0;
    } else {
        hash = ((u32)texture->getResTIMG(texNo) + texture->getResTIMG(texNo)->imageOffset) >> 5;
    }

    u32 index = hash & (self->mEntryTableSize - 1);
    if (self->mpBuffer[index] == NULL) {
        self->mpBuffer[index] = packet;
        return 1;
    }

    for (J3DMatPacket* entry = (J3DMatPacket*)self->mpBuffer[index]; entry != NULL; entry = (J3DMatPacket*)entry->mpNextPacket) {
        if (fn_800BC848(entry, packet)) {
            fn_800BC764(entry, packet->mpShapePacket);
            return 0;
        }
    }

    packet->mpNextPacket = self->mpBuffer[index];
    self->mpBuffer[index] = packet;
    return 1;
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

s32 fn_800C20E8(void) {
    return 0xFFFF;
}

#pragma cplusplus on
extern "C" int fn_800C20F4(J3DDrawBuffer* self, J3DMatPacket* packet) {
    void* materialAnm = packet->mpMaterialAnm;
    u32 index = (u32)materialAnm & (self->mEntryTableSize - 1);

    if (materialAnm == NULL) {
        return fn_800C1F90(self, packet);
    }

    packet->drawClear();
    packet->mpShapePacket->drawClear();

    if (self->mpBuffer[index] == NULL) {
        self->mpBuffer[index] = packet;
        return 1;
    }

    for (J3DMatPacket* entry = (J3DMatPacket*)self->mpBuffer[index]; entry != NULL; entry = (J3DMatPacket*)entry->mpNextPacket) {
        if (entry->mpMaterialAnm == materialAnm) {
            fn_800BC764(entry, packet->mpShapePacket);
            return 0;
        }
    }

    packet->mpNextPacket = self->mpBuffer[index];
    self->mpBuffer[index] = packet;
    return 1;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" int fn_800C22DC(J3DDrawBuffer* self, J3DMatPacket* packet) {
    packet->drawClear();
    packet->mpShapePacket->drawClear();

    Vec pos;
    pos.x = self->mpZMtx[0][3];
    pos.y = self->mpZMtx[1][3];
    pos.z = self->mpZMtx[2][3];

    f32 z = -J3DCalcZValue(lbl_80536C50.mViewMtx, pos);

    u32 index;
    if (self->mZNear + self->mZRatio < z) {
        if (self->mZFar - self->mZRatio > z) {
            index = fn_80067334(z / self->mZRatio);
        } else {
            index = self->mEntryTableSize - 1;
        }
    } else {
        index = 0;
    }

    index = (self->mEntryTableSize - 1) - index;
    packet->mpNextPacket = self->mpBuffer[index];
    self->mpBuffer[index] = packet;
    return 1;
}
#pragma cplusplus reset

#pragma cplusplus on
#pragma cplusplus on
#pragma cplusplus on
extern "C" int fn_800C23F8(J3DDrawBuffer* self, J3DMatPacket* packet) {
    packet->drawClear();
    packet->mpShapePacket->drawClear();
    if (self->mpCallBackPacket != NULL) {
        fn_800BC468(self->mpCallBackPacket, packet);
        return 1;
    }
    return 0;
}
#pragma cplusplus reset
#pragma cplusplus on

#pragma cplusplus on
extern "C" int fn_800C2448(J3DDrawBuffer* self, J3DMatPacket* packet) {
    packet->drawClear();
    packet->mpShapePacket->drawClear();
    if (self->mpCallBackPacket != NULL) {
        fn_800BC468(self->mpCallBackPacket, packet->mpShapePacket);
        return 1;
    }
    return 0;
}

#pragma cplusplus on
extern "C" int fn_800C249C(J3DDrawBuffer* self, J3DMatPacket* packet) {
    packet->drawClear();
    packet->mpShapePacket->drawClear();
    packet->mpNextPacket = self->mpBuffer[0];
    self->mpBuffer[0] = packet;
    return 1;
}

#pragma cplusplus on
/* J3DDrawBuffer::draw */
extern "C" void fn_800C24D0(const J3DDrawBuffer* self) {
    J3DDrawBuffer::DrawFunc func = lbl_8049A8A0[self->mDrawMode];
    (self->*func)();
}
#pragma cplusplus on
/* J3DDrawBuffer::drawHead */
extern "C" void fn_800C2524(const J3DDrawBuffer* self) {
    u32 size = self->mEntryTableSize;
    J3DPacket** buffer = self->mpBuffer;
    for (u32 i = 0; i < size; i++) {
        for (J3DPacket* packet = buffer[i]; packet != NULL; packet = packet->mpNextPacket) {
            packet->draw();
        }
    }
}
#pragma cplusplus reset
extern "C" void* fn_800844C4(u32 size, s32 alignment); /* operator new[] */
extern "C" void fn_800C1EA4(J3DDrawBuffer* self);
#pragma cplusplus on
extern "C" void fn_800C25A8(const J3DDrawBuffer& self) {
    int i = self.mEntryTableSize - 1;
    J3DPacket** buffer = self.mpBuffer;
    for (; i >= 0; i--) {
        for (J3DPacket* packet = buffer[i]; packet != NULL; packet = packet->mpNextPacket) {
            packet->draw();
        }
    }
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

