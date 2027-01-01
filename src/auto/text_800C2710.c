/* Functions from 0x800C2710 to 0x800DF6DC, found by decomp-toolkit. */
#include "common.h"
typedef struct JSUIosBase {
    /* 0x00 */ void* vtbl;
    /* 0x04 */ u8 mState;
} JSUIosBase;

typedef struct TLinkListNode {
    struct TLinkListNode* mNext;
    struct TLinkListNode* mPrev;
} TLinkListNode;
typedef struct JASTrackPort {
    /* 0x00 */ u16 unk_0x00;
    /* 0x02 */ u16 unk_0x02;
    /* 0x04 */ u16 mValues[16];
} JASTrackPort;
typedef struct JASTrack {
    /* 0x000 */ u8 unk_0x000[0x5C];
    /* 0x05C */ JASTrackPort mPort;
    /* 0x080 */ u8 unk_0x080[0x158];
    /* 0x1D8 */ f32 unk_0x1D8;
    /* 0x1DC */ f32 unk_0x1DC;
    /* 0x1E0 */ u8 unk_0x1E0[0x14];
    /* 0x1F4 */ s16 unk_0x1F4[8];
    /* 0x204 */ s16 unk_0x204[8];
    /* 0x214 */ u8 unk_0x214;
    /* 0x215 */ u8 unk_0x215[0x2F];
    /* 0x244 */ u8 unk_0x244_0 : 6;
    /* 0x244 */ u8 unk_0x244_6 : 1;
    /* 0x244 */ u8 unk_0x244_7 : 1;
    /* 0x248 */ TLinkListNode mNode;
} JASTrack;

extern u8 lbl_8049ADCC[];

extern u8 lbl_8049ADCC[];

typedef struct Handler {
    /* 0x00 */ void* vtable;
} Handler;
typedef struct HandlerTable {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 unk_0x04;
    /* 0x008 */ Handler* handlers[240];
} HandlerTable;


#pragma use_lmw_stmw on

typedef struct UnkStruct_800DDF24 {
    /* 0x000 */ s32 unk_0x0;
    /* 0x004 */ s32 unk_0x4;
    /* 0x008 */ u8 unk_0x8[0x128];
    /* 0x130 */ s32 unk_0x130[16];
    /* 0x170 */ s32 unk_0x170;
} UnkStruct_800DDF24;

typedef struct UnkStruct_800CAAAC {
    /* 0x0 */ s32 unk_0x0;
    /* 0x4 */ s32 unk_0x4;
} UnkStruct_800CAAAC;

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

typedef struct GXColorS10 {
    /* 0x0 */ s16 r;
    /* 0x2 */ s16 g;
    /* 0x4 */ s16 b;
    /* 0x6 */ s16 a;
} GXColorS10;

struct J3DGXColorS10 : public GXColorS10 {
    J3DGXColorS10() {}
    J3DGXColorS10(GXColorS10 color) : GXColorS10(color) {}
    J3DGXColorS10& operator=(const GXColorS10& color) {
        ((u32*)this)[0] = ((const u32*)&color)[0];
        ((u32*)this)[1] = ((const u32*)&color)[1];
        return *this;
    }
};
#pragma cplusplus reset

extern const GXColorS10 lbl_8053BBBC; /* j3dDefaultTevColor */

typedef struct J3DMaterialInitData {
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
    /* 0x014 */ u16 mAmbColorIdx[2];
    /* 0x018 */ u8 unk_0x18[0x10];
    /* 0x028 */ u16 mTexCoordIdx[8];
    /* 0x038 */ u8 unk_0x38[0x10];
    /* 0x048 */ u16 mTexMtxIdx[8];
    /* 0x058 */ u8 unk_0x58[0x2C];
    /* 0x084 */ u16 mTexNoIdx[8];
    /* 0x094 */ u16 mTevKColorIdx[4];
    /* 0x09C */ u8 unk_0x9C[0x20];
    /* 0x0BC */ u16 mTevOrderIdx[16];
    /* 0x0DC */ u16 mTevColorIdx[4];
    /* 0x0E4 */ u16 mTevStageIdx[16];
    /* 0x104 */ u8 unk_0x104[0x20];
    /* 0x124 */ u16 mTevSwapModeTableIdx[4];
    /* 0x12C */ u8 unk_0x12C[0x18];
    /* 0x144 */ u16 mFogIdx;
    /* 0x146 */ u16 mAlphaCompIdx;
    /* 0x148 */ u16 mBlendIdx;
    /* 0x14A */ u16 mNBTScaleIdx;
} J3DMaterialInitData; /* size = 0x14C */

#pragma cplusplus on
struct J3DNBTScaleInfo;
struct J3DBlendInfo;
struct J3DZModeInfo;
struct J3DAlphaCompInfo;
struct J3DIndInitData;
struct J3DTexCoordInfo;
struct J3DTexMtxInfo;
struct J3DTevOrderInfo;
struct J3DTevSwapModeTableInfo;
struct J3DFog;
#pragma cplusplus reset

#pragma cplusplus on
struct J3DTevStageInfo;
typedef struct J3DMaterialFactory {
    /* 0x00 */ u16 mMaterialNum;
    /* 0x04 */ J3DMaterialInitData* mpMaterialInitData;
    /* 0x08 */ u16* mpMaterialID;
    /* 0x0C */ struct J3DIndInitData* mpIndInitData;
    /* 0x10 */ GXColor* mpMatColor;
    /* 0x14 */ u8* mpColorChanNum;
    /* 0x18 */ struct J3DColorChanInfo* mpColorChanInfo;
    /* 0x1C */ GXColor* mpAmbColor;
    /* 0x20 */ void* mpLightInfo;
    /* 0x24 */ u8* mpTexGenNum;
    /* 0x28 */ struct J3DTexCoordInfo* mpTexCoordInfo;
    /* 0x2C */ void* unk_0x2C;
    /* 0x30 */ struct J3DTexMtxInfo* mpTexMtxInfo;
    /* 0x34 */ void* unk_0x34;
    /* 0x38 */ u16* mpTexNo;
    /* 0x3C */ u32* mpCullMode;
    /* 0x40 */ struct J3DTevOrderInfo* mpTevOrderInfo;
    /* 0x44 */ GXColorS10* mpTevColor;
    /* 0x48 */ GXColor* mpTevKColor;
    /* 0x4C */ u8* mpTevStageNum;
    /* 0x50 */ struct J3DTevStageInfo* mpTevStageInfo;
    /* 0x54 */ void* unk_0x54;
    /* 0x58 */ struct J3DTevSwapModeTableInfo* mpTevSwapModeTableInfo;
    /* 0x5C */ struct J3DFog* mpFogInfo;
    /* 0x60 */ struct J3DAlphaCompInfo* mpAlphaCompInfo;
    /* 0x64 */ struct J3DBlendInfo* mpBlendInfo;
    /* 0x68 */ struct J3DZModeInfo* mpZModeInfo;
    /* 0x6C */ u8* mpZCompLoc;
    /* 0x70 */ u8* mpDither;
    /* 0x74 */ struct J3DNBTScaleInfo* mpNBTScaleInfo;
    /* 0x78 */ struct J3DDisplayListInit* mpDisplayListInit;
    /* 0x7C */ struct J3DPatchingInfo* mpPatchingInfo;
    /* 0x80 */ struct J3DCurrentMtxInfo* mpCurrentMtxInfo;
    /* 0x84 */ u8* mpMaterialMode;
} J3DMaterialFactory; /* size = 0x88 */
#pragma cplusplus reset

/* The material block of a file whose materials are display lists */
typedef struct J3DMaterialDLBlock {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ u16 mMaterialNum;
    /* 0x0C */ u32 mDisplayListInitOffset;
    /* 0x10 */ u32 mPatchingInfoOffset;
    /* 0x14 */ u32 mCurrentMtxInfoOffset;
    /* 0x18 */ u32 mMaterialModeOffset;
    /* 0x1C */ u32 unk_0x1C;
    /* 0x20 */ u32 mNameTabOffset;
} J3DMaterialDLBlock;

#pragma cplusplus on
typedef struct J3DTevOrderInfo {
    /* 0x0 */ u8 mTexCoord;
    /* 0x1 */ u8 mTexMap;
    /* 0x2 */ u8 mColorChan;
    /* 0x3 */ u8 unk_0x3;
} J3DTevOrderInfo; /* size = 0x4 */

typedef struct J3DTevOrder : public J3DTevOrderInfo {
    J3DTevOrder() {}
    J3DTevOrder(const J3DTevOrderInfo& info) : J3DTevOrderInfo(info) {}

    J3DTevOrderInfo& getTevOrderInfo() { return *this; }
} J3DTevOrder; /* size = 0x4 */
#pragma cplusplus reset

extern const J3DTevOrderInfo lbl_8053BBB4; /* j3dDefaultTevOrderInfo */

typedef struct J3DTevSwapModeInfo {
    /* 0x0 */ u8 mRasSel;
    /* 0x1 */ u8 mTexSel;
    /* 0x2 */ u8 unk_0x2[2];
} J3DTevSwapModeInfo; /* size = 0x4 */

typedef struct J3DTevStage {
    /* 0x0 */ u8 unk_0x0;
    /* 0x1 */ u8 mTevColorOp;
    /* 0x2 */ u8 mTevColorAB;
    /* 0x3 */ u8 mTevColorCD;
    /* 0x4 */ u8 unk_0x4;
    /* 0x5 */ u8 mTevAlphaOp;
    /* 0x6 */ u8 mTevAlphaAB;
    /* 0x7 */ u8 mTevSwapModeInfo;
} J3DTevStage; /* size = 0x8 */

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
} J3DTevStageInfo; /* size = 0x14 */

J3DTevStage* fn_800BE3F0(J3DTevStage* self);                              /* J3DTevStage::J3DTevStage() */
J3DTevStage* fn_800CB4C0(J3DTevStage* self, const J3DTevStageInfo* info); /* J3DTevStage::J3DTevStage(info) */
void fn_800BE458(J3DTevStage* self, const J3DTevStageInfo* info);         /* J3DTevStage::setTevStageInfo */

extern J3DTevSwapModeInfo lbl_8053BBCC; /* j3dDefaultTevSwapMode */

/* J3DTevStage::setStageNo */
static inline void J3DTevStage_setStageNo(J3DTevStage* self, int stageNo) {
    self->unk_0x0 = 0xC0 + stageNo * 2;
    self->unk_0x4 = 0xC1 + stageNo * 2;
}

/* J3DTevStage::setTevSwapModeInfo */
static inline void J3DTevStage_setTevSwapModeInfo(J3DTevStage* self, const J3DTevSwapModeInfo* info) {
    self->mTevSwapModeInfo = (self->mTevSwapModeInfo & ~0x0C) | (info->mTexSel << 2);
    self->mTevSwapModeInfo = (self->mTevSwapModeInfo & ~0x03) | info->mRasSel;
}

/* J3DTevStage::operator=: the register numbers stay */
static inline void J3DTevStage_copy(J3DTevStage* self, const J3DTevStage* other) {
    self->mTevColorOp = other->mTevColorOp;
    self->mTevColorAB = other->mTevColorAB;
    self->mTevColorCD = other->mTevColorCD;
    self->mTevAlphaOp = other->mTevAlphaOp;
    self->mTevAlphaAB = other->mTevAlphaAB;
    self->mTevSwapModeInfo = other->mTevSwapModeInfo;
}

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

/* fn_800DDC10 returns its type, 'TV16' */
#pragma cplusplus on
typedef struct J3DIndTevStageInfo {
    /* 0x0 */ u8 mIndStage;
    /* 0x1 */ u8 mIndFormat;
    /* 0x2 */ u8 mBiasSel;
    /* 0x3 */ u8 mMtxSel;
    /* 0x4 */ u8 mWrapS;
    /* 0x5 */ u8 mWrapT;
    /* 0x6 */ u8 mPrev;
    /* 0x7 */ u8 mLod;
    /* 0x8 */ u8 mAlphaSel;
    /* 0x9 */ u8 pad[3];
} J3DIndTevStageInfo; /* size = 0xC */

extern "C" const J3DIndTevStageInfo lbl_80463504; /* j3dDefaultIndTevStageInfo */

typedef struct J3DIndTevStage {
    J3DIndTevStage() : mInfo(0) { setIndTevStageInfo(lbl_80463504); }
    J3DIndTevStage(const J3DIndTevStageInfo& info) : mInfo(0) { setIndTevStageInfo(info); }

    void setIndTevStageInfo(const J3DIndTevStageInfo& info) {
        mInfo = (mInfo & ~0x3) | info.mIndStage;
        mInfo = (mInfo & ~0xC) | (info.mIndFormat << 2);
        mInfo = (mInfo & ~0x70) | (info.mBiasSel << 4);
        mInfo = (mInfo & ~0x1E00) | (info.mMtxSel << 9);
        mInfo = (mInfo & ~0xE000) | (info.mWrapS << 13);
        mInfo = (mInfo & ~0x70000) | (info.mWrapT << 16);
        mInfo = (mInfo & ~0x100000) | (info.mPrev << 20);
        mInfo = (mInfo & ~0x80000) | (info.mLod << 19);
        mInfo = (mInfo & ~0x180) | (info.mAlphaSel << 7);
    }

    /* 0x0 */ u32 mInfo;
} J3DIndTevStage; /* size = 0x4 */
#pragma cplusplus reset

typedef struct J3DTevBlock16 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u32 mTexNoOffset;
    /* 0x008 */ u16 mTexNo[8];
    /* 0x018 */ J3DTevOrder mTevOrder[16];
    /* 0x058 */ u8 mTevStageNum;
    /* 0x059 */ J3DTevStage mTevStage[16];
    /* 0x0DA */ struct J3DGXColorS10 mTevColor[4];
    /* 0x0FA */ struct J3DGXColor mTevKColor[4];
    /* 0x10A */ u8 mTevKColorSel[16];
    /* 0x11A */ u8 mTevKAlphaSel[16];
    /* 0x12A */ J3DTevSwapModeTable mTevSwapModeTable[4];
    /* 0x130 */ J3DIndTevStage mIndTevStage[16];
    /* 0x170 */ u32 mTevRegOffset;
} J3DTevBlock16;

typedef struct J3DTevBlock4 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u32 mTexNoOffset;
    /* 0x08 */ u16 mTexNo[4];
    /* 0x10 */ J3DTevOrder mTevOrder[4];
    /* 0x20 */ u8 mTevStageNum;
    /* 0x21 */ J3DTevStage mTevStage[4];
    /* 0x42 */ struct J3DGXColorS10 mTevColor[4];
    /* 0x62 */ struct J3DGXColor mTevKColor[4];
    /* 0x72 */ u8 mTevKColorSel[4];
    /* 0x76 */ u8 mTevKAlphaSel[4];
    /* 0x7A */ J3DTevSwapModeTable mTevSwapModeTable[4];
    /* 0x80 */ J3DIndTevStage mIndTevStage[4];
    /* 0x90 */ u32 mTevRegOffset;
} J3DTevBlock4;

#pragma cplusplus on
struct J3DTevBlockNull;
extern "C" void* fn_80084370(u32 size);             /* operator new */
extern "C" u8 lbl_8049B930[];                       /* J3DTevBlock vtable */
extern "C" u8 lbl_8049AAB4[];                       /* J3DTevBlockNull vtable */
extern "C" void fn_800D36E0(J3DTevBlockNull* self); /* J3DTevBlockNull::initialize */

typedef struct J3DTevBlockNull {
    J3DTevBlockNull() {
        vtable = lbl_8049B930; /* the base class' constructor */
        vtable = lbl_8049AAB4;
        fn_800D36E0(this);
    }
    void* operator new(u32 size) { return fn_80084370(size); }

    /* 0x0 */ void* vtable;
    /* 0x4 */ u32 mTexNoOffset;
} J3DTevBlockNull;
#pragma cplusplus reset

typedef struct J3DTevBlock1 {
    /* 0x0 */ void* vtable;
    /* 0x4 */ u32 mTexNoOffset;
    /* 0x8 */ u16 mTexNo[1];
    /* 0xA */ J3DTevOrder mTevOrder[1];
    /* 0xE */ J3DTevStage mTevStage[1];
    /* 0x18 */ J3DIndTevStage mIndTevStage[1];
} J3DTevBlock1;

typedef struct J3DTevBlock2 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u32 mTexNoOffset;
    /* 0x08 */ u16 mTexNo[2];
    /* 0x0C */ J3DTevOrder mTevOrder[2];
    /* 0x14 */ struct J3DGXColorS10 mTevColor[4];
    /* 0x34 */ u8 mTevStageNum;
    /* 0x35 */ J3DTevStage mTevStage[2];
    /* 0x45 */ struct J3DGXColor mTevKColor[4];
    /* 0x55 */ u8 mTevKColorSel[2];
    /* 0x57 */ u8 mTevKAlphaSel[2];
    /* 0x59 */ J3DTevSwapModeTable mTevSwapModeTable[4];
    /* 0x60 */ J3DIndTevStage mIndTevStage[2];
    /* 0x68 */ u32 mTevRegOffset;
} J3DTevBlock2;

typedef struct J3DTevBlockPatched {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u32 mTexNoOffset;
    /* 0x08 */ u16 mTexNo[8];
    /* 0x18 */ J3DTevOrder mTevOrder[8];
    /* 0x38 */ J3DTevStage mTevStage[8];
    /* 0x78 */ J3DIndTevStage mIndTevStage[8];
    /* 0x98 */ struct J3DGXColorS10 mTevColor[4];
    /* 0xB8 */ struct J3DGXColor mTevKColor[4];
    /* 0xC8 */ u8 mTevKColorSel[8];
    /* 0xD0 */ u8 mTevStageNum;
    /* 0xD4 */ u32 mTevRegOffset;
} J3DTevBlockPatched; /* the rest isn't known yet */

/* The base class, for its virtual functions */
#pragma cplusplus on
class J3DTevBlock {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void diffTexNo();
    /* 0x18 */ virtual void diffTexCoordScale();
    /* 0x1C */ virtual void diffTevReg();
    /* 0x20 */ virtual void diffTevStage();
    /* 0x24 */ virtual void diffTevStageIndirect();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void patchTexNo();
    /* 0x30 */ virtual void patchTevReg();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual s32 countDLSize();
    /* 0x44 */ virtual u32 getType();
    /* 0x48 */ virtual void setTexNo(u32 idx, const u16* texNo);
    /* 0x4C */ virtual void setTexNo(u32 idx, u16 texNo);
    /* 0x50 */ virtual u16 getTexNo(u32 idx);
    /* 0x54 */ virtual void setTevOrder(u32 idx, J3DTevOrder order);
    /* 0x58 */ virtual void setTevOrder(u32 idx, const J3DTevOrder* order);
    /* 0x5C */ virtual J3DTevOrder* getTevOrder(u32 idx);
    /* 0x60 */ virtual void setTevColor(u32 idx, J3DGXColorS10 color);
    /* 0x64 */ virtual void setTevColor(u32 idx, const J3DGXColorS10* color);
    /* 0x68 */ virtual J3DGXColorS10* getTevColor(u32 idx);
    /* 0x6C */ virtual void setTevKColor(u32 idx, J3DGXColor color);
    /* 0x70 */ virtual void setTevKColor(u32 idx, const J3DGXColor* color);
    /* 0x74 */ virtual J3DGXColor* getTevKColor(u32 idx);
    /* 0x78 */ virtual void setTevKColorSel(u32 idx, u8 sel);
    /* 0x7C */ virtual void setTevKColorSel(u32 idx, const u8* sel);
    /* 0x80 */ virtual u8 getTevKColorSel(u32 idx);
    /* 0x84 */ virtual void setTevKAlphaSel(u32 idx, u8 sel);
    /* 0x88 */ virtual void setTevKAlphaSel(u32 idx, const u8* sel);
    /* 0x8C */ virtual u8 getTevKAlphaSel(u32 idx);
    /* 0x90 */ virtual void setTevStageNum(u8 num);
    /* 0x94 */ virtual void setTevStageNum(const u8* num);
    /* 0x98 */ virtual u8 getTevStageNum();
    /* 0x9C */ virtual void setTevStage(u32 idx, J3DTevStage stage);
    /* 0xA0 */ virtual void setTevStage(u32 idx, const J3DTevStage* stage);
    /* 0xA4 */ virtual J3DTevStage* getTevStage(u32 idx);
    /* 0xA8 */ virtual void setTevSwapModeInfo(u32 idx, J3DTevSwapModeInfo info);
    /* 0xAC */ virtual void setTevSwapModeInfo(u32 idx, const J3DTevSwapModeInfo* info);
    /* 0xB0 */ virtual void setTevSwapModeTable(u32 idx, J3DTevSwapModeTable table);
    /* 0xB4 */ virtual void setTevSwapModeTable(u32 idx, const J3DTevSwapModeTable* table);
    /* 0xB8 */ virtual J3DTevSwapModeTable* getTevSwapModeTable(u32 idx);
    /* 0xBC */ virtual void setIndTevStage(u32 idx, J3DIndTevStage stage);
    /* 0xC0 */ virtual void setIndTevStage(u32 idx, const J3DIndTevStage* stage);
    /* 0xC4 */ virtual J3DIndTevStage* getIndTevStage(u32 idx);
    /* 0xC8 */ virtual void unkVirtual_0xC8();
    /* 0xCC */ virtual void unkVirtual_0xCC();
    /* 0xD0 */ virtual void setTexNoOffset(u32 offset);
    /* 0xD4 */ virtual void setTevRegOffset(u32 offset);
};
#pragma cplusplus reset

typedef struct J3DTexCoordScaleInfo {
    /* 0x0 */ u16 mScaleS;
    /* 0x2 */ u16 mScaleT;
    /* 0x4 */ u16 mWrapS;
    /* 0x6 */ u16 mWrapT;
} J3DTexCoordScaleInfo;

typedef struct GDLObj {
    /* 0x0 */ u8* start;
    /* 0x4 */ u32 length;
    /* 0x8 */ u8* ptr;
    /* 0xC */ u8* top;
} GDLObj;

extern GDLObj* lbl_8053A760;                 /* __GDCurrentDL */
extern J3DTexCoordScaleInfo lbl_80536E3C[8]; /* J3DSys::sTexCoordScaleTable */

void fn_80040F90(void* addr, u32 size);        /* DCStoreRange */
u8 fn_800C176C(void* reg);                      /* isTexNoReg */
u16 fn_800C1790(void* reg);                     /* getTexNoReg */
void fn_800C179C(u32 texMap, const u16* texNo); /* loadTexNo */
/* J3DGDSetTexCoordScale2 */
void fn_800D18D4(u32 texCoord, u16 scaleS, u8 biasS, u8 wrapS, u16 scaleT, u8 biasT, u8 wrapT);
/* J3DGDSetTevOrder */
void fn_800D27A8(s32 stage, s32 texCoord0, s32 texMap0, s32 color0, s32 texCoord1, s32 texMap1, s32 color1);
extern u8 lbl_8049AF08[16]; /* GX channel ID to the TEV order register's color channel */

static inline void loadTexCoordScale(u32 texCoord, const J3DTexCoordScaleInfo* scale) {
    fn_800D18D4(texCoord, scale->mScaleS, scale->mWrapS == 1, 0, scale->mScaleT, scale->mWrapT == 1, 0);
}

static inline void loadTevOrder(u32 stage, const J3DTevOrder* order0, const J3DTevOrder* order1) {
    fn_800D27A8(stage, order0->mTexCoord, order0->mTexMap, order0->mColorChan, order1->mTexCoord, order1->mTexMap, order1->mColorChan);
}

static inline void loadTevOrderTexCoordScale(const J3DTevOrder* order) {
    loadTexCoordScale(order->mTexCoord & 7, &lbl_80536E3C[order->mTexMap & 7]);
}

static inline void GDSetCurrOffset(u32 offset) {
    lbl_8053A760->ptr = lbl_8053A760->start + offset;
}

static inline u8* GDGetCurrPointer(void) {
    return lbl_8053A760->ptr;
}

static inline u32 GDGetCurrOffset(void) {
    return lbl_8053A760->ptr - lbl_8053A760->start;
}

void fn_800D2930(u32 reg, GXColor color);    /* J3DGDSetTevKColor */
void fn_800D2A98(u32 reg, GXColorS10 color); /* J3DGDSetTevColorS10 */

static inline void GDWrite_u8(u8 data) {
    *lbl_8053A760->ptr++ = data;
}

static inline void GDWrite_u32(u32 data) {
    GDWrite_u8((data >> 24) & 0xFF);
    GDWrite_u8((data >> 16) & 0xFF);
    GDWrite_u8((data >> 8) & 0xFF);
    GDWrite_u8(data & 0xFF);
}

static inline void GDWrite_u16(u16 data) {
    GDWrite_u8((data >> 8) & 0xFF);
    GDWrite_u8(data & 0xFF);
}

static inline void GDWrite_f32(f32 data) {
    union {
        f32 f;
        u32 u;
    } fid;

    fid.f = data;
    GDWrite_u32(fid.u);
}

void fn_800711D4(void); /* GDOverflowed */

static inline void GDOverflowCheck(u32 size) {
    if (lbl_8053A760->ptr + size > lbl_8053A760->top) {
        fn_800711D4();
    }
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

static inline u16 __GDLightID2Offset(s32 id) {
    u16 idx;

    idx = 31 - __cntlzw(id);
    if (idx > 7) {
        idx = 0;
    }
    return idx * 0x10;
}

extern u32 lbl_80539E10; /* the size of the two material colors' display list, 0xD */

static inline void GDWriteBPCmd(u32 regval) {
    GDWrite_u8(0x61);
    GDWrite_u32(regval);
}

/* the GX write gather pipe */
typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
    f32 f32;
} PPCWGPipe;

#define GXWGFifo (*(volatile PPCWGPipe*)0xCC008000)

static inline void J3DFifoWriteXFCmdHdr(u16 addr, u8 len) {
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u16 = len - 1;
    GXWGFifo.u16 = addr;
}

static inline void J3DFifoWriteF32(f32 value) {
    GXWGFifo.u32 = *(u32*)&value;
}

extern u8 lbl_80539DC8[4]; /* the hardware's cull mode for each GXCullMode */
extern u8 lbl_80539DCC[8]; /* J3DGDTexMode0Ids */
extern u8 lbl_80539DD4[8]; /* J3DGDTexMode1Ids */
extern u8 lbl_80539DF4[8]; /* J3DGD2HWFiltConv: the hardware's filter for each GXTexFilter */
extern u8 lbl_80539DDC[8]; /* J3DGDTexImage0Ids */
extern u8 lbl_80539DE4[8]; /* J3DGDTexImage3Ids */
extern u8 lbl_80539DEC[8]; /* J3DGDTexTlutIds */
extern u8 lbl_80539DFC[8]; /* J3DTexImage1Ids */
extern u8 lbl_80539E04[8]; /* J3DTexImage2Ids */

#define J3DFifoWriteBPCmd(regval)  \
    {                              \
        GXWGFifo.u8 = 0x61;        \
        GXWGFifo.u32 = (regval);   \
    }

typedef struct J3DAlphaCompInfo {
    /* 0x0 */ u8 mComp0;
    /* 0x1 */ u8 mRef0;
    /* 0x2 */ u8 mOp;
    /* 0x3 */ u8 mComp1;
    /* 0x4 */ u8 mRef1;
    /* 0x5 */ u8 unk_0x5[3];
} J3DAlphaCompInfo; /* size = 0x8 */

static inline u16 calcAlphaCmpID(s32 comp0, s32 op, s32 comp1) {
    return (comp0 << 5) + (op << 3) + comp1;
}

#pragma cplusplus on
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
} J3DAlphaComp;
#pragma cplusplus reset

typedef struct J3DBlendInfo {
    /* 0x0 */ u8 mType;
    /* 0x1 */ u8 mSrcFactor;
    /* 0x2 */ u8 mDstFactor;
    /* 0x3 */ u8 mOp;
} J3DBlendInfo;

extern const J3DBlendInfo lbl_8053BBD4; /* j3dDefaultBlendInfo */

#pragma cplusplus on
struct J3DBlend : public J3DBlendInfo {
    J3DBlend() {}
    J3DBlend(const J3DBlendInfo& info) : J3DBlendInfo(info) {}
};
#pragma cplusplus reset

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

extern u8 lbl_80539AB4[]; /* j3dZModeTable: compare enable, function, update enable for each ID */

#pragma cplusplus on
typedef struct J3DZMode {
    J3DZMode() : mZModeID(lbl_8053BBE4) {}
    J3DZMode(const J3DZModeInfo& info) {
        mZModeID = calcZModeID(info.mCompareEnable, info.mFunc, info.mUpdateEnable);
    }

    u8 getCompareEnable() const { return lbl_80539AB4[mZModeID * 3 + 0]; }
    u8 getFunc() const { return lbl_80539AB4[mZModeID * 3 + 1]; }
    u8 getUpdateEnable() const { return lbl_80539AB4[mZModeID * 3 + 2]; }

    /* 0x0 */ u16 mZModeID;
} J3DZMode;
#pragma cplusplus reset

/* The register's value is worked out again for each byte */
#define J3DGDWriteBPCmd(regval)                \
    {                                          \
        GDWrite_u8(0x61);                      \
        GDWrite_u8(((regval) >> 24) & 0xFF);   \
        GDWrite_u8(((regval) >> 16) & 0xFF);   \
        GDWrite_u8(((regval) >> 8) & 0xFF);    \
        GDWrite_u8((regval) & 0xFF);           \
    }

#define BP_BLEND_MODE(enable, logic, dither, dstFactor, srcFactor, subtract, logicOp)                              \
    ((u32)(enable) << 0 | (u32)(logic) << 1 | (u32)(dither) << 2 | (u32)(dstFactor) << 5 |                         \
     (u32)(srcFactor) << 8 | (u32)(subtract) << 11 | (u32)(logicOp) << 12 | (u32)0x41 << 24)

#define BP_Z_MODE(compareEnable, func, updateEnable) \
    ((u32)(compareEnable) << 0 | (u32)(func) << 1 | (u32)(updateEnable) << 4 | (u32)0x40 << 24)

#pragma cplusplus on
/* type: 1 = blend, 2 = logic, 3 = subtract */
static inline void J3DGDSetBlendMode(s32 type, s32 srcFactor, s32 dstFactor, s32 logicOp, u8 dither) {
    J3DGDWriteBPCmd(0xFE00FFE7);
    J3DGDWriteBPCmd(BP_BLEND_MODE(type == 1 || type == 3, type == 2, dither, dstFactor, srcFactor, type == 3, logicOp));
}

static inline void J3DGDSetZMode(u8 compareEnable, s32 func, u8 updateEnable) {
    J3DGDWriteBPCmd(BP_Z_MODE(compareEnable, func, updateEnable));
}

static inline void loadBlend(const J3DBlendInfo* blend, u8 dither) {
    J3DGDSetBlendMode(blend->mType, blend->mSrcFactor, blend->mDstFactor, blend->mOp, dither);
}

static inline void loadZMode(const J3DZMode* zMode) {
    J3DGDSetZMode(zMode->getCompareEnable(), zMode->getFunc(), zMode->getUpdateEnable());
}
#pragma cplusplus reset

typedef struct J3DPEBlockFogOff {
    /* 0x0 */ void* vtable;
    /* 0x4 */ J3DAlphaComp mAlphaComp;
    /* 0x8 */ J3DBlendInfo mBlend;
    /* 0xC */ J3DZMode mZMode;
    /* 0xE */ u8 mZCompLoc;
    /* 0xF */ u8 mDither;
} J3DPEBlockFogOff;

#pragma cplusplus on
typedef struct J3DFog {
    /* 0x00 */ u8 mType;
    /* 0x01 */ u8 mAdjEnable;
    /* 0x02 */ u16 mCenter;
    /* 0x04 */ f32 mStartZ;
    /* 0x08 */ f32 mEndZ;
    /* 0x0C */ f32 mNearZ;
    /* 0x10 */ f32 mFarZ;
    /* 0x14 */ struct GXColor mColor;
    /* 0x18 */ u16 mFogAdjTable[10];
} J3DFog; /* size = 0x2C */

/* The base class, for its virtual functions */
class J3DPEBlock {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void diff(u32 flags);
    /* 0x18 */ virtual void diffFog();
    /* 0x1C */ virtual void diffBlend();
    /* 0x20 */ virtual s32 countDLSize();
    /* 0x24 */ virtual s32 getType();
    /* 0x28 */ virtual void setFog(J3DFog fog);
    /* 0x2C */ virtual void setFog(const J3DFog* fog);
    /* 0x30 */ virtual J3DFog* getFog();
    /* 0x34 */ virtual void setAlphaComp(const J3DAlphaComp& alphaComp);
    /* 0x38 */ virtual void setAlphaComp(const J3DAlphaComp* alphaComp);
    /* 0x3C */ virtual J3DAlphaComp* getAlphaComp();
    /* 0x40 */ virtual void setBlend(const J3DBlendInfo& blend);
    /* 0x44 */ virtual void setBlend(const J3DBlendInfo* blend);
    /* 0x48 */ virtual J3DBlendInfo* getBlend();
    /* 0x4C */ virtual void setZMode(const J3DZMode& zMode);
    /* 0x50 */ virtual void setZMode(const J3DZMode* zMode);
    /* 0x54 */ virtual J3DZMode* getZMode();
    /* 0x58 */ virtual void setZCompLoc(u8 zCompLoc);
    /* 0x5C */ virtual void setZCompLoc(const u8* zCompLoc);
    /* 0x60 */ virtual u8 getZCompLoc();
    /* 0x64 */ virtual void unkVirtual_0x64();
    /* 0x68 */ virtual void unkVirtual_0x68();
    /* 0x6C */ virtual void unkVirtual_0x6C();
    /* 0x70 */ virtual void unkVirtual_0x70();
    /* 0x74 */ virtual void setFogOffset(u32 offset);
};
#pragma cplusplus reset

typedef struct J3DPEBlockFull {
    /* 0x00 */ void* vtable;
    /* 0x04 */ J3DFog mFog;
    /* 0x30 */ J3DAlphaComp mAlphaComp;
    /* 0x34 */ J3DBlendInfo mBlend;
    /* 0x38 */ J3DZMode mZMode;
    /* 0x3A */ u8 mZCompLoc;
    /* 0x3B */ u8 mDither;
    /* 0x3C */ u32 mFogOffset;
} J3DPEBlockFull;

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

    u8 getEnable() const { return (mColorChanID >> 1) & 1; }
    u8 getMatSrc() const { return mColorChanID & 1; }
    u8 getAmbSrc() const { return (mColorChanID >> 6) & 1; }
    u8 getLightMask() const { return ((mColorChanID >> 2) & 0x0F) | (((mColorChanID >> 11) & 0x0F) << 4); }
    u8 getDiffuseFn() const { return (mColorChanID >> 7) & 3; }
    u8 getAttnFn() const {
        u8 attnFnTable[] = {2, 0, 2, 1};
        return attnFnTable[(mColorChanID >> 9) & 3];
    }

    /* The channel control register; attnFn: 0 = specular, 1 = spot, 2 = none */
    static u32 calcChanCtrl(u8 enable, s32 ambSrc, s32 matSrc, u32 lightMask, s32 diffuseFn, s32 attnFn) {
        return matSrc << 0 | enable << 1 | (lightMask & 0x0F) << 2 | ambSrc << 6 |
               (attnFn == 0 ? 0 : diffuseFn) << 7 | (attnFn != 2) << 9 | (attnFn != 0) << 10 |
               ((lightMask >> 4) & 0x0F) << 11;
    }

    void load() const {
        GDWrite_u32(calcChanCtrl(getEnable(), getAmbSrc(), getMatSrc(), getLightMask(), getDiffuseFn(), getAttnFn()));
    }

    /* 0x0 */ u16 mColorChanID;
} J3DColorChan; /* size = 0x2 */
#pragma cplusplus reset

struct J3DLightObj;
extern u32 lbl_80539E18;                                       /* the size of the channel controls' display list */
void fn_800BFF38(const struct J3DLightObj* self, u32 lightNo); /* J3DLightObj::load */

/* The base class, for its virtual functions */
#pragma cplusplus on
class J3DColorBlock {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void patch();
    /* 0x14 */ virtual void patchMatColor();
    /* 0x18 */ virtual void patchLight();
    /* 0x1C */ virtual void diff(u32 flags);
    /* 0x20 */ virtual void diffMatColor();
    /* 0x24 */ virtual void diffLight();
    /* 0x28 */ virtual s32 countDLSize();
    /* 0x2C */ virtual u32 getType();
    /* 0x30 */ virtual void setMatColor(u32 idx, J3DGXColor color);
    /* 0x34 */ virtual void setMatColor(u32 idx, const J3DGXColor* color);
    /* 0x38 */ virtual J3DGXColor* getMatColor(u32 idx);
    /* 0x3C */ virtual void setAmbColor(u32 idx, J3DGXColor color);
    /* 0x40 */ virtual void setAmbColor(u32 idx, const J3DGXColor* color);
    /* 0x44 */ virtual J3DGXColor* getAmbColor(u32 idx);
    /* 0x48 */ virtual void setColorChanNum(u8 num);
    /* 0x4C */ virtual void setColorChanNum(const u8* num);
    /* 0x50 */ virtual u8 getColorChanNum();
    /* 0x54 */ virtual void setColorChan(u32 idx, const J3DColorChan& chan);
    /* 0x58 */ virtual void setColorChan(u32 idx, const J3DColorChan* chan);
    /* 0x5C */ virtual J3DColorChan* getColorChan(u32 idx);
    /* 0x60 */ virtual void unkVirtual_0x60();
    /* 0x64 */ virtual void unkVirtual_0x64();
    /* 0x68 */ virtual void unkVirtual_0x68();
    /* 0x6C */ virtual void unkVirtual_0x6C();
    /* 0x70 */ virtual void unkVirtual_0x70();
    /* 0x74 */ virtual void unkVirtual_0x74();
    /* 0x78 */ virtual void unkVirtual_0x78();
    /* 0x7C */ virtual void setMatColorOffset(u32 offset);
    /* 0x80 */ virtual void setColorChanOffset(u32 offset);
};
#pragma cplusplus reset

/* J3DGDSetFog */
void fn_800D2CCC(u32 type, f32 startZ, f32 endZ, f32 nearZ, f32 farZ, GXColor color);
u32 fn_80067334(f64 value); /* __cvt_fp2unsigned */
/* J3DGDSetFogRangeAdj */
void fn_800D302C(u8 enable, u16 center, const u16* table);

/* fn_800DF014 returns its type, 'CLON' */
#pragma cplusplus on
typedef struct J3DColorBlockLightOn {
    /* 0x00 */ void* vtable;
    /* 0x04 */ J3DGXColor mMatColor[2];
    /* 0x0C */ J3DGXColor mAmbColor[2];
    /* 0x14 */ u8 mColorChanNum;
    /* 0x16 */ J3DColorChan mColorChan[4];
    /* 0x20 */ struct J3DLightObj* mLight[8];
    /* 0x40 */ u8 mCullMode;
    /* 0x44 */ u32 mMatColorOffset;
    /* 0x48 */ u32 mColorChanOffset;
} J3DColorBlockLightOn;
#pragma cplusplus reset

typedef struct J3DColorBlockLightOff {
    /* 0x00 */ void* vtable;
    /* 0x04 */ struct J3DGXColor mMatColor[2];
    /* 0x0C */ u8 mColorChanNum;
    /* 0x0E */ J3DColorChan mColorChan[4];
    /* 0x16 */ u8 mCullMode;
    /* 0x18 */ u32 mMatColorOffset;
    /* 0x1C */ u32 mColorChanOffset;
} J3DColorBlockLightOff;

/* J3DColorBlockLightOff with ambient colors; fn_800DF208 returns its type, 'CLAB' */
#pragma cplusplus on
typedef struct J3DColorBlockAmbientOn {
    /* 0x00 */ void* vtable;
    /* 0x04 */ J3DGXColor mMatColor[2];
    /* 0x0C */ u8 mColorChanNum;
    /* 0x0E */ J3DColorChan mColorChan[4];
    /* 0x16 */ u8 mCullMode;
    /* 0x18 */ u32 mMatColorOffset;
    /* 0x1C */ u32 mColorChanOffset;
    /* 0x20 */ J3DGXColor mAmbColor[2];
} J3DColorBlockAmbientOn;

extern "C" u32 lbl_80539E18;                                            /* SizeOfLoadColorChans */
extern "C" void fn_800BFF38(const struct J3DLightObj* self, u32 lightNo); /* J3DLightObj::load */

typedef enum GXColorSrc { GX_SRC_REG, GX_SRC_VTX } GXColorSrc;
typedef enum GXDiffuseFn { GX_DF_NONE, GX_DF_SIGN, GX_DF_CLAMP } GXDiffuseFn;
typedef enum GXAttnFn { GX_AF_SPEC, GX_AF_SPOT, GX_AF_NONE } GXAttnFn;

static inline u32 calcChanCtrl(u8 enable, GXColorSrc ambSrc, GXColorSrc matSrc, u32 lightMask, GXDiffuseFn diffuseFn,
                               GXAttnFn attnFn) {
    return matSrc << 0 | enable << 1 | (lightMask & 0x0F) << 2 | ambSrc << 6 |
           (attnFn == GX_AF_SPEC ? GX_DF_NONE : diffuseFn) << 7 | (attnFn != GX_AF_NONE) << 9 |
           (attnFn != GX_AF_SPEC) << 10 | (lightMask >> 4 & 0x0F) << 11;
}

static inline u8 getColorChanAttnFn(const J3DColorChan* chan) {
    u8 attnFnTable[] = {GX_AF_NONE, GX_AF_SPEC, GX_AF_NONE, GX_AF_SPOT};
    return attnFnTable[(chan->mColorChanID >> 9) & 3];
}

static inline u8 getColorChanLightMask(const J3DColorChan* chan) {
    return ((chan->mColorChanID >> 2) & 0x0F) | ((chan->mColorChanID >> 11) & 0x0F) << 4;
}

static inline u8 getColorChanEnable(const J3DColorChan* chan) {
    return (chan->mColorChanID & 0x0002) >> 1;
}

static inline u8 getColorChanMatSrc(const J3DColorChan* chan) {
    return chan->mColorChanID & 0x0001;
}

static inline u8 getColorChanAmbSrc(const J3DColorChan* chan) {
    return (chan->mColorChanID & 0x0040) >> 6;
}

static inline u8 getColorChanDiffuseFn(const J3DColorChan* chan) {
    return (chan->mColorChanID & 0x0180) >> 7;
}

static inline void loadColorChan(const J3DColorChan* chan) {
    GDWrite_u32(calcChanCtrl(getColorChanEnable(chan), (GXColorSrc)getColorChanAmbSrc(chan),
                             (GXColorSrc)getColorChanMatSrc(chan), getColorChanLightMask(chan),
                             (GXDiffuseFn)getColorChanDiffuseFn(chan), (GXAttnFn)getColorChanAttnFn(chan)));
}
#pragma cplusplus reset

void* fn_80084370(u32 size); /* operator new */
void* memcpy(void* dst, const void* src, u32 n);

#pragma cplusplus on
extern "C" void* __memcpy(void* dst, const void* src, u32 n); /* compiler intrinsic */

typedef struct J3DTexCoordInfo {
    J3DTexCoordInfo& operator=(const J3DTexCoordInfo& other) {
        __memcpy(this, &other, sizeof(J3DTexCoordInfo));
        return *this;
    }

    /* 0x0 */ u8 mTexGenType;
    /* 0x1 */ u8 mTexGenSrc;
    /* 0x2 */ u8 mTexGenMtx;
    /* 0x3 */ u8 unk_0x3;
} J3DTexCoordInfo; /* size = 0x4 */

extern "C" const J3DTexCoordInfo lbl_80463450[8]; /* j3dDefaultTexCoordInfo */

typedef struct J3DTexCoord : public J3DTexCoordInfo {
    J3DTexCoord() {
        *(J3DTexCoordInfo*)this = lbl_80463450[0];
        mTexMtxReg = mTexGenMtx;
    }
    J3DTexCoord(const J3DTexCoordInfo& info) : J3DTexCoordInfo(info) { mTexMtxReg = mTexGenMtx; }

    /* mTexMtxReg stays */
    J3DTexCoord& operator=(const J3DTexCoord& other) {
        __memcpy(this, &other, sizeof(J3DTexCoordInfo));
        return *this;
    }

    u32 getTexGenMtx() const { return mTexGenMtx; }

    /* 0x4 */ u16 mTexMtxReg;
} J3DTexCoord; /* size = 0x6 */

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

void fn_800E4870(J3DTexMtxInfo* dst, const J3DTexMtxInfo* src); /* J3DTexMtxInfo::operator= */

extern const J3DTexCoordInfo lbl_80463450[8]; /* j3dDefaultTexCoordInfo */

#pragma cplusplus on
typedef struct J3DTexMtx : public J3DTexMtxInfo {
    J3DTexMtx(const J3DTexMtxInfo& info) { fn_800E4870(this, &info); }

    void* operator new(u32 size) { return fn_80084370(size); }

    /* 0x64 */ f32 mMtx[3][4];
} J3DTexMtx; /* size = 0x94 */

extern "C" void fn_800C1108(J3DTexMtx* self, const f32 mtx[3][4]); /* J3DTexMtx::calcTexMtx */
extern "C" const f32 lbl_80463414[3][4];                           /* j3dDefaultMtx */

typedef struct J3DNBTScaleInfo {
    /* 0x0 */ u8 mbHasScale;
    /* 0x4 */ f32 mScale[3];
} J3DNBTScaleInfo; /* size = 0x10 */

extern "C" void fn_800E49BC(J3DNBTScaleInfo* dst, const J3DNBTScaleInfo* src); /* J3DNBTScaleInfo::operator= */

typedef struct J3DNBTScale : public J3DNBTScaleInfo {
    J3DNBTScale() {}
    J3DNBTScale(const J3DNBTScaleInfo& info) {
        mbHasScale = info.mbHasScale;
        mScale[0] = info.mScale[0];
        mScale[1] = info.mScale[1];
        mScale[2] = info.mScale[2];
    }
} J3DNBTScale; /* size = 0x10 */
#pragma cplusplus reset

extern const J3DNBTScaleInfo lbl_8046353C; /* j3dDefaultNBTScaleInfo */
void fn_800E49BC(J3DNBTScaleInfo* dst, const J3DNBTScaleInfo* src); /* J3DNBTScaleInfo::operator= */

/* fn_800DEE00 returns its type, 'TGBC' */
typedef struct J3DTexGenBlockBasic {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u32 mTexGenNum;
    /* 0x08 */ J3DTexCoord mTexCoord[8];
    /* 0x38 */ void* mTexMtx[8];
    /* 0x58 */ u32 unk_0x58;
    /* 0x5C */ J3DNBTScale mNBTScale;
} J3DTexGenBlockBasic; /* size = 0x6C */

void fn_800BFFEC(u32 texGenNum, const J3DTexCoord* texCoords); /* loadTexGen */
void fn_800C051C(void* texMtx, u32 idx);                       /* J3DTexMtx::load */

#pragma cplusplus on
typedef struct J3DIndTexOrderInfo {
    /* 0x0 */ u8 mCoord;
    /* 0x1 */ u8 mMap;
    /* 0x2 */ u8 unk_0x2[2];
} J3DIndTexOrderInfo; /* size = 0x4 */
#pragma cplusplus reset

extern const J3DIndTexOrderInfo lbl_8053BBB8; /* j3dDefaultIndTexOrderInfo */

#pragma cplusplus on
typedef struct J3DIndTexOrder : public J3DIndTexOrderInfo {
    J3DIndTexOrder() : J3DIndTexOrderInfo(lbl_8053BBB8) {}
    J3DIndTexOrder(const J3DIndTexOrderInfo& info) : J3DIndTexOrderInfo(info) {}
} J3DIndTexOrder; /* size = 0x4 */

typedef struct J3DIndTexMtxInfo {
    /* 0x00 */ f32 mOffsetMtx[2][3];
    /* 0x18 */ s8 mScaleExp;
} J3DIndTexMtxInfo; /* size = 0x1C */

typedef struct J3DIndTexCoordScaleInfo {
    /* 0x0 */ u8 mScaleS;
    /* 0x1 */ u8 mScaleT;
    /* 0x2 */ u8 unk_0x2[2];
} J3DIndTexCoordScaleInfo; /* size = 0x4 */
#pragma cplusplus reset

void fn_800E48EC(J3DIndTexMtxInfo* dst, const J3DIndTexMtxInfo* src); /* J3DIndTexMtxInfo::operator= */

extern const J3DIndTexMtxInfo lbl_804634D4;        /* j3dDefaultIndTexMtxInfo */
extern const J3DIndTexCoordScaleInfo lbl_8053BBC4; /* j3dDefaultIndTexCoordScaleInfo */

#pragma cplusplus on
typedef struct J3DIndTexMtx : public J3DIndTexMtxInfo {
    J3DIndTexMtx() { fn_800E48EC(this, &lbl_804634D4); }
    J3DIndTexMtx(const J3DIndTexMtxInfo& info) { fn_800E48EC(this, &info); }
} J3DIndTexMtx; /* size = 0x1C */

typedef struct J3DIndTexCoordScale : public J3DIndTexCoordScaleInfo {
    J3DIndTexCoordScale() : J3DIndTexCoordScaleInfo(lbl_8053BBC4) {}
    J3DIndTexCoordScale(const J3DIndTexCoordScaleInfo& info) : J3DIndTexCoordScaleInfo(info) {}
} J3DIndTexCoordScale; /* size = 0x4 */
#pragma cplusplus reset

typedef struct J3DIndInitData {
    /* 0x000 */ u8 mEnabled;
    /* 0x001 */ u8 mIndTexStageNum;
    /* 0x002 */ u8 unk_0x2[2];
    /* 0x004 */ J3DIndTexOrderInfo mIndTexOrderInfo[4];
    /* 0x014 */ J3DIndTexMtxInfo mIndTexMtxInfo[3];
    /* 0x068 */ J3DIndTexCoordScaleInfo mIndTexCoordScaleInfo[4];
    /* 0x078 */ J3DIndTevStageInfo mIndTevStageInfo[16];
} J3DIndInitData; /* size = 0x138 */

typedef struct J3DIndBlockFull {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 mIndTexStageNum;
    /* 0x05 */ J3DIndTexOrder mIndTexOrder[4];
    /* 0x18 */ J3DIndTexMtx mIndTexMtx[3];
    /* 0x6C */ J3DIndTexCoordScale mIndTexCoordScale[4];
} J3DIndBlockFull; /* size = 0x7C */

/* The base class, for its virtual functions */
#pragma cplusplus on
class J3DIndBlock {
public:
    /* 0x08 */ virtual void reset(J3DIndBlock* block);
    /* 0x0C */ virtual void diff(u32 flags);
    /* 0x10 */ virtual void load();
    /* 0x14 */ virtual s32 countDLSize();
    /* 0x18 */ virtual u32 getType();
    /* 0x1C */ virtual void setIndTexStageNum(u8 num);
    /* 0x20 */ virtual u8 getIndTexStageNum();
    /* 0x24 */ virtual void setIndTexOrder(u32 idx, const J3DIndTexOrder& order);
    /* 0x28 */ virtual void setIndTexOrder(u32 idx, const J3DIndTexOrder* order);
    /* 0x2C */ virtual J3DIndTexOrder* getIndTexOrder(u32 idx);
    /* 0x30 */ virtual void setIndTexMtx(u32 idx, const J3DIndTexMtx& mtx);
    /* 0x34 */ virtual void setIndTexMtx(u32 idx, const J3DIndTexMtx* mtx);
    /* 0x38 */ virtual J3DIndTexMtx* getIndTexMtx(u32 idx);
    /* 0x3C */ virtual void setIndTexCoordScale(u32 idx, const J3DIndTexCoordScale& scale);
    /* 0x40 */ virtual void setIndTexCoordScale(u32 idx, const J3DIndTexCoordScale* scale);
    /* 0x44 */ virtual J3DIndTexCoordScale* getIndTexCoordScale(u32 idx);
};
#pragma cplusplus reset

void fn_800E4910(J3DFog* dst, const J3DFog* src);             /* J3DFog::operator= */

extern const J3DFog lbl_80463510; /* j3dDefaultFogInfo */

static inline void J3DFog_setFogInfo(J3DFog* fog, J3DFog info) {
    fn_800E4910(fog, &info);
}

#pragma cplusplus on
typedef struct J3DFogObj : public J3DFog {
    J3DFogObj() { fn_800E4910(this, &lbl_80463510); }
    ~J3DFogObj() {}
} J3DFogObj;
#pragma cplusplus reset

typedef struct JUTNameTab {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[0xC];
} JUTNameTab; /* size = 0x10 */

typedef struct J3DAnmBase {
    /* 0x0 */ void* vtable;
    /* 0x4 */ u8 mAttribute;
    /* 0x5 */ u8 unk_0x5;
    /* 0x6 */ s16 mFrameMax;
    /* 0x8 */ f32 mFrame;
} J3DAnmBase; /* size = 0xC */

/* fn_800C6ED8 returns its kind, 4 */
typedef struct J3DAnmTextureSRTKey {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 mAttribute;
    /* 0x05 */ u8 unk_0x5;
    /* 0x06 */ s16 mFrameMax;
    /* 0x08 */ f32 mFrame;
    /* 0x0C */ s32 mDecShift;
    /* 0x10 */ void* mAnmTable;
    /* 0x14 */ u16 mTrackNum;
    /* 0x16 */ u16 mScaleNum;
    /* 0x18 */ u16 mRotNum;
    /* 0x1A */ u16 mTransNum;
    /* 0x1C */ f32* mScaleData;
    /* 0x20 */ s16* mRotData;
    /* 0x24 */ f32* mTransData;
    /* 0x28 */ u8* mUpdateTexMtxID;
    /* 0x2C */ u16* mUpdateMaterialID;
    /* 0x30 */ JUTNameTab mUpdateMaterialName;
    /* 0x40 */ void* mSRTCenter; /* Vec* */
    /* 0x44 */ u16 mPostScaleNum;
    /* 0x46 */ u16 mPostRotNum;
    /* 0x48 */ u16 mPostTransNum;
    /* 0x4A */ u16 mPostTrackNum;
    /* 0x4C */ f32* mPostScaleData;
    /* 0x50 */ s16* mPostRotData;
    /* 0x54 */ f32* mPostTransData;
    /* 0x58 */ void* mPostAnmTable;
    /* 0x5C */ u8* mPostUpdateTexMtxID;
    /* 0x60 */ u16* mPostUpdateMaterialID;
    /* 0x64 */ JUTNameTab mPostUpdateMaterialName;
    /* 0x74 */ void* mPostSRTCenter; /* Vec* */
    /* 0x78 */ u32 mTexMtxCalcType;
} J3DAnmTextureSRTKey; /* size = 0x7C */

typedef struct J3DAnmKeyTableBase {
    /* 0x0 */ u16 mMaxFrame;
    /* 0x2 */ u16 mOffset;
    /* 0x4 */ u16 mType;
} J3DAnmKeyTableBase; /* size = 0x6 */

/* one axis of an animated transform */
typedef struct J3DAnmTransformKeyTable {
    /* 0x0 */ J3DAnmKeyTableBase mScaleInfo;
    /* 0x6 */ J3DAnmKeyTableBase mRotationInfo;
    /* 0xC */ J3DAnmKeyTableBase mTranslateInfo;
} J3DAnmTransformKeyTable; /* size = 0x12 */

typedef struct J3DAnmClusterFullTable {
    /* 0x0 */ u16 mMaxFrame;
    /* 0x2 */ u16 mOffset;
} J3DAnmClusterFullTable; /* size = 0x4 */

typedef struct J3DAnmClusterFull {
    /* 0x00 */ J3DAnmBase base;
    /* 0x0C */ f32* mWeight;
    /* 0x10 */ J3DAnmClusterFullTable* mAnmTable;
} J3DAnmClusterFull;

typedef struct J3DAnmClusterKey {
    /* 0x00 */ J3DAnmBase base;
    /* 0x0C */ f32* mWeight;
    /* 0x10 */ J3DAnmKeyTableBase* mAnmTable;
} J3DAnmClusterKey;

typedef struct J3DAnmClusterFullData {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ u8 mAttribute;
    /* 0x0A */ s16 mFrameMax;
    /* 0x0C */ u8 unk_0x0C[0x4];
    /* 0x10 */ u32 mTableOffset;
    /* 0x14 */ u32 mWeightOffset;
} J3DAnmClusterFullData;

typedef struct J3DAnmVisibilityFull {
    /* 0x00 */ J3DAnmBase base;
    /* 0x0C */ u16 unk_0x0C;
    /* 0x0E */ u16 unk_0x0E;
    /* 0x10 */ void* mAnmTable;
    /* 0x14 */ u8* mValues;
} J3DAnmVisibilityFull;

typedef struct J3DAnmVisibilityFullData {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ u8 mAttribute;
    /* 0x0A */ s16 mFrameMax;
    /* 0x0C */ u16 unk_0x0C;
    /* 0x0E */ u16 unk_0x0E;
    /* 0x10 */ u32 mTableOffset;
    /* 0x14 */ u32 mValuesOffset;
} J3DAnmVisibilityFullData;

/* The base of the joint animations: fn_800C4094 is its constructor */
typedef struct J3DAnmTransform {
    /* 0x00 */ J3DAnmBase base;
    /* 0x0C */ f32* mScaleData;
    /* 0x10 */ s16* mRotData;
    /* 0x14 */ f32* mTransData;
    /* 0x18 */ u16 unk_0x18;
    /* 0x1A */ u16 unk_0x1A;
    /* 0x1C */ u16 unk_0x1C;
    /* 0x1E */ u16 unk_0x1E;
} J3DAnmTransform; /* size = 0x20 */

extern void* lbl_8049A9F4[]; /* J3DAnmTransform vtable */

typedef struct J3DAnmTexPatternFullTable {
    /* 0x0 */ u16 mMaxFrame;
    /* 0x2 */ u16 mOffset;
    /* 0x4 */ u8 unk_0x4[0x4];
} J3DAnmTexPatternFullTable; /* size = 0x8 */

typedef struct J3DAnmTexPatternFull {
    /* 0x00 */ J3DAnmBase base;
    /* 0x0C */ u16* mTextureIndex;
    /* 0x10 */ J3DAnmTexPatternFullTable* mAnmTable;
    /* 0x14 */ u16 mUpdateMaterialNum;
    /* 0x16 */ u16 unk_0x16;
    /* 0x18 */ u16* mUpdateMaterialID;
    /* 0x1C */ JUTNameTab mUpdateMaterialName;
} J3DAnmTexPatternFull;

typedef struct J3DAnmTexPatternFullData {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ u8 mAttribute;
    /* 0x0A */ s16 mFrameMax;
    /* 0x0C */ u16 unk_0x0C;
    /* 0x0E */ u16 mUpdateMaterialNum;
    /* 0x10 */ u32 mTableOffset;
    /* 0x14 */ u32 mValuesOffset;
    /* 0x18 */ u32 mUpdateMaterialIDOffset;
    /* 0x1C */ u32 mNameTabOffset;
} J3DAnmTexPatternFullData;

typedef struct J3DAnmColorFullData {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ u8 mAttribute;
    /* 0x09 */ u8 unk_0x09[0x3];
    /* 0x0C */ s16 mFrameMax;
    /* 0x0E */ u16 mUpdateMaterialNum;
    /* 0x10 */ u8 unk_0x10[0x8];
    /* 0x18 */ u32 mTableOffset;
    /* 0x1C */ u32 mUpdateMaterialIDOffset;
    /* 0x20 */ u32 mNameTabOffset;
    /* 0x24 */ u32 mROffset;
    /* 0x28 */ u32 mGOffset;
    /* 0x2C */ u32 mBOffset;
    /* 0x30 */ u32 mAOffset;
} J3DAnmColorFullData;

/* Per color channel: the number of frames and where they start in the channel's values */
typedef struct J3DAnmColorFullTable {
    /* 0x0 */ u16 mRMaxFrame;
    /* 0x2 */ u16 mROffset;
    /* 0x4 */ u16 mGMaxFrame;
    /* 0x6 */ u16 mGOffset;
    /* 0x8 */ u16 mBMaxFrame;
    /* 0xA */ u16 mBOffset;
    /* 0xC */ u16 mAMaxFrame;
    /* 0xE */ u16 mAOffset;
} J3DAnmColorFullTable; /* size = 0x10 */

#pragma cplusplus on
/* The base class of J3DAnmColorFull; fn_800C6BFC returns its kind, 1 */
typedef struct J3DAnmColor {
    /* 0x00 */ J3DAnmBase base;
    /* 0x0C */ u16 unk_0x0C;
    /* 0x0E */ u16 unk_0x0E;
    /* 0x10 */ u16 unk_0x10;
    /* 0x12 */ u16 unk_0x12;
    /* 0x14 */ u16 mUpdateMaterialNum;
    /* 0x18 */ u16* mUpdateMaterialID;
    /* 0x1C */ JUTNameTab mUpdateMaterialName;
} J3DAnmColor; /* size = 0x2C */

typedef struct J3DAnmColorFull : public J3DAnmColor {
    /* 0x2C */ u8* mColorR;
    /* 0x30 */ u8* mColorG;
    /* 0x34 */ u8* mColorB;
    /* 0x38 */ u8* mColorA;
    /* 0x3C */ void* mAnmTable;
} J3DAnmColorFull; /* size = 0x40 */
#pragma cplusplus reset

/* One animated register color: a key track per channel */
typedef struct J3DAnmTevRegKeyTable {
    /* 0x00 */ J3DAnmKeyTableBase mRInfo;
    /* 0x06 */ J3DAnmKeyTableBase mGInfo;
    /* 0x0C */ J3DAnmKeyTableBase mBInfo;
    /* 0x12 */ J3DAnmKeyTableBase mAInfo;
    /* 0x18 */ u8 unk_0x18[0x4];
} J3DAnmTevRegKeyTable; /* size = 0x1C */

/* fn_800C6ADC returns its kind, 5 */
typedef struct J3DAnmTevRegKey {
    /* 0x00 */ J3DAnmBase base;
    /* 0x0C */ u16 mCRegUpdateMaterialNum;
    /* 0x0E */ u16 mKRegUpdateMaterialNum;
    /* 0x10 */ u16 mCRegDataCountR;
    /* 0x12 */ u16 mCRegDataCountG;
    /* 0x14 */ u16 mCRegDataCountB;
    /* 0x16 */ u16 mCRegDataCountA;
    /* 0x18 */ u16 mKRegDataCountR;
    /* 0x1A */ u16 mKRegDataCountG;
    /* 0x1C */ u16 mKRegDataCountB;
    /* 0x1E */ u16 mKRegDataCountA;
    /* 0x20 */ u16* mCRegUpdateMaterialID;
    /* 0x24 */ JUTNameTab mCRegUpdateMaterialName;
    /* 0x34 */ u16* mKRegUpdateMaterialID;
    /* 0x38 */ JUTNameTab mKRegUpdateMaterialName;
    /* 0x48 */ void* mAnmCRegKeyTable;
    /* 0x4C */ void* mAnmKRegKeyTable;
    /* 0x50 */ s16* mAnmCRegDataR;
    /* 0x54 */ s16* mAnmCRegDataG;
    /* 0x58 */ s16* mAnmCRegDataB;
    /* 0x5C */ s16* mAnmCRegDataA;
    /* 0x60 */ s16* mAnmKRegDataR;
    /* 0x64 */ s16* mAnmKRegDataG;
    /* 0x68 */ s16* mAnmKRegDataB;
    /* 0x6C */ s16* mAnmKRegDataA;
} J3DAnmTevRegKey; /* size = 0x70 */

extern void* lbl_8049A8E8[]; /* J3DAnmTexPatternFull vtable */
extern void* lbl_8049A8F8[]; /* J3DAnmTevRegKey vtable */
extern void* lbl_8049A91C[]; /* J3DAnmColorFull vtable */
extern void* lbl_8049A930[]; /* J3DAnmColor vtable */

/* One axis of a joint: the number of frames and where they start in the scale, rotation and translation values */
typedef struct J3DAnmTransformFullTable {
    /* 0x0 */ u16 mScaleMaxFrame;
    /* 0x2 */ u16 mScaleOffset;
    /* 0x4 */ u16 mRotationMaxFrame;
    /* 0x6 */ u16 mRotationOffset;
    /* 0x8 */ u16 mTranslateMaxFrame;
    /* 0xA */ u16 mTranslateOffset;
} J3DAnmTransformFullTable; /* size = 0xC */

typedef struct J3DAnmTransformFull {
    /* 0x00 */ J3DAnmTransform base;
    /* 0x20 */ void* mAnmTable;
} J3DAnmTransformFull; /* size = 0x24 */

typedef struct J3DAnmTransformFullData {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ u8 mAttribute;
    /* 0x0A */ s16 mFrameMax;
    /* 0x0C */ u16 mTrackNum;
    /* 0x0E */ u8 unk_0x0E[0x6];
    /* 0x14 */ u32 mTableOffset;
    /* 0x18 */ u32 mScaleOffset;
    /* 0x1C */ u32 mRotOffset;
    /* 0x20 */ u32 mTransOffset;
} J3DAnmTransformFullData;

typedef struct J3DAnmTransformKey {
    /* 0x00 */ J3DAnmTransform base;
    /* 0x20 */ s32 mDecShift;
    /* 0x24 */ void* mAnmTable;
} J3DAnmTransformKey; /* size = 0x28 */

typedef struct J3DAnmTransformKeyData {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ u8 mAttribute;
    /* 0x09 */ u8 mDecShift;
    /* 0x0A */ s16 mFrameMax;
    /* 0x0C */ u16 mTrackNum;
    /* 0x0E */ u8 unk_0x0E[0x6];
    /* 0x14 */ u32 mTableOffset;
    /* 0x18 */ u32 mScaleOffset;
    /* 0x1C */ u32 mRotOffset;
    /* 0x20 */ u32 mTransOffset;
} J3DAnmTransformKeyData;

typedef struct J3DAnmColorKeyTable {
    /* 0x00 */ J3DAnmKeyTableBase mRInfo;
    /* 0x06 */ J3DAnmKeyTableBase mGInfo;
    /* 0x0C */ J3DAnmKeyTableBase mBInfo;
    /* 0x12 */ J3DAnmKeyTableBase mAInfo;
} J3DAnmColorKeyTable; /* size = 0x18 */

typedef struct J3DAnmColorKey {
    /* 0x00 */ J3DAnmColor base;
    /* 0x2C */ s16* mColorR;
    /* 0x30 */ s16* mColorG;
    /* 0x34 */ s16* mColorB;
    /* 0x38 */ s16* mColorA;
    /* 0x3C */ void* mAnmTable;
} J3DAnmColorKey; /* size = 0x40 */

typedef struct J3DAnmColorKeyData {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ u8 mAttribute;
    /* 0x09 */ u8 unk_0x09[0x3];
    /* 0x0C */ s16 mFrameMax;
    /* 0x0E */ u16 mUpdateMaterialNum;
    /* 0x10 */ u16 unk_0x10;
    /* 0x12 */ u16 unk_0x12;
    /* 0x14 */ u16 unk_0x14;
    /* 0x16 */ u16 unk_0x16;
    /* 0x18 */ u32 mTableOffset;
    /* 0x1C */ u32 mUpdateMaterialIDOffset;
    /* 0x20 */ u32 mNameTabOffset;
    /* 0x24 */ u32 mROffset;
    /* 0x28 */ u32 mGOffset;
    /* 0x2C */ u32 mBOffset;
    /* 0x30 */ u32 mAOffset;
} J3DAnmColorKeyData;

typedef struct J3DAnmVtxColorIndexData {
    /* 0x0 */ u16 mNum;
    /* 0x4 */ u16* mpData; /* an index in the file, made a pointer by the loader */
} J3DAnmVtxColorIndexData; /* size = 0x8 */

typedef struct J3DAnmVtxColor {
    /* 0x00 */ J3DAnmBase base;
    /* 0x0C */ u16 mAnmTableNum[2];
    /* 0x10 */ J3DAnmVtxColorIndexData* mVtxColorIndexData[2];
} J3DAnmVtxColor; /* size = 0x18 */

typedef struct J3DAnmVtxColorFull {
    /* 0x00 */ J3DAnmVtxColor base;
    /* 0x18 */ void* mAnmTable[2];
    /* 0x20 */ u8* mColorR;
    /* 0x24 */ u8* mColorG;
    /* 0x28 */ u8* mColorB;
    /* 0x2C */ u8* mColorA;
} J3DAnmVtxColorFull; /* size = 0x30 */

typedef struct J3DAnmVtxColorKey {
    /* 0x00 */ J3DAnmVtxColor base;
    /* 0x18 */ void* mAnmTable[2];
    /* 0x20 */ s16* mColorR;
    /* 0x24 */ s16* mColorG;
    /* 0x28 */ s16* mColorB;
    /* 0x2C */ s16* mColorA;
} J3DAnmVtxColorKey; /* size = 0x30 */

/* The same layout for the full and the key animations */
typedef struct J3DAnmVtxColorData {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ u8 mAttribute;
    /* 0x0A */ s16 mFrameMax;
    /* 0x0C */ u16 mAnmTableNum[2];
    /* 0x10 */ u8 unk_0x10[0x8];
    /* 0x18 */ u32 mTableOffsets[2];
    /* 0x20 */ u32 mVtxColorIndexDataOffsets[2];
    /* 0x28 */ u32 mVtxColorIndexPointerOffsets[2];
    /* 0x30 */ u32 mROffset;
    /* 0x34 */ u32 mGOffset;
    /* 0x38 */ u32 mBOffset;
    /* 0x3C */ u32 mAOffset;
} J3DAnmVtxColorData; /* size = 0x40 */

typedef struct J3DAnmTevRegKeyData {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ u8 mAttribute;
    /* 0x0A */ s16 mFrameMax;
    /* 0x0C */ u16 mCRegUpdateMaterialNum;
    /* 0x0E */ u16 mKRegUpdateMaterialNum;
    /* 0x10 */ u16 mCRegDataCountR;
    /* 0x12 */ u16 mCRegDataCountG;
    /* 0x14 */ u16 mCRegDataCountB;
    /* 0x16 */ u16 mCRegDataCountA;
    /* 0x18 */ u16 mKRegDataCountR;
    /* 0x1A */ u16 mKRegDataCountG;
    /* 0x1C */ u16 mKRegDataCountB;
    /* 0x1E */ u16 mKRegDataCountA;
    /* 0x20 */ u32 mCRegTableOffset;
    /* 0x24 */ u32 mKRegTableOffset;
    /* 0x28 */ u32 mCRegUpdateMaterialIDOffset;
    /* 0x2C */ u32 mKRegUpdateMaterialIDOffset;
    /* 0x30 */ u32 mCRegNameTabOffset;
    /* 0x34 */ u32 mKRegNameTabOffset;
    /* 0x38 */ u32 mCROffset;
    /* 0x3C */ u32 mCGOffset;
    /* 0x40 */ u32 mCBOffset;
    /* 0x44 */ u32 mCAOffset;
    /* 0x48 */ u32 mKROffset;
    /* 0x4C */ u32 mKGOffset;
    /* 0x50 */ u32 mKBOffset;
    /* 0x54 */ u32 mKAOffset;
} J3DAnmTevRegKeyData; /* size = 0x58 */

/* The key animation loaders: each holds the animation it fills */
typedef struct J3DAnmVtxColorKeyLoader {
    /* 0x00 */ void* vtable;
    /* 0x04 */ J3DAnmVtxColorKey* mAnm;
} J3DAnmVtxColorKeyLoader;

typedef struct J3DAnmTevRegKeyLoader {
    /* 0x00 */ void* vtable;
    /* 0x04 */ J3DAnmTevRegKey* mAnm;
} J3DAnmTevRegKeyLoader;

typedef struct J3DAnmTransformKeyLoader {
    /* 0x00 */ void* vtable;
    /* 0x04 */ J3DAnmTransformKey* mAnm;
} J3DAnmTransformKeyLoader;

typedef struct J3DAnmTextureSRTKeyLoader {
    /* 0x00 */ void* vtable;
    /* 0x04 */ J3DAnmTextureSRTKey* mAnm;
} J3DAnmTextureSRTKeyLoader;

typedef struct J3DAnmColorKeyLoader {
    /* 0x00 */ void* vtable;
    /* 0x04 */ J3DAnmColorKey* mAnm;
} J3DAnmColorKeyLoader;

typedef struct J3DAnmClusterKeyLoader {
    /* 0x00 */ void* vtable;
    /* 0x04 */ J3DAnmClusterKey* mAnm;
} J3DAnmClusterKeyLoader;

typedef struct J3DAnmTextureSRTKeyData {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ u8 mAttribute;
    /* 0x09 */ u8 mDecShift;
    /* 0x0A */ s16 mFrameMax;
    /* 0x0C */ u16 mTrackNum;
    /* 0x0E */ u16 mScaleNum;
    /* 0x10 */ u16 mRotNum;
    /* 0x12 */ u16 mTransNum;
    /* 0x14 */ u32 mTableOffset;
    /* 0x18 */ u32 mUpdateMaterialIDOffset;
    /* 0x1C */ u32 mNameTabOffset;
    /* 0x20 */ u32 mUpdateTexMtxIDOffset;
    /* 0x24 */ u32 mSRTCenterOffset;
    /* 0x28 */ u32 mScaleOffset;
    /* 0x2C */ u32 mRotOffset;
    /* 0x30 */ u32 mTransOffset;
    /* 0x34 */ u16 mPostTrackNum;
    /* 0x36 */ u16 mPostScaleNum;
    /* 0x38 */ u16 mPostRotNum;
    /* 0x3A */ u16 mPostTransNum;
    /* 0x3C */ u32 mPostTableOffset;
    /* 0x40 */ u32 mPostUpdateMaterialIDOffset;
    /* 0x44 */ u32 mPostNameTabOffset;
    /* 0x48 */ u32 mPostUpdateTexMtxIDOffset;
    /* 0x4C */ u32 mPostSRTCenterOffset;
    /* 0x50 */ u32 mPostScaleOffset;
    /* 0x54 */ u32 mPostRotOffset;
    /* 0x58 */ u32 mPostTransOffset;
    /* 0x5C */ s32 mTexMtxCalcType;
} J3DAnmTextureSRTKeyData; /* size = 0x60 */

typedef struct J3DAnmClusterKeyData {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ u8 mAttribute;
    /* 0x0A */ s16 mFrameMax;
    /* 0x0C */ u8 unk_0x0C[0x4];
    /* 0x10 */ u32 mTableOffset;
    /* 0x14 */ u32 mWeightOffset;
} J3DAnmClusterKeyData;

void fn_800CFE2C(void* self, J3DAnmTransformKey* __restrict anm, const J3DAnmTransformKeyData* __restrict data);
void fn_800CFEF0(void* self, J3DAnmTextureSRTKey* __restrict anm, const J3DAnmTextureSRTKeyData* __restrict data);
void fn_800D00F0(void* self, J3DAnmColorKey* __restrict anm, const J3DAnmColorKeyData* __restrict data);
void fn_800D0204(void* self, J3DAnmClusterKey* __restrict anm, const J3DAnmClusterKeyData* __restrict data);

/* The full animation loaders share one layout; each casts the animation to its own type */
typedef struct J3DAnmFullLoader {
    /* 0x00 */ void* vtable;
    /* 0x04 */ J3DAnmBase* mAnm;
} J3DAnmFullLoader;

extern u8 lbl_8049AE10[];
extern u8 lbl_8049AE38[];

void fn_800CF678(void* self, J3DAnmTransformFull* __restrict anm, const J3DAnmTransformFullData* __restrict data);
void fn_800CF828(void* self, J3DAnmTexPatternFull* __restrict anm, const J3DAnmTexPatternFullData* __restrict data);
void fn_800CF8F4(void* self, J3DAnmVisibilityFull* __restrict anm, const J3DAnmVisibilityFullData* __restrict data);
void fn_800CF734(void* self, J3DAnmColorFull* __restrict anm, const J3DAnmColorFullData* __restrict data);
void fn_800CF998(void* self, J3DAnmClusterFull* anm, const J3DAnmClusterFullData* __restrict data);
void fn_800CFA2C(void* self, J3DAnmVtxColorFull* __restrict anm, const J3DAnmVtxColorData* __restrict data);
extern u8 lbl_8049AE24[]; /* J3DAnmFullLoader's vtable */

/* J3D binary files: a header, then mBlockNum blocks that each start with their type and size */
typedef struct JUTDataBlockHeader {
    /* 0x00 */ s32 mType;
    /* 0x04 */ u32 mSize;
} JUTDataBlockHeader;

typedef struct JUTDataFileHeader {
    /* 0x00 */ u32 mMagic;
    /* 0x04 */ u32 mType;
    /* 0x08 */ u32 mFileSize;
    /* 0x0C */ u32 mBlockNum;
    /* 0x10 */ u8 unk_0x10[0x10];
    /* 0x20 */ JUTDataBlockHeader mFirstBlock;
} JUTDataFileHeader;

void fn_800CF650(J3DAnmFullLoader* self, const J3DAnmTransformFullData* data);
void fn_800CF70C(J3DAnmFullLoader* self, const J3DAnmColorFullData* data);
void fn_800CF800(J3DAnmFullLoader* self, const J3DAnmTexPatternFullData* data);
void fn_800CF8CC(J3DAnmFullLoader* self, const J3DAnmVisibilityFullData* data);
void fn_800CF970(J3DAnmFullLoader* self, const J3DAnmClusterFullData* data);
void fn_800CFA04(J3DAnmFullLoader* self, const J3DAnmVtxColorData* data);

/* The key animation loader as load() sees it; each block's reader uses its own animation type */
typedef struct J3DAnmKeyLoader {
    /* 0x00 */ void* vtable;
    /* 0x04 */ J3DAnmBase* mAnm;
} J3DAnmKeyLoader;

void fn_800CFE04(J3DAnmTransformKeyLoader* self, const J3DAnmTransformKeyData* data);
void fn_800CFEC8(J3DAnmTextureSRTKeyLoader* self, const J3DAnmTextureSRTKeyData* data);
void fn_800D00C8(J3DAnmColorKeyLoader* self, const J3DAnmColorKeyData* data);
void fn_800D01DC(J3DAnmClusterKeyLoader* self, const J3DAnmClusterKeyData* data);
void fn_800D0270(J3DAnmTevRegKeyLoader* self, const J3DAnmTevRegKeyData* data);
void fn_800D0424(J3DAnmVtxColorKeyLoader* self, const J3DAnmVtxColorData* data);

extern u8 lbl_8049BCB4[]; /* J3DShapeMtxYBBoardConcatView's vtable */
extern u8 lbl_8049BCDC[]; /* J3DShapeMtxBBoardConcatView's vtable */
extern u8 lbl_8049BD04[]; /* J3DShapeMtxMultiConcatView's vtable */
extern u8 lbl_8049BD2C[]; /* J3DShapeMtxMulti's vtable */
extern u8 lbl_8049BD4C[]; /* J3DShapeMtxConcatView's vtable */
extern u8 lbl_8049BD74[]; /* J3DShapeMtx's vtable */

#pragma cplusplus on
void* fn_80084370(u32 size); /* operator new */

/* How a shape loads its matrices */
typedef struct J3DShapeMtx {
    J3DShapeMtx(u16 useMtxIndex) {
        vtable = lbl_8049BD74;
        mUseMtxIndex = useMtxIndex;
    }

    void* operator new(u32 size) { return fn_80084370(size); }

    /* 0x00 */ void* vtable;
    /* 0x04 */ u16 mUseMtxIndex;
} J3DShapeMtx; /* size = 0x8 */

typedef struct J3DShapeMtxMulti : public J3DShapeMtx {
    J3DShapeMtxMulti(u16 useMtxIndex, u16 useMtxNum, u16* useMtxIndexTable) : J3DShapeMtx(useMtxIndex) {
        vtable = lbl_8049BD2C;
        mUseMtxNum = useMtxNum;
        mUseMtxIndexTable = useMtxIndexTable;
    }

    /* 0x08 */ u16 mUseMtxNum;
    /* 0x0C */ u16* mUseMtxIndexTable;
} J3DShapeMtxMulti; /* size = 0x10 */

typedef struct J3DShapeMtxConcatView : public J3DShapeMtx {
    J3DShapeMtxConcatView(u16 useMtxIndex) : J3DShapeMtx(useMtxIndex) { vtable = lbl_8049BD4C; }
} J3DShapeMtxConcatView; /* size = 0x8 */

typedef struct J3DShapeMtxBBoardConcatView : public J3DShapeMtxConcatView {
    J3DShapeMtxBBoardConcatView(u16 useMtxIndex) : J3DShapeMtxConcatView(useMtxIndex) { vtable = lbl_8049BCDC; }
} J3DShapeMtxBBoardConcatView; /* size = 0x8 */

typedef struct J3DShapeMtxYBBoardConcatView : public J3DShapeMtxConcatView {
    J3DShapeMtxYBBoardConcatView(u16 useMtxIndex) : J3DShapeMtxConcatView(useMtxIndex) { vtable = lbl_8049BCB4; }
} J3DShapeMtxYBBoardConcatView; /* size = 0x8 */

typedef struct J3DShapeMtxMultiConcatView : public J3DShapeMtxConcatView {
    J3DShapeMtxMultiConcatView(u16 useMtxIndex, u16 useMtxNum, u16* useMtxIndexTable)
        : J3DShapeMtxConcatView(useMtxIndex) {
        vtable = lbl_8049BD04;
        mUseMtxNum = useMtxNum;
        mUseMtxIndexTable = useMtxIndexTable;
    }

    /* 0x08 */ u16 mUseMtxNum;
    /* 0x0C */ u16* mUseMtxIndexTable;
} J3DShapeMtxMultiConcatView; /* size = 0x10 */
#pragma cplusplus reset

typedef struct J3DShapeMtxInitData {
    /* 0x0 */ u16 mUseMtxIndex;
    /* 0x2 */ u16 mUseMtxNum;
    /* 0x4 */ u32 mFirstUseMtxIndex;
} J3DShapeMtxInitData; /* size = 0x8 */

void fn_800D0298(J3DAnmTevRegKeyLoader* self, J3DAnmTevRegKey* __restrict anm, const J3DAnmTevRegKeyData* __restrict data);
void fn_800D044C(J3DAnmVtxColorKeyLoader* self, J3DAnmVtxColorKey* __restrict anm, const J3DAnmVtxColorData* __restrict data);

/* JSUConvertOffsetToPtr instances: NULL when the offset is 0 */
J3DAnmKeyTableBase* fn_800D06B8(const void* base, u32 offset);
void* fn_800A640C(const void* base, u32 offset);
void* fn_800A6424(const void* base, u32 offset);
J3DAnmVtxColorIndexData* fn_800A6484(const void* base, u32 offset);
void* fn_800A646C(const void* base, u32 offset);
void* fn_800A649C(const void* base, u32 offset);
s16* fn_800A6514(const void* base, u32 offset);
void* fn_800A6544(const void* base, u32 offset);
void* fn_800A63F4(const void* base, u32 offset);
J3DAnmTexPatternFullTable* fn_800A643C(const void* base, u32 offset);
void* fn_800A6454(const void* base, u32 offset);
void* fn_800A64B4(const void* base, u32 offset);
u8* fn_800A64CC(const void* base, u32 offset);
void* fn_800A64E4(const void* base, u32 offset);
u16* fn_800A64FC(const void* base, u32 offset);
f32* fn_800A652C(const void* base, u32 offset);
J3DAnmClusterFullTable* fn_800D06D0(const void* base, u32 offset);

void fn_8008E9B8(JUTNameTab* self, const void* resource); /* JUTNameTab::setResource */
s32 fn_8008E9F4(const JUTNameTab* self, const char* name); /* JUTNameTab::getIndex */
const char* fn_8008EA8C(const JUTNameTab* self, u16 index); /* JUTNameTab::getName */

/* A color animation: 0xC-0x14 belong to its base class (vtable lbl_8049A96C) */
typedef struct UnkStruct_800C54B4 {
    /* 0x00 */ J3DAnmBase base;
    /* 0x0C */ u16 unk_0xC;
    /* 0x0E */ u16 unk_0xE;
    /* 0x10 */ void* unk_0x10;
    /* 0x14 */ void* unk_0x14;
    /* 0x18 */ void* unk_0x18;
    /* 0x1C */ void* unk_0x1C;
} UnkStruct_800C54B4; /* size = 0x20 */

extern void* lbl_8049A958[]; /* UnkStruct_800C54B4 vtable */
extern void* lbl_8049A96C[]; /* its base class's vtable */

JUTNameTab* fn_8008E93C(JUTNameTab* self); /* JUTNameTab::JUTNameTab */
/* J3DHermiteInterpolation of a key track */
f32 fn_800C703C(const J3DAnmKeyTableBase* table, const s16* data, f32 frame);
f32 fn_800C7270(const J3DAnmKeyTableBase* table, const f32* data, f32 frame);

typedef f32 Mtx[3][4];

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

#pragma cplusplus on
struct Vec {
    Vec() {}
    Vec& operator=(const Vec3f& __restrict other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};
#pragma cplusplus reset

typedef struct J3DTransformInfo {
    /* 0x00 */ struct Vec mScale;
    /* 0x0C */ s16 mRotation[3];
    /* 0x14 */ struct Vec mTranslate;
} J3DTransformInfo; /* size = 0x20 */

/* J3DAnmTransformKey::calcTransform */
void fn_800C4C5C(const J3DAnmTransformKey* self, f32 frame, u16 idx, J3DTransformInfo* info);

extern void* lbl_8049A428[]; /* J3DShape vtable */
void* fn_80084370(u32 size); /* operator new */

#pragma cplusplus on
struct J3DShape;
extern "C" void fn_800BCD7C(J3DShape* self); /* J3DShape::initialize */

typedef struct J3DShape {
    J3DShape() {
        vtable = lbl_8049A428;
        mCurrentMtx[0] = 0x3CF3CF00;
        mCurrentMtx[1] = 0x00F3CF3C;
        fn_800BCD7C(this);
    }

    void* operator new(u32 size) { return fn_80084370(size); }

    struct J3DMaterial* getMaterial() const { return mMaterial; }
    u16 getIndex() const { return mIndex; }

    /* 0x00 */ void* vtable;
    /* 0x04 */ struct J3DMaterial* mMaterial;
    /* 0x08 */ u16 mIndex;
    /* 0x0A */ u16 mMtxGroupNum;
    /* 0x0C */ u32 mFlags; /* 1: hidden */
    /* 0x10 */ f32 mRadius;
    /* 0x14 */ Vec mMin;
    /* 0x20 */ Vec mMax;
    /* 0x2C */ u8* mVcdVatCmd;
    /* 0x30 */ void* mVtxDesc;
    /* 0x34 */ u8 mHasNBT;
    /* 0x38 */ J3DShapeMtx** mShapeMtx;
    /* 0x3C */ struct J3DShapeDraw** mShapeDraw;
    /* 0x40 */ u32 mCurrentMtx[2];
    /* 0x48 */ u8 mHasPNMTXIdx;
    /* 0x4C */ struct J3DVertexData* mVertexData;
    /* 0x50 */ struct J3DDrawMtxData* mDrawMtxData;
    /* 0x54 */ u8* mScaleFlagArray;
    /* 0x58 */ void** mDrawMtx;
    /* 0x5C */ void** mNrmMtx;
    /* 0x60 */ u32* mCurrentViewNo;
    /* 0x64 */ u32 mBumpMtxOffset;

    u32 checkFlag(u32 flag) const { return mFlags & flag; }
    void onFlag(u32 flag) { mFlags |= flag; }
} J3DShape; /* size = 0x68 */
#pragma cplusplus reset

typedef struct J3DShapeInitData {
    /* 0x00 */ u8 mShapeMtxType;
    /* 0x02 */ u16 mMtxGroupNum;
    /* 0x04 */ u16 mVtxDescListIndex; /* byte offset */
    /* 0x06 */ u16 mMtxInitDataIndex;
    /* 0x08 */ u16 mDrawInitDataIndex;
    /* 0x0C */ f32 mRadius;
    /* 0x10 */ Vec3f mMin;
    /* 0x1C */ Vec3f mMax;
} J3DShapeInitData; /* size = 0x28 */

typedef struct J3DShapeDrawInitData {
    /* 0x0 */ u32 mDisplayListSize;
    /* 0x4 */ u32 mDisplayListIndex;
} J3DShapeDrawInitData; /* size = 0x8 */

typedef struct J3DShapeDraw {
    /* 0x0 */ void* vtable;
    /* 0x4 */ u32 mDisplayListSize;
    /* 0x8 */ const u8* mDisplayList;
} J3DShapeDraw; /* size = 0xC */

typedef struct J3DShapeBlock {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ u16 mShapeNum;
    /* 0x0C */ u32 mShapeInitDataOffset;
    /* 0x10 */ u32 mIndexTableOffset;
    /* 0x14 */ u32 mNameTabOffset;
    /* 0x18 */ u32 mVtxDescListOffset;
    /* 0x1C */ u32 mMtxTableOffset;
    /* 0x20 */ u32 mDisplayListDataOffset;
    /* 0x24 */ u32 mMtxInitDataOffset;
    /* 0x28 */ u32 mDrawInitDataOffset;
} J3DShapeBlock;

#pragma cplusplus on
typedef struct J3DShapeFactory {
    u16 getMtxGroupNum(int idx) const { return mpShapeInitData[mpIndexTable[idx]].mMtxGroupNum; }
    void* getVtxDescList(int idx) const {
        return (u8*)mpVtxDescList + mpShapeInitData[mpIndexTable[idx]].mVtxDescListIndex;
    }
    f32 getRadius(int idx) const { return mpShapeInitData[mpIndexTable[idx]].mRadius; }
    const Vec3f& getMin(int idx) const { return mpShapeInitData[mpIndexTable[idx]].mMin; }
    const Vec3f& getMax(int idx) const { return mpShapeInitData[mpIndexTable[idx]].mMax; }

    /* 0x00 */ J3DShapeInitData* mpShapeInitData;
    /* 0x04 */ u16* mpIndexTable;
    /* 0x08 */ void* mpVtxDescList;
    /* 0x0C */ u16* mpMtxTable;
    /* 0x10 */ u8* mpDisplayListData;
    /* 0x14 */ J3DShapeMtxInitData* mpMtxInitData;
    /* 0x18 */ J3DShapeDrawInitData* mpDrawInitData;
    /* 0x1C */ u8* mpVcdVatCmdBuffer;
} J3DShapeFactory; /* size = 0x20 */
#pragma cplusplus reset

extern void* lbl_8049A428[]; /* J3DShape vtable */

/* JSUConvertOffsetToPtr instances */
J3DShapeInitData* fn_800CE234(const void* base, u32 offset);
u16* fn_800CE24C(const void* base, u32 offset);
void* fn_800CE424(const void* base, u32 offset);
J3DShapeDrawInitData* fn_800CEC6C(const void* base, u32 offset);
void* fn_800CEC84(const void* base, u32 offset);
u8* fn_800CEC9C(const void* base, u32 offset);
void* fn_800CECB4(const void* base, u32 offset);

J3DShapeFactory* fn_800CE43C(J3DShapeFactory* self, const J3DShapeBlock* block); /* J3DShapeFactory::J3DShapeFactory */
struct J3DShape* fn_800CE4EC(J3DShapeFactory* self, s32 shapeNo, u32 flags, void* vtxDescList); /* J3DShapeFactory::create */
void fn_800CEA1C(J3DShapeFactory* self, u32 count); /* J3DShapeFactory::allocVcdVatCmdBuffer */

static inline void* J3DShapeFactory_getVtxDescList(const J3DShapeFactory* self, s32 shapeNo) {
    return (u8*)self->mpVtxDescList + self->mpShapeInitData[self->mpIndexTable[shapeNo]].mVtxDescListIndex;
}

/* J3DShapeFactory::calcSizeShapeMtx */
s32 fn_800CEBC4(const J3DShapeFactory* self, u32 flags, s32 shapeNo, s32 mtxGroupNo);
J3DShapeDraw* fn_800E3950(J3DShapeDraw* self, const u8* displayList, u32 displayListSize); /* J3DShapeDraw::J3DShapeDraw */

typedef struct UnkStruct_800D06E8 {
    /* 0x0 */ u8 unk_0x0[0x4];
    /* 0x4 */ u16 unk_0x4;
} UnkStruct_800D06E8;

#pragma cplusplus on
typedef struct J3DJoint {
    struct J3DMaterial* getMesh() { return mMesh; }
    /* The upper four bits of mKind */
    void setMtxType(u8 type) { mKind = (mKind & ~0xF0) | (type << 4); }

    /* 0x00 */ void* mCallBackUserData;
    /* 0x04 */ void* mCallBack;
    /* 0x08 */ void* unk_0x08;
    /* 0x0C */ struct J3DJoint* mChild;
    /* 0x10 */ struct J3DJoint* mYounger;
    /* 0x14 */ u16 mJntNo;
    /* 0x16 */ u8 mKind;
    /* 0x17 */ u8 mScaleCompensate;
    /* 0x18 */ J3DTransformInfo mTransformInfo;
    /* 0x38 */ f32 mBoundingSphereRadius;
    /* 0x3C */ Vec mMin;
    /* 0x48 */ Vec mMax;
    /* 0x54 */ struct J3DMtxCalc* mMtxCalc;
    /* 0x58 */ struct J3DMaterial* mMesh;
} J3DJoint; /* size = 0x5C */
#pragma cplusplus reset

extern J3DTransformInfo lbl_804633E8; /* j3dDefaultTransformInfo */
extern Vec3f lbl_80463570;            /* { 0.0f, 0.0f, 0.0f } */
extern Vec3f lbl_8046357C;            /* { 0.0f, 0.0f, 0.0f } */

#pragma cplusplus on
typedef struct J3DMtxCalc {
    /* 0x08 */ virtual ~J3DMtxCalc();
    /* 0x0C */ virtual void unk_0x0C();
    /* 0x10 */ virtual void unk_0x10();
    /* 0x14 */ virtual void unk_0x14();
    /* 0x18 */ virtual void unk_0x18();
    /* 0x1C */ virtual void unk_0x1C();
    /* 0x20 */ virtual void unk_0x20();
    /* 0x24 */ virtual void init(const Vec& scale, const Mtx mtx);
    /* 0x28 */ virtual void calc();
} J3DMtxCalc; /* size = 0x4 */

typedef int (*J3DJointCallBack)(J3DJoint* joint, int timing);
#pragma cplusplus reset

extern J3DJoint* lbl_8053A9EC;   /* J3DMtxCalc::mJoint */
extern J3DMtxCalc* lbl_8053A9F0; /* J3DJoint::mCurrentMtxCalc */
extern Mtx lbl_80536DF4;         /* J3DSys::mCurrentMtx */
extern struct Vec lbl_80536E24;  /* J3DSys::mCurrentS */
extern struct Vec lbl_80536E30;  /* J3DSys::mParentS */

typedef struct ResTIMG {
    /* 0x00 */ u8 format;
    /* 0x01 */ u8 alphaEnabled;
    /* 0x02 */ u16 width;
    /* 0x04 */ u16 height;
    /* 0x06 */ u8 wrapS;
    /* 0x07 */ u8 wrapT;
    /* 0x08 */ u8 indexTexture;
    /* 0x09 */ u8 unk_0x09[0x17];
} ResTIMG; /* size = 0x20 */

extern void* lbl_8049ADC0[];  /* J3DTexture vtable */
void* fn_80084370(u32 size); /* operator new */

#pragma cplusplus on
typedef struct J3DTexture {
    J3DTexture(u16 num, ResTIMG* res) {
        vtable = lbl_8049ADC0;
        mNum = num;
        unk_0x2 = 0;
        mpRes = res;
    }

    void* operator new(u32 size) { return fn_80084370(size); }

    /* 0x0 */ u16 mNum;
    /* 0x2 */ u16 unk_0x2;
    /* 0x4 */ ResTIMG* mpRes;
    /* 0x8 */ void* vtable;
} J3DTexture; /* size = 0xC */

typedef struct J3DDrawBuffer {
    void setZMtx(f32 (*mtx)[4]) { mpZMtx = mtx; }

    /* 0x00 */ u8 unk_0x00[0x1C];
    /* 0x1C */ f32 (*mpZMtx)[4];
    /* 0x20 */ void* mpCallBackPacket;
} J3DDrawBuffer; /* size = 0x24 */

typedef struct J3DSys {
    struct J3DModel* getModel() { return mModel; }
    J3DDrawBuffer* getDrawBuffer(int idx) { return mDrawBuffer[idx]; }
    void setModel(struct J3DModel* model) { mModel = model; }
    void setMatPacket(struct J3DMatPacket* packet) { mMatPacket = packet; }
    void setTexture(J3DTexture* texture) { mTexture = texture; }
    void onFlag(u32 flag) { mFlags |= flag; }
    void offFlag(u32 flag) { mFlags &= ~flag; }

    /* 0x00 */ Mtx mViewMtx;
    /* 0x30 */ u8 unk_0x30[0x4];
    /* 0x34 */ u32 mFlags;
    /* 0x38 */ struct J3DModel* mModel;
    /* 0x3C */ struct J3DMatPacket* mMatPacket;
    /* 0x40 */ u8 unk_0x40[0x8];
    /* 0x48 */ J3DDrawBuffer* mDrawBuffer[2];
    /* 0x50 */ u8 unk_0x50[0x8];
    /* 0x58 */ J3DTexture* mTexture;
} J3DSys; /* the rest isn't known yet */
#pragma cplusplus reset

extern J3DSys lbl_80536C50; /* j3dSys */

void fn_800C1954(u32 texMap, const u16* texNo); /* patchTexNo_PtrToIdx */

extern void* lbl_8049ADC0[];     /* J3DTexture vtable */

/* The base class, for its virtual functions */
#pragma cplusplus on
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
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual J3DTexMtx* getTexMtx(u32 idx);
    /* 0x54 */ virtual void unkVirtual_0x54();
    /* 0x58 */ virtual void unkVirtual_0x58();
    /* 0x5C */ virtual J3DNBTScale* getNBTScale();
    /* 0x60 */ virtual void unkVirtual_0x60();
    /* 0x64 */ virtual void setTexMtxOffset(u32 offset);
};

/* J3DMaterial, for its virtual functions */
struct J3DMaterialVirtual {
    /* 0x08 */ virtual void calc(const Mtx mtx);
    /* 0x0C */ virtual void calcDiffTexMtx(const Mtx mtx);
    /* 0x10 */ virtual void makeDisplayList();
};

/* J3DMaterialAnm, for its virtual functions */
struct J3DMaterialAnmVirtual {
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void calc(struct J3DMaterial* material) const;
};

struct J3DCurrentMtxInfo {
    /* 0x0 */ u32 mMtxIdxReg[2]; /* matrix index registers A and B */
};

struct J3DCurrentMtx : public J3DCurrentMtxInfo {
    void init() {
        mMtxIdxReg[0] = 0x3CF3CF00;
        mMtxIdxReg[1] = 0x00F3CF3C;
    }

    J3DCurrentMtx& operator=(const J3DCurrentMtxInfo& info) {
        mMtxIdxReg[0] = info.mMtxIdxReg[0];
        mMtxIdxReg[1] = info.mMtxIdxReg[1];
        return *this;
    }

    operator u32*() { return mMtxIdxReg; }
};

struct J3DMaterial;
extern "C" void* lbl_8049A4A0[];                /* J3DMaterial vtable */
extern "C" void fn_800BEBAC(J3DMaterial* self); /* J3DMaterial::initialize */

typedef struct J3DMaterial {
    J3DMaterial() {
        vtable = lbl_8049A4A0;
        mCurrentMtx.init();
        fn_800BEBAC(this);
    }

    J3DShape* getShape() { return mShape; }
    J3DJoint* getJoint() { return mJoint; }
    J3DTexGenBlock* getTexGenBlock() { return mTexGenBlock; }
    J3DNBTScale* getNBTScale() { return mTexGenBlock->getNBTScale(); }
    J3DGXColor* getMatColor(u32 idx) { return mColorBlock->getMatColor(idx); }
    J3DGXColorS10* getTevColor(u32 idx) { return mTevBlock->getTevColor(idx); }
    J3DGXColor* getTevKColor(u32 idx) { return mTevBlock->getTevKColor(idx); }
    J3DTevBlock* getTevBlock() { return mTevBlock; }
    /* NULL unless the pointer is below 0xC0000000 */
    J3DMaterialAnmVirtual* getMaterialAnm() const {
        if ((u32)mMaterialAnm < 0xC0000000) {
            return mMaterialAnm;
        } else {
            return 0;
        }
    }
    void calc(const Mtx mtx) { ((J3DMaterialVirtual*)this)->calc(mtx); }
    void calcDiffTexMtx(const Mtx mtx) { ((J3DMaterialVirtual*)this)->calcDiffTexMtx(mtx); }
    void makeDisplayList() { ((J3DMaterialVirtual*)this)->makeDisplayList(); }
    struct J3DMaterial* getNext() { return mNext; }
    BOOL isDrawModeOpaTexEdge() const { return (mMaterialMode & 3) == 0; }

    /* 0x00 */ void* vtable;
    /* 0x04 */ struct J3DMaterial* mNext;
    /* 0x08 */ J3DShape* mShape;
    /* 0x0C */ J3DJoint* mJoint;
    /* 0x10 */ u32 mMaterialMode;
    /* 0x14 */ u16 mIndex;
    /* 0x18 */ u8 unk_0x18[0x8];
    /* 0x20 */ u32 mDiffFlag;
    /* 0x24 */ J3DColorBlock* mColorBlock;
    /* 0x28 */ struct J3DTexGenBlock* mTexGenBlock;
    /* 0x2C */ J3DTevBlock* mTevBlock;
    /* 0x30 */ J3DIndBlock* mIndBlock;
    /* 0x34 */ J3DPEBlock* mPEBlock;
    /* 0x38 */ struct J3DMaterial* mpOrigMaterial;
    /* 0x3C */ struct J3DMaterialAnmVirtual* mMaterialAnm; /* J3DMaterialAnm */
    /* 0x40 */ J3DCurrentMtx mCurrentMtx;
    /* 0x48 */ void* mSharedDLObj;
} J3DMaterial; /* size = 0x4C */

extern "C" void* lbl_8049A4A0[];                /* J3DMaterial vtable */
extern "C" void* lbl_8049A440[];                /* J3DLockedMaterial vtable */
extern "C" void fn_800BEBAC(J3DMaterial* self); /* J3DMaterial::initialize */
extern "C" void fn_800BFCB0(J3DMaterial* self); /* J3DLockedMaterial::initialize */

/* A material whose display list is ready-made */
typedef struct J3DLockedMaterial : public J3DMaterial {
    J3DLockedMaterial() {
        vtable = lbl_8049A440;
        fn_800BFCB0(this);
    }

    void* operator new(u32 size) { return fn_80084370(size); }
} J3DLockedMaterial; /* size = 0x4C */

/* The blocks of a locked material. Their constructors store the base class' vtable first. */
extern "C" u8 lbl_8049A650[];    /* J3DColorBlock vtable */
extern "C" u8 lbl_8049ABFC[];    /* J3DColorBlockNull vtable */
extern "C" u8 lbl_8049A5E4[];    /* J3DTexGenBlock vtable */
extern "C" u8 lbl_8049AB90[];    /* J3DTexGenBlockNull vtable */
extern "C" void* lbl_8049A598[]; /* J3DIndBlock vtable */
extern "C" void* lbl_8049A54C[]; /* J3DIndBlockNull vtable */
extern "C" u8 lbl_8049A4D0[];    /* J3DPEBlock vtable */
extern "C" u8 lbl_8049AA38[];    /* J3DPEBlockNull vtable */

struct J3DColorBlockNull {
    J3DColorBlockNull() {
        vtable = lbl_8049A650;
        vtable = lbl_8049ABFC;
    }
    void* operator new(u32 size) { return fn_80084370(size); }

    /* 0x0 */ void* vtable;
};

struct J3DTexGenBlockNull {
    J3DTexGenBlockNull() {
        vtable = lbl_8049A5E4;
        vtable = lbl_8049AB90;
    }
    void* operator new(u32 size) { return fn_80084370(size); }

    /* 0x0 */ void* vtable;
};

struct J3DIndBlockNull {
    J3DIndBlockNull() {
        vtable = lbl_8049A598;
        vtable = lbl_8049A54C;
    }
    void* operator new(u32 size) { return fn_80084370(size); }

    /* 0x0 */ void* vtable;
};

struct J3DPEBlockNull {
    J3DPEBlockNull() {
        vtable = lbl_8049A4D0;
        vtable = lbl_8049AA38;
    }
    void* operator new(u32 size) { return fn_80084370(size); }

    /* 0x0 */ void* vtable;
};

typedef struct J3DDisplayListObj {
    J3DDisplayListObj() {
        mpDisplayList[0] = 0;
        mpDisplayList[1] = 0;
        mSize = 0;
        mMaxSize = 0;
    }
    void* operator new(u32 size) { return fn_80084370(size); }

    /* 0x0 */ void* mpDisplayList[2];
    /* 0x8 */ u32 mSize;
    /* 0xC */ u32 mMaxSize;
} J3DDisplayListObj; /* size = 0x10 */

/* J3DDisplayListObj::setSingleDisplayList */
extern "C" void fn_800BC2BC(J3DDisplayListObj* self, void* displayList, u32 size);

/* What a J3DMaterialDLBlock has for each material */
struct J3DDisplayListInit {
    /* 0x0 */ u32 mOffset; /* from this struct */
    /* 0x4 */ u32 mSize;
};

struct J3DPatchingInfo {
    /* 0x0 */ u16 mMatColorOffset;
    /* 0x2 */ u16 mColorChanOffset;
    /* 0x4 */ u16 mTexMtxOffset;
    /* 0x6 */ u16 mTexNoOffset;
    /* 0x8 */ u16 mTevRegOffset;
    /* 0xA */ u16 mFogOffset;
    /* 0xC */ u8 unk_0xC[0x4];
}; /* size = 0x10 */

#pragma cplusplus reset

/* Shared by the joints, the shapes and the materials' and textures' tables */
typedef struct J3DDrawMtxData {
    /* 0x0 */ u16 mEntryNum;
    /* 0x2 */ u16 mDrawFullWgtMtxNum;
    /* 0x4 */ u8* mDrawMtxFlag;
    /* 0x8 */ u16* mDrawMtxIndex;
} J3DDrawMtxData; /* size = 0xC */

#pragma cplusplus on
typedef struct J3DModelHierarchy {
    /* 0x0 */ u16 mType; /* 0: end, 0x12: shape */
    /* 0x2 */ u16 mValue;
} J3DModelHierarchy; /* size = 0x4 */

typedef struct J3DJointTree {
    u16 getJointNum() const { return mJointNum; }
    J3DJoint* getJointNodePointer(u16 idx) const { return mJointNodePointer[idx]; }
    const J3DModelHierarchy* getHierarchy() const { return mHierarchy; }
    void setHierarchy(const J3DModelHierarchy* hierarchy) { mHierarchy = hierarchy; }

    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ const J3DModelHierarchy* mHierarchy;
    /* 0x08 */ u32 mFlags;
    /* 0x0C */ u32 mModelDataType; /* 1: the materials are locked */
    /* 0x10 */ u8 unk_0x10[0x4];
    /* 0x14 */ void* mBasicMtxCalc; /* J3DMtxCalc */
    /* 0x18 */ J3DJoint** mJointNodePointer;
    /* 0x1C */ u16 mJointNum;
    /* 0x1E */ u16 mWEvlpMtxNum;
    /* 0x20 */ u8* mWEvlpMixMtxNum;
    /* 0x24 */ u16* mWEvlpMixMtxIndex;
    /* 0x28 */ f32* mWEvlpMixWeight;
    /* 0x2C */ Mtx* mInvJointMtx;
    /* 0x30 */ u16* mWEvlpImportantMtxIdx;
    /* 0x34 */ J3DDrawMtxData mDrawMtxData;
    /* 0x40 */ u8 unk_0x40[0x4];
    /* 0x44 */ JUTNameTab* mJointName;
} J3DJointTree; /* size = 0x48 */
#pragma cplusplus reset

#pragma cplusplus on
typedef struct J3DMaterialTable {
    J3DMaterial* getMaterialNodePointer(u16 idx) const { return mMaterialNodePointer[idx]; }

    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ u16 mMaterialNum;
    /* 0x06 */ u16 mUniqueMatNum;
    /* 0x08 */ J3DMaterial** mMaterialNodePointer;
    /* 0x0C */ JUTNameTab* mMaterialName;
    /* 0x10 */ void* unk_0x10;
    /* 0x14 */ J3DTexture* mTexture;
    /* 0x18 */ JUTNameTab* mTextureName;
    /* 0x1C */ u16 unk_0x1C;
} J3DMaterialTable; /* size = 0x20 */

typedef struct J3DShapeTable {
    J3DShape* getShapeNodePointer(u16 idx) const { return mShapeNodePointer[idx]; }

    /* 0x0 */ void* vtable;
    /* 0x4 */ u16 mShapeNum;
    /* 0x8 */ J3DShape** mShapeNodePointer;
    /* 0xC */ JUTNameTab* mShapeName;
} J3DShapeTable; /* size = 0x10 */
#pragma cplusplus reset

#pragma cplusplus on
typedef struct J3DModelData {
    J3DJointTree& getJointTree() { return mJointTree; }
    J3DDrawMtxData* getDrawMtxData() { return &mJointTree.mDrawMtxData; }
    J3DShapeTable* getShapeTable() { return &mShapeTable; }
    const J3DModelHierarchy* getHierarchy() const { return mJointTree.getHierarchy(); }
    u16 getJointNum() const { return mJointTree.getJointNum(); }
    J3DJoint* getJointNodePointer(u16 idx) const { return mJointTree.getJointNodePointer(idx); }
    J3DTexture* getTexture() const { return mMaterialTable.mTexture; }
    u16 getDrawMtxNum() const { return mJointTree.mDrawMtxData.mEntryNum; }
    u16 getMaterialNum() const { return mMaterialTable.mMaterialNum; }
    J3DMaterial* getMaterialNodePointer(u16 idx) const { return mMaterialTable.getMaterialNodePointer(idx); }
    u16 getShapeNum() const { return mShapeTable.mShapeNum; }
    struct J3DShape* getShapeNodePointer(u16 idx) const { return mShapeTable.getShapeNodePointer(idx); }
    bool checkBumpFlag() const { return mbHasBumpArray == 1; }
    u32 getModelDataType() const { return mJointTree.mModelDataType; }

    /* 0x00 */ void* vtable;
    /* 0x04 */ const void* mpRawData;
    /* 0x08 */ u32 mFlags;
    /* 0x0C */ u16 mbHasBumpArray;
    /* 0x0E */ u16 mbHasBillboard;
    /* 0x10 */ J3DJointTree mJointTree;
    /* 0x58 */ J3DMaterialTable mMaterialTable;
    /* 0x78 */ J3DShapeTable mShapeTable;
} J3DModelData; /* the rest isn't known yet */
#pragma cplusplus reset

struct J3DMaterialBlock;

#pragma cplusplus on
typedef struct J3DModelLoader {
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void setupBBoardInfo();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void readMaterial(const struct J3DMaterialBlock* block, u32 flags);
    /* 0x30 */ virtual void readMaterial_v21(const struct J3DMaterialBlock* block, u32 flags);
    /* 0x34 */ virtual void readMaterialTable(const struct J3DMaterialBlock* block, u32 flags);
    /* 0x38 */ virtual void readMaterialTable_v21(const struct J3DMaterialBlock* block, u32 flags);

    /* 0x04 */ J3DModelData* mpModelData;
    /* 0x08 */ J3DMaterialTable* mpMaterialTable;
    /* 0x0C */ J3DShapeBlock* mpShapeBlock;
    /* 0x10 */ void* mpMaterialBlock;
    /* 0x14 */ void* mpModelHierarchy;
} J3DModelLoader; /* the virtuals are known up to 0x38 */

extern u8 lbl_8049AC88[]; /* J3DModelLoader_v21's vtable */
extern u8 lbl_8049ACCC[]; /* J3DModelLoader_v26's vtable */
extern "C" J3DModelData* fn_800CC2E8(J3DModelLoader* self, const void* data, u32 flags); /* J3DModelLoader::load */

struct JKRHeap;
extern JKRHeap* lbl_8053A8AC;                /* JKRHeap::sCurrentHeap */
extern "C" s32 fn_80083A68(JKRHeap* heap); /* JKRHeap::getTotalFreeSize */

/* The model loaders as they are built on the stack */
struct J3DModelLoaderObj {
    J3DModelLoaderObj() {
        vtable = lbl_8049ADCC;
        mpModelData = 0;
        mpMaterialTable = 0;
        mpShapeBlock = 0;
        mpMaterialBlock = 0;
        mpModelHierarchy = 0;
        unk_0x18 = 0;
        mEnvelopeSize = 0;
    }
    ~J3DModelLoaderObj() { vtable = lbl_8049ADCC; }

    J3DModelData* load(const void* data, u32 flags) { return fn_800CC2E8((J3DModelLoader*)this, data, flags); }

    /* 0x00 */ void* vtable;
    /* 0x04 */ J3DModelData* mpModelData;
    /* 0x08 */ J3DMaterialTable* mpMaterialTable;
    /* 0x0C */ J3DShapeBlock* mpShapeBlock;
    /* 0x10 */ void* mpMaterialBlock;
    /* 0x14 */ void* mpModelHierarchy;
    /* 0x18 */ u8 unk_0x18;
    /* 0x1A */ u16 mEnvelopeSize;
}; /* size = 0x1C */

struct J3DModelLoader_v21 : J3DModelLoaderObj {
    J3DModelLoader_v21() { vtable = lbl_8049AC88; }
    ~J3DModelLoader_v21() { vtable = lbl_8049AC88; }
};

struct J3DModelLoader_v26 : J3DModelLoaderObj {
    J3DModelLoader_v26() { vtable = lbl_8049ACCC; }
    ~J3DModelLoader_v26() { vtable = lbl_8049ACCC; }
};
#pragma cplusplus reset

typedef struct J3DJointBlock {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ u16 mJointNum;
    /* 0x0C */ u32 mJointInitDataOffset;
    /* 0x10 */ u32 mIndexTableOffset;
    /* 0x14 */ u32 mNameTabOffset;
} J3DJointBlock;

typedef struct J3DEnvelopeBlock {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ u16 mWEvlpMtxNum;
    /* 0x0C */ u32 mWEvlpMixMtxNumOffset;
    /* 0x10 */ u32 mWEvlpMixMtxIndexOffset;
    /* 0x14 */ u32 mWEvlpMixWeightOffset;
    /* 0x18 */ u32 mInvJointMtxOffset;
} J3DEnvelopeBlock;

typedef struct J3DDrawBlock {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ u16 mMtxNum;
    /* 0x0C */ u32 mDrawMtxFlagOffset;
    /* 0x10 */ u32 mDrawMtxIndexOffset;
} J3DDrawBlock;

Mtx* fn_800CE1D4(const void* base, u32 offset); /* JSUConvertOffsetToPtr */

typedef struct J3DMaterialBlock {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ u16 mMaterialNum;
    /* 0x0C */ void* mpMaterialInitData; /* the pointers are offsets from the block */
    /* 0x10 */ void* mpMaterialID;
    /* 0x14 */ void* mpNameTable;
    /* 0x18 */ u32 mIndInitDataOffset;
    /* 0x1C */ u32 mCullModeOffset;
    /* 0x20 */ u32 mMatColorOffset;
    /* 0x24 */ u32 mColorChanNumOffset;
    /* 0x28 */ u32 mColorChanInfoOffset;
    /* 0x2C */ u32 mAmbColorOffset;
    /* 0x30 */ u32 mLightInfoOffset;
    /* 0x34 */ u32 mTexGenNumOffset;
    /* 0x38 */ u32 mTexCoordInfoOffset;
    /* 0x3C */ u32 unk_0x3C;
    /* 0x40 */ u32 mTexMtxInfoOffset;
    /* 0x44 */ u32 unk_0x44;
    /* 0x48 */ u32 mTexNoOffset;
    /* 0x4C */ u32 mTevOrderInfoOffset;
    /* 0x50 */ u32 mTevColorOffset;
    /* 0x54 */ u32 mTevKColorOffset;
    /* 0x58 */ u32 mTevStageNumOffset;
    /* 0x5C */ u32 mTevStageInfoOffset;
    /* 0x60 */ u32 unk_0x60;
    /* 0x64 */ u32 mTevSwapModeTableInfoOffset;
    /* 0x68 */ u32 mFogInfoOffset;
    /* 0x6C */ u32 mAlphaCompInfoOffset;
    /* 0x70 */ u32 mBlendInfoOffset;
    /* 0x74 */ u32 mZModeInfoOffset;
    /* 0x78 */ u32 mZCompLocOffset;
    /* 0x7C */ u32 mDitherOffset;
    /* 0x80 */ u32 mNBTScaleInfoOffset;
} J3DMaterialBlock; /* size = 0x84 */

typedef struct J3DTextureBlock {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ u16 mTextureNum;
    /* 0x0C */ u32 mTextureResOffset;
    /* 0x10 */ u32 mNameTabOffset;
} J3DTextureBlock;

#pragma cplusplus on
typedef struct J3DJointInitData {
    /* 0x00 */ u16 mKind;
    /* 0x02 */ u8 mScaleCompensate;
    /* 0x04 */ J3DTransformInfo mTransformInfo;
    /* 0x24 */ f32 mBoundingSphereRadius;
    /* 0x28 */ Vec3f mMin;
    /* 0x34 */ Vec3f mMax;
} J3DJointInitData; /* size = 0x40 */

typedef struct J3DJointFactory {
    u16 getKind(int idx) const { return mJointInitData[mIndexTable[idx]].mKind; }
    u8 getScaleCompensate(int idx) const { return mJointInitData[mIndexTable[idx]].mScaleCompensate; }
    const J3DTransformInfo& getTransformInfo(int idx) const { return mJointInitData[mIndexTable[idx]].mTransformInfo; }
    f32 getRadius(int idx) const { return mJointInitData[mIndexTable[idx]].mBoundingSphereRadius; }
    const Vec3f& getMin(int idx) const { return mJointInitData[mIndexTable[idx]].mMin; }
    const Vec3f& getMax(int idx) const { return mJointInitData[mIndexTable[idx]].mMax; }

    /* 0x0 */ J3DJointInitData* mJointInitData;
    /* 0x4 */ u16* mIndexTable;
} J3DJointFactory; /* size = 0x8 */

/* J3DTransformInfo::operator=; the original copies x and y of the vectors as paired singles */
static inline void J3DTransformInfo_copy(J3DTransformInfo& __restrict dst, const J3DTransformInfo& __restrict src) {
    dst.mScale.x = src.mScale.x;
    dst.mScale.y = src.mScale.y;
    dst.mScale.z = src.mScale.z;
    *(u32*)&dst.mRotation[0] = *(const u32*)&src.mRotation[0];
    dst.mRotation[2] = src.mRotation[2];
    dst.mTranslate.x = src.mTranslate.x;
    dst.mTranslate.y = src.mTranslate.y;
    dst.mTranslate.z = src.mTranslate.z;
}
#pragma cplusplus reset

void* fn_80084370(u32 size);                                                           /* operator new */
void* fn_80084478(u32 size);                                                           /* operator new[] */
JUTNameTab* fn_8008E97C(JUTNameTab* self, const void* resource);                       /* JUTNameTab::JUTNameTab */
void fn_800BEBAC(J3DMaterial* self);                                                   /* J3DMaterial::initialize */
J3DMaterialFactory* fn_800C8F54(J3DMaterialFactory* self, const J3DMaterialBlock* block);          /* J3DMaterialFactory::J3DMaterialFactory */
void fn_800CA68C(J3DMaterialFactory* self, J3DMaterial* material, s32 idx);
void* fn_800CE1BC(const void* base, u32 offset);                                       /* JSUConvertOffsetToPtr */
J3DJointFactory* fn_800CE264(J3DJointFactory* self, const J3DJointBlock* block);       /* J3DJointFactory::J3DJointFactory */
J3DJoint* fn_800CE2BC(J3DJointFactory* self, s32 idx);                                 /* J3DJointFactory::create */

/* The factory of the older 'MAT2' material blocks */
typedef struct J3DMaterialFactory_v21 {
    /* 0x00 */ u16 mMaterialNum;
    /* 0x04 */ void* mpMaterialInitData;
    /* 0x08 */ u16* mpMaterialID;
    /* 0x0C */ u8 unk_0x0C[0x60];
} J3DMaterialFactory_v21; /* size = 0x6C */

/* J3DMaterialFactory_v21::J3DMaterialFactory_v21 */
J3DMaterialFactory_v21* fn_800DFEFC(J3DMaterialFactory_v21* self, const J3DMaterialBlock* block);
u16 fn_800E00DC(const J3DMaterialFactory_v21* self);                                   /* J3DMaterialFactory_v21::countUniqueMaterials */
void* fn_800844C4(u32 size, s32 alignment);                                            /* operator new[] */
/* J3DMaterialFactory_v21::create */
J3DMaterial* fn_800E0128(J3DMaterialFactory_v21* self, J3DMaterial* material, s32 idx, u32 flags);

J3DMaterialTable* fn_800DFA04(J3DMaterialTable* self);                                 /* J3DMaterialTable::J3DMaterialTable */
void fn_800DF9DC(J3DMaterialTable* self);                                              /* J3DMaterialTable::clear */
void fn_800CDAC0(J3DModelLoader* self, const J3DTextureBlock* block);                  /* J3DModelLoader::readTextureTable */

static inline JUTNameTab* J3DMaterialBlock_newNameTab(const J3DMaterialBlock* block) {
    JUTNameTab* nameTab = fn_80084370(sizeof(JUTNameTab));
    if (nameTab != NULL) {
        nameTab = fn_8008E97C(nameTab, fn_800A64E4(block, (u32)block->mpNameTable));
    }
    return nameTab;
}

static inline JUTNameTab* J3DMaterialDLBlock_newNameTab(const J3DMaterialDLBlock* block) {
    JUTNameTab* nameTab = fn_80084370(sizeof(JUTNameTab));
    if (nameTab != NULL) {
        nameTab = fn_8008E97C(nameTab, fn_800A64E4(block, block->mNameTabOffset));
    }
    return nameTab;
}

/* J3DMaterialFactory::getMaterialID */
static inline u16 J3DMaterialFactory_getMaterialID(const J3DMaterialFactory* factory, s32 idx) {
    return factory->mpMaterialID[idx];
}

static inline JUTNameTab* J3DTextureBlock_newNameTab(const J3DTextureBlock* block) {
    JUTNameTab* nameTab = fn_80084370(sizeof(JUTNameTab));
    if (nameTab != NULL) {
        nameTab = fn_8008E97C(nameTab, fn_800A64E4(block, block->mNameTabOffset));
    }
    return nameTab;
}

void fn_800468C4(const Mtx src, Mtx dst); /* PSMTXCopy */
void fn_800932D4(const Mtx src, Mtx dst, f32 x, f32 y, f32 z); /* JMAMTXApplyScale */
extern const Vec3f lbl_80463558; /* { 1.0f, 1.0f, 1.0f } */
extern const Vec3f lbl_80463564; /* { 1.0f, 1.0f, 1.0f } */
void fn_800C8968(const J3DTransformInfo* info);

/* An animation of one of a material's values: matColor, texMtx, tevColor, tevKColor */
typedef struct J3DMaterialValueAnm {
    /* 0x0 */ u16 mAnmIndex;
    /* 0x2 */ u16 mAnmFlag;
    /* 0x4 */ void* mAnmData;
} J3DMaterialValueAnm; /* size = 0x8 */

static inline void J3DMaterialValueAnm_copy(J3DMaterialValueAnm* dst, const J3DMaterialValueAnm* src) {
    dst->mAnmData = src->mAnmData;
    dst->mAnmIndex = src->mAnmIndex;
    dst->mAnmFlag = src->mAnmFlag;
}

typedef struct J3DTexNoAnm {
    /* 0x0 */ void* vtable;
    /* 0x4 */ u16 mAnmIndex;
    /* 0x6 */ u16 mAnmFlag;
    /* 0x8 */ J3DAnmTexPatternFull* mAnmTexPattern;
} J3DTexNoAnm; /* size = 0xC */

typedef struct J3DMaterialAnm {
    /* 0x00 */ void* vtable;
    /* 0x04 */ J3DMaterialValueAnm mMatColorAnm[2];
    /* 0x14 */ J3DMaterialValueAnm mTexMtxAnm[8];
    /* 0x54 */ J3DTexNoAnm mTexNoAnm[8];
    /* 0xB4 */ J3DMaterialValueAnm mTevColorAnm[4];
    /* 0xD4 */ J3DMaterialValueAnm mTevKColorAnm[4];
} J3DMaterialAnm; /* size = 0xF4 */

#pragma cplusplus on
/* J3DAnmColor, for its virtual functions */
struct J3DAnmColorVirtual {
    /* 0x08 */ virtual ~J3DAnmColorVirtual();
    /* 0x0C */ virtual s32 getKind() const;
    /* 0x10 */ virtual void getColor(u16 idx, GXColor* color) const;
};

/* J3DTexNoAnm, for its virtual functions */
struct J3DTexNoAnmVirtual {
    /* 0x08 */ virtual void calc(u16* texNo) const;
};

typedef struct J3DTextureSRTInfo {
    /* 0x00 */ f32 mScaleX;
    /* 0x04 */ f32 mScaleY;
    /* 0x08 */ s16 mRotation;
    /* 0x0C */ f32 mTranslationX;
    /* 0x10 */ f32 mTranslationY;
} J3DTextureSRTInfo; /* size = 0x14 */

extern "C" {
/* J3DAnmTextureSRTKey::calcTransform */
void fn_800C5134(const J3DAnmTextureSRTKey* self, f32 frame, u16 idx, J3DTextureSRTInfo* srt);
/* J3DAnmTevRegKey::getTevColorReg */
void fn_800C6334(const J3DAnmTevRegKey* self, u16 idx, GXColorS10* color);
/* J3DAnmTevRegKey::getTevKonstReg */
void fn_800C6600(const J3DAnmTevRegKey* self, u16 idx, GXColor* color);
}

/* The classes behind J3DMaterialValueAnm, for their calc functions */
struct J3DMatColorAnm {
    void calc(GXColor* color) const { mAnmColor->getColor(mAnmIndex, color); }

    /* 0x0 */ u16 mAnmIndex;
    /* 0x2 */ u16 mAnmFlag;
    /* 0x4 */ const J3DAnmColorVirtual* mAnmColor;
}; /* size = 0x8 */

struct J3DTevColorAnm {
    void calc(GXColorS10* color) const { fn_800C6334(mAnmTevReg, mAnmIndex, color); }

    /* 0x0 */ u16 mAnmIndex;
    /* 0x2 */ u16 mAnmFlag;
    /* 0x4 */ const J3DAnmTevRegKey* mAnmTevReg;
}; /* size = 0x8 */

struct J3DTevKColorAnm {
    void calc(GXColor* color) const { fn_800C6600(mAnmTevReg, mAnmIndex, color); }

    /* 0x0 */ u16 mAnmIndex;
    /* 0x2 */ u16 mAnmFlag;
    /* 0x4 */ const J3DAnmTevRegKey* mAnmTevReg;
}; /* size = 0x8 */

/* J3DAnmTextureSRTKey::getTransform */
static inline void J3DAnmTextureSRTKey_getTransform(const J3DAnmTextureSRTKey* anm, u16 idx,
                                                    J3DTextureSRTInfo* srt) {
    fn_800C5134(anm, anm->mFrame, idx, srt);
}

/* J3DTexMtxAnm::calc */
static inline void J3DTexMtxAnm_calc(const J3DMaterialValueAnm* anm, J3DTextureSRTInfo* srt) {
    J3DAnmTextureSRTKey_getTransform((const J3DAnmTextureSRTKey*)anm->mAnmData, anm->mAnmIndex, srt);
}
#pragma cplusplus reset

typedef struct GXVtxAttrFmtList {
    /* 0x0 */ s32 mAttr; /* GXAttr */
    /* 0x4 */ s32 mCnt;  /* GXCompCnt */
    /* 0x8 */ s32 mType; /* GXCompType */
    /* 0xC */ u8 mFrac;
} GXVtxAttrFmtList; /* size = 0x10 */

typedef struct J3DVertexData {
    /* 0x00 */ u32 mVtxNum;
    /* 0x04 */ u32 mNrmNum;
    /* 0x08 */ u32 mColNum;
    /* 0x0C */ u32 mTexCoordNum;
    /* 0x10 */ u32 mPacketNum;
    /* 0x14 */ GXVtxAttrFmtList* mVtxAttrFmtList;
    /* 0x18 */ void* mVtxPosArray;
    /* 0x1C */ void* mVtxNrmArray;
    /* 0x20 */ void* mVtxNBTArray;
    /* 0x24 */ void* mVtxColorArray[2];
    /* 0x2C */ void* mVtxTexCoordArray[8];
    /* 0x4C */ u8 mVtxPosFrac;
    /* 0x50 */ s32 mVtxPosType; /* GXCompType */
    /* 0x54 */ u8 mVtxNrmFrac;
    /* 0x58 */ s32 mVtxNrmType; /* GXCompType */
} J3DVertexData; /* size = 0x5C */

typedef struct J3DVertexBlock {
    /* 0x00 */ u32 mBlockType;
    /* 0x04 */ u32 mBlockSize;
    /* 0x08 */ u32 mVtxAttrFmtListOffset;
    /* 0x0C */ u32 mVtxPosArrayOffset;
    /* 0x10 */ u32 mVtxNrmArrayOffset;
    /* 0x14 */ u32 mVtxNBTArrayOffset;
    /* 0x18 */ u32 mVtxColorArrayOffset[2];
    /* 0x20 */ u32 mVtxTexCoordArrayOffset[8];
} J3DVertexBlock; /* size = 0x40 */

void* fn_800CE1EC(const void* base, u32 offset);             /* JSUConvertOffsetToPtr */
GXVtxAttrFmtList* fn_800CE204(const void* base, u32 offset); /* JSUConvertOffsetToPtr */

#pragma cplusplus on
/* The component type of an attribute in a vertex format list */
static inline s32 getFmtType(GXVtxAttrFmtList* fmtList, s32 attr) {
    s32 listAttr;
    for (; (listAttr = fmtList->mAttr) != 0xFF; fmtList++) { /* GX_VA_NULL */
        if (listAttr == attr) {
            return fmtList->mType;
        }
    }
    return 4; /* GX_F32 */
}
#pragma cplusplus reset

typedef struct J3DVertexBuffer {
    /* 0x00 */ J3DVertexData* mVtxData;
    /* 0x04 */ void* mVtxPosArray[2];
    /* 0x0C */ void* mVtxNrmArray[2];
    /* 0x14 */ void* mVtxColArray[2];
    /* 0x1C */ u8 unk_0x1C[0x10];
    /* 0x2C */ void* mCurrentVtxPos;
    /* 0x30 */ void* mCurrentVtxNrm;
    /* 0x34 */ void* mCurrentVtxCol;
} J3DVertexBuffer; /* size = 0x38 */

/* J3DVertexBuffer::frameInit */
static inline void J3DVertexBuffer_frameInit(J3DVertexBuffer* self) {
    self->mCurrentVtxPos = self->mVtxPosArray[0];
    self->mCurrentVtxNrm = self->mVtxNrmArray[0];
    self->mCurrentVtxCol = self->mVtxColArray[0];
}

typedef f32 Mtx33[3][3];

#pragma cplusplus on
typedef struct J3DMtxBuffer {
    void swapDrawMtx() {
        Mtx* tmp = mpDrawMtxArr[0][mCurrentViewNo];
        mpDrawMtxArr[0][mCurrentViewNo] = mpDrawMtxArr[1][mCurrentViewNo];
        mpDrawMtxArr[1][mCurrentViewNo] = tmp;
    }
    void swapNrmMtx() {
        Mtx33* tmp = mpNrmMtxArr[0][mCurrentViewNo];
        mpNrmMtxArr[0][mCurrentViewNo] = mpNrmMtxArr[1][mCurrentViewNo];
        mpNrmMtxArr[1][mCurrentViewNo] = tmp;
    }
    Mtx* getDrawMtxPtr() const { return mpDrawMtxArr[1][mCurrentViewNo]; }
    Mtx33* getNrmMtxPtr() const { return mpNrmMtxArr[1][mCurrentViewNo]; }
    Mtx33* getBumpMtxPtr(int idx) const { return mpBumpMtxArr[1][idx][mCurrentViewNo]; }
    f32 (*getAnmMtx(int idx) const)[4] { return mpAnmMtx[idx]; }
    void setScaleFlag(int idx, u8 flag) { mpScaleFlagArr[idx] = flag; }

    /* 0x00 */ void* mJointTree;
    /* 0x04 */ u8* mpScaleFlagArr;
    /* 0x08 */ u8* mpEvlpScaleFlagArr;
    /* 0x0C */ Mtx* mpAnmMtx;
    /* 0x10 */ Mtx* mpWeightEvlpMtx;
    /* 0x14 */ Mtx** mpDrawMtxArr[2];
    /* 0x1C */ Mtx33** mpNrmMtxArr[2];
    /* 0x24 */ Mtx33*** mpBumpMtxArr[2];
    /* 0x2C */ u32 unk_0x2C;
    /* 0x30 */ u32 mCurrentViewNo;
} J3DMtxBuffer; /* size = 0x34 */

typedef struct J3DTexMtxObj {
    f32 (*getMtx(u16 idx))[4] { return mpTexMtx[0][idx]; }

    /* 0x0 */ Mtx* mpTexMtx[2];
} J3DTexMtxObj; /* the rest isn't known yet */

/* J3DMatPacket, for its virtual functions */
struct J3DMatPacketVirtual {
    /* 0x08 */ virtual bool entry(J3DDrawBuffer* buffer);
};

typedef struct J3DMatPacket {
    bool entry(J3DDrawBuffer* buffer) { return ((J3DMatPacketVirtual*)this)->entry(buffer); }
    u32 isLocked() const { return mFlags & 1; }
    void setShapePacket(struct J3DShapePacket* packet) { mpShapePacket = packet; }
    void setMaterialAnmID(J3DMaterialAnmVirtual* materialAnm) { mpMaterialAnm = materialAnm; }
    void setInitShapePacket(struct J3DShapePacket* packet) { mpInitShapePacket = packet; }
    void setMaterial(J3DMaterial* material) { mpMaterial = material; }
    void setTexture(J3DTexture* texture) { mpTexture = texture; }
    void setMaterialID(u32 id) { mDiffFlag = id; }
    void setDisplayListObj(void* displayListObj) { mpDisplayListObj = displayListObj; }
    void lock() { mFlags |= 1; }

    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[0xC];
    /* 0x10 */ u32 mFlags; /* 1: locked */
    /* 0x14 */ u8 unk_0x14[0xC];
    /* 0x20 */ void* mpDisplayListObj; /* J3DDisplayListObj */
    /* 0x24 */ void* mpTexMtxObj;
    /* 0x28 */ struct J3DShapePacket* mpInitShapePacket;
    /* 0x2C */ struct J3DShapePacket* mpShapePacket;
    /* 0x30 */ J3DMaterial* mpMaterial;
    /* 0x34 */ u32 mDiffFlag;
    /* 0x38 */ J3DTexture* mpTexture;
    /* 0x3C */ J3DMaterialAnmVirtual* mpMaterialAnm;
} J3DMatPacket; /* size = 0x40 */

typedef struct J3DShapePacket {
    void setShape(struct J3DShape* shape) { mShape = shape; }
    void setModel(struct J3DModel* model) { mModel = model; }
    J3DTexMtxObj* getTexMtxObj() { return mpTexMtxObj; }

    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ J3DTexMtxObj* mpTexMtxObj;
    /* 0x28 */ struct J3DShape* mShape;
    /* 0x2C */ J3DMtxBuffer* mpMtxBuffer;
    /* 0x30 */ Mtx* mpBaseMtxPtr;
    /* 0x34 */ u8 unk_0x34[0x4];
    /* 0x38 */ struct J3DModel* mModel;
} J3DShapePacket; /* size = 0x3C */

/* J3DModel, for its virtual functions */
struct J3DModelVirtual {
    /* 0x08 */ virtual void update();
    /* 0x0C */ virtual void entry();
    /* 0x10 */ virtual void calc();
};

typedef void (*J3DCalcCallBack)(struct J3DModel* model, u32 timing);

typedef struct J3DModel {
    J3DModelData* getModelData() { return mModelData; }
    J3DMatPacket* getMatPacket(u16 idx) const { return &mMatPacket[idx]; }
    J3DShapePacket* getShapePacket(u16 idx) const { return &mShapePacket[idx]; }
    f32 (*getAnmMtx(int jointNo) const)[4] { return mMtxBuffer->getAnmMtx(jointNo); }
    Mtx33* getNrmMtxPtr() const { return mMtxBuffer->getNrmMtxPtr(); }
    Mtx33* getBumpMtxPtr(int idx) const { return mMtxBuffer->getBumpMtxPtr(idx); }
    Mtx* getDrawMtxPtr() const { return mMtxBuffer->getDrawMtxPtr(); }
    u32 checkFlag(u32 flag) const { return mFlags & flag; }
    u32 getMtxCalcMode() const { return mFlags & 3; }
    bool isCpuSkinningOn() const { return checkFlag(4) && checkFlag(8); }

    /* 0x00 */ void* vtable;
    /* 0x04 */ J3DModelData* mModelData;
    /* 0x08 */ u32 mFlags;
    /* 0x0C */ u32 mDiffFlag;
    /* 0x10 */ J3DCalcCallBack mCalcCallBack;
    /* 0x14 */ u32 mUserArea;
    /* 0x18 */ Vec mBaseScale;
    /* 0x24 */ Mtx mBaseTransformMtx;
    /* 0x54 */ Mtx mInternalView;
    /* 0x84 */ J3DMtxBuffer* mMtxBuffer;
    /* 0x88 */ J3DVertexBuffer mVertexBuffer;
    /* 0xC0 */ J3DMatPacket* mMatPacket;
    /* 0xC4 */ J3DShapePacket* mShapePacket;
    /* 0xC8 */ void* mDeformData;
    /* 0xCC */ void* mSkinDeform;
    /* 0xD0 */ void* mVtxColorCalc;
    /* 0xD4 */ void* unk_0xD4;
    /* 0xD8 */ void* unk_0xD8;
} J3DModel; /* size = 0xDC */
#pragma cplusplus reset

void fn_80046898(Mtx mtx); /* PSMTXIdentity */
void* fn_800671B0(void* block, void* ctor, void* dtor, u32 size, u32 count); /* __construct_new_array */
void fn_800BC900(void);    /* J3DShapePacket::J3DShapePacket */
void fn_800BC958(void);    /* J3DShapePacket::~J3DShapePacket */

void fn_800BF700(J3DMaterial* self);  /* J3DMaterial::setCurrentMtx */
extern u32 lbl_8053A9E0;              /* J3DDrawBuffer::entryNum */
void fn_800C8C10(J3DJoint* self);     /* J3DJoint::entryIn */
void fn_800DF908(J3DModelData* self); /* J3DModelData::syncJ3DSysFlags */
extern J3DMtxBuffer* lbl_8053A9E8; /* J3DMtxCalc::mMtxBuffer */

void fn_800468F8(const Mtx a, const Mtx b, Mtx ab);             /* PSMTXConcat */
void fn_800BBADC(const J3DTransformInfo* info, f32 (*dst)[4]); /* J3DGetTranslateRotateMtx */

static inline BOOL checkScaleOne(const struct Vec* scale) {
    if (scale->x == 1.0f && scale->y == 1.0f && scale->z == 1.0f) {
        return TRUE;
    }
    return FALSE;
}

void fn_80040FEC(void* addr, u32 size); /* DCStoreRangeNoSync */
void fn_800C33A0(J3DModel* self);     /* J3DModel::calcNrmMtx */
void fn_800C33C4(J3DModel* self);     /* J3DModel::calcBumpMtx */
void fn_800C34C4(J3DModel* self);     /* J3DModel::calcBBoardMtx */
/* J3DMtxBuffer::calcDrawMtx */
void fn_800E413C(J3DMtxBuffer* self, u32 mode, const struct Vec* scale, const Mtx* baseMtx);
/* J3DCalcViewBaseMtx */
void fn_800E46C0(const Mtx a, const struct Vec* scale, const Mtx b, Mtx ab);
void fn_800E43B4(J3DMtxBuffer* self); /* J3DMtxBuffer::calcNrmMtx */
void fn_800E4570(J3DMtxBuffer* self); /* J3DMtxBuffer::calcBBoardMtx */
/* J3DShape::calcNBTScale */
void fn_800BCDEC(struct J3DShape* self, const f32* scale, Mtx33* nrmMtx, Mtx33* bumpMtx);

extern void* lbl_8049A8B8[]; /* J3DModel vtable */

J3DVertexBuffer* dtor_800BB738(J3DVertexBuffer* self, s16 flag); /* J3DVertexBuffer::~J3DVertexBuffer */

#pragma cplusplus on
/* J3DJointTree, for its virtual functions */
struct J3DJointTreeVirtual {
    /* 0x08 */ virtual void calc(J3DMtxBuffer* mtxBuffer, const Vec& scale, const Mtx& mtx);
};

/* The classes of J3DModel's last two members, for their virtual functions */
struct UnkClass_J3DModel_0xD4 {
    /* 0x08 */ virtual void calc(J3DModel* model);
};

struct UnkClass_J3DModel_0xD8 {
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void calc(J3DModelData* modelData);
};
#pragma cplusplus reset

extern const struct Vec lbl_80463408; /* j3dDefaultScale */

struct J3DDeformData;
void fn_800C7954(struct J3DDeformData* self, J3DModel* model); /* J3DDeformData::deform */
void fn_800E3898(void* self, J3DModel* model);                 /* J3DSkinDeform::deform */
void fn_800E3920(void* self, J3DModel* model);                 /* J3DVtxColorCalc::calc */
void fn_800E3F1C(J3DMtxBuffer* self);                          /* J3DMtxBuffer::calcWeightEnvelopeMtx */

typedef struct UnkStruct_800C35C0 {
    /* 0x00 */ u8 unk_0x00[0x38];
    /* 0x38 */ void* vtable;
} UnkStruct_800C35C0; /* size = 0x3C */

extern void* lbl_8049A8DC[]; /* UnkStruct_800C35C0 vtable */

UnkStruct_800C35C0* fn_800E39DC(UnkStruct_800C35C0* self);                 /* J3DMtxBuffer::initialize */
s32 fn_800E3A20(J3DMtxBuffer* self, J3DModelData* modelData, u32 viewNum); /* J3DMtxBuffer::create */
void fn_800BB680(J3DVertexBuffer* self, J3DVertexData* data);              /* J3DVertexBuffer::setVertexData */
s32 fn_800C28F8(J3DModel* self, J3DModelData* modelData);                  /* J3DModel::createShapePacket */
s32 fn_800C29B4(J3DModel* self, J3DModelData* modelData, u32 flags);       /* J3DModel::createMatPacket */
void fn_800C34F8(J3DModel* self);                                          /* J3DModel::prepareShapePackets */

/* The vertex data follows the shape table, at 0x88 */
static inline J3DVertexData* J3DModelData_getVertexData(J3DModelData* self) {
    return (J3DVertexData*)(self + 1);
}

typedef struct J3DModelInfoBlock {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ u16 mFlags;
    /* 0x0C */ u32 mPacketNum;
    /* 0x10 */ u32 mVtxNum;
    /* 0x14 */ u32 mHierarchyOffset;
} J3DModelInfoBlock;

J3DModelHierarchy* fn_800CE21C(const void* base, u32 offset); /* JSUConvertOffsetToPtr */

extern u8 lbl_80498B20[]; /* J3DMtxCalc's vtable */
extern u8 lbl_8049AD94[]; /* J3DMtxCalcNoAnmBase's vtable */
extern u8 lbl_8049AD68[]; /* J3DMtxCalcNoAnm's vtable, Basic */
extern u8 lbl_8049AD3C[]; /* J3DMtxCalcNoAnm's vtable, Softimage */
extern u8 lbl_8049AD10[]; /* J3DMtxCalcNoAnm's vtable, Maya */

#pragma cplusplus on
/* The matrix calculators as they are allocated */
struct J3DMtxCalcObj {
    J3DMtxCalcObj() { vtable = lbl_80498B20; }

    void* operator new(u32 size) { return fn_80084370(size); }

    /* 0x0 */ void* vtable;
}; /* size = 0x4 */

struct J3DMtxCalcNoAnmBase : J3DMtxCalcObj {
    J3DMtxCalcNoAnmBase() { vtable = lbl_8049AD94; }
};

struct J3DMtxCalcNoAnmBasic : J3DMtxCalcNoAnmBase {
    J3DMtxCalcNoAnmBasic() { vtable = lbl_8049AD68; }
};

struct J3DMtxCalcNoAnmSoftimage : J3DMtxCalcNoAnmBase {
    J3DMtxCalcNoAnmSoftimage() { vtable = lbl_8049AD3C; }
};

struct J3DMtxCalcNoAnmMaya : J3DMtxCalcNoAnmBase {
    J3DMtxCalcNoAnmMaya() { vtable = lbl_8049AD10; }
};
#pragma cplusplus reset

/* new UnkStruct_800C35C0, a J3DMtxBuffer with a vtable */
static inline J3DMtxBuffer* UnkStruct_800C35C0_new(void) {
    UnkStruct_800C35C0* mtxBuffer = (UnkStruct_800C35C0*)fn_80084370(sizeof(UnkStruct_800C35C0));
    if (mtxBuffer != NULL) {
        mtxBuffer->vtable = lbl_8049A8DC;
        fn_800E39DC(mtxBuffer);
    }
    return (J3DMtxBuffer*)mtxBuffer;
}

typedef struct J3DFrameCtrl {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 mAttribute;
    /* 0x05 */ u8 mState;
    /* 0x06 */ s16 mStart;
    /* 0x08 */ s16 mEnd;
    /* 0x0A */ s16 mLoop;
    /* 0x0C */ f32 mRate;
    /* 0x10 */ f32 mFrame;
} J3DFrameCtrl; /* size = 0x14 */

typedef struct J3DDeformer J3DDeformer;

/* The normals that share a vertex: where they come from and where they go (0xFFFF: nowhere) */
typedef struct J3DClusterVertex {
    /* 0x0 */ u16 mNum;
    /* 0x4 */ u16* mSrcIdx;
    /* 0x8 */ u16* mDstIdx;
} J3DClusterVertex; /* size = 0xC */

typedef struct J3DCluster {
    /* 0x00 */ f32 mMaxAngle;
    /* 0x04 */ f32 mMinAngle;
    /* 0x08 */ u8 unk_0x08[0x4];
    /* 0x0C */ u8 mFlags;
    /* 0x0D */ u8 unk_0x0D[0x3];
    /* 0x10 */ u16 mKeyNum;
    /* 0x12 */ u16 mPosNum;
    /* 0x14 */ u16 mNrmNum;
    /* 0x16 */ u16 mVertexNum;
    /* 0x18 */ u16* mPosDstIdx;
    /* 0x1C */ J3DClusterVertex* mClusterVertex;
    /* 0x20 */ J3DDeformer* mDeformer;
} J3DCluster; /* size = 0x24 */

/* The top three bits of an index negate the vector's x, y and z */
typedef struct J3DClusterKey {
    /* 0x0 */ u8 unk_0x0[0x4];
    /* 0x4 */ u16* mPosIdx;
    /* 0x8 */ u16* mNrmIdx;
} J3DClusterKey; /* size = 0xC */

typedef struct J3DDeformData {
    /* 0x0 */ u16 mClusterNum;
    /* 0x4 */ void* unk_0x4;
    /* 0x8 */ J3DCluster* mClusterPointer;
    /* 0xC */ J3DClusterKey* mClusterKeyPointer;
    /* 0x10 */ u8 unk_0x10[0x8];
    /* 0x18 */ f32* mVtxPos;
    /* 0x1C */ f32* mVtxNrm;
} J3DDeformData; /* the rest isn't known yet */

static inline J3DClusterKey* J3DDeformData_getClusterKeyPointer(J3DDeformData* self, u16 idx) {
    return &self->mClusterKeyPointer[idx];
}

static inline J3DCluster* J3DDeformData_getClusterPointer(J3DDeformData* self, u16 idx) {
    return &self->mClusterPointer[idx];
}

/* The base class of J3DAnmClusterFull / J3DAnmClusterKey, for its virtual functions */
#pragma cplusplus on
struct J3DAnmCluster {
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual s32 getKind() const;
    /* 0x10 */ virtual f32 getWeight(u16 idx) const;
};
#pragma cplusplus reset

struct J3DDeformer {
    /* 0x00 */ J3DDeformData* mDeformData;
    /* 0x04 */ struct J3DAnmCluster* mAnmCluster;
    /* 0x08 */ f32* mWeightList;
    /* 0x0C */ f32* mNrmList;
    /* 0x10 */ u32 mFlags;
}; /* the rest isn't known yet */

static inline void J3DVertexBuffer_swapVtxPosArrayPointer(J3DVertexBuffer* self) {
    void* tmp = self->mVtxPosArray[0];
    self->mVtxPosArray[0] = self->mVtxPosArray[1];
    self->mVtxPosArray[1] = tmp;
}

static inline void J3DVertexBuffer_swapVtxNrmArrayPointer(J3DVertexBuffer* self) {
    void* tmp = self->mVtxNrmArray[0];
    self->mVtxNrmArray[0] = self->mVtxNrmArray[1];
    self->mVtxNrmArray[1] = tmp;
}

extern void* lbl_8049A908[]; /* J3DAnmColorKey vtable */
extern void* lbl_8049A9CC[]; /* vtable of a class derived from J3DAnmTransformFull or J3DAnmTransformKey */
extern void* lbl_8049A9E0[]; /* its base class's vtable, derived from J3DAnmTransform */

extern void* lbl_804994B0[]; /* JUTNameTab vtable */
extern void* lbl_8049A9BC[]; /* J3DAnmTextureSRTKey vtable */
extern void* lbl_8049AA08[]; /* J3DAnmBase vtable */
extern void* lbl_8049AA18[]; /* J3DMaterialAnm vtable */
extern void* lbl_8049AE4C[]; /* J3DAnmVisibilityFull vtable */
extern void* lbl_8049AE5C[]; /* J3DAnmTransformKey vtable */
extern const GXColor lbl_8053BBA8; /* j3dDefaultColInfo */
extern const GXColor lbl_8053BBAC; /* j3dDefaultAmbInfo */
extern const GXColor lbl_8053BC70;

void dtor_80084580(void* ptr);
void fn_80066F84(void* array, void* dtor, u32 size, u32 count); /* __destroy_arr */
J3DMaterialValueAnm* dtor_800C781C(J3DMaterialValueAnm* self, s16 flag); /* J3DMatColorAnm::~J3DMatColorAnm */
J3DMaterialValueAnm* dtor_800C7858(J3DMaterialValueAnm* self, s16 flag); /* J3DTexMtxAnm::~J3DTexMtxAnm */
J3DTexNoAnm* dtor_800C7894(J3DTexNoAnm* self, s16 flag);                 /* J3DTexNoAnm::~J3DTexNoAnm */
J3DMaterialValueAnm* dtor_800C78DC(J3DMaterialValueAnm* self, s16 flag); /* J3DTevColorAnm::~J3DTevColorAnm */
extern void* lbl_8049AA28[];                                       /* J3DTexNoAnm vtable */
J3DMaterialValueAnm* dtor_800C7918(J3DMaterialValueAnm* self, s16 flag); /* J3DTevKColorAnm::~J3DTevKColorAnm */

s32 fn_800CAB34(J3DMaterialFactory* factory, void* material, s32 idx, u32 flags);
s32 fn_800CAD8C(J3DMaterialFactory* factory, void* material, s32 idx, u32 flags);
s32 fn_800CAEC8(J3DMaterialFactory* factory, void* material, s32 idx, u32 flags);
s32 fn_800BEA6C(s32 flags);                     /* J3DMaterial::calcSizeColorBlock */
s32 fn_800BEABC(s32 flags);                     /* J3DMaterial::calcSizeTexGenBlock */
s32 fn_800BEAE8(s32 tevStageNum);               /* J3DMaterial::calcSizeTevBlock */
s32 fn_800BEB30(s32 flags);                     /* J3DMaterial::calcSizeIndBlock */
u32 fn_800BEB44(u32 peFlag, u32 materialMode); /* J3DMaterial::calcSizePEBlock */

J3DMaterial* fn_800C92E8(J3DMaterialFactory* self, J3DMaterial* material, s32 idx, u32 flags); /* createNormalMaterial */
J3DMaterial* fn_800C9D20(J3DMaterialFactory* self, J3DMaterial* material, s32 idx, u32 flags); /* createPatchedMaterial */
J3DMaterial* fn_800CA7F0(J3DMaterialFactory* self, J3DMaterial* material, s32 idx, u32 flags); /* createLockedMaterial */
u8* fn_800CBEC0(u8* base, u32 offset);
u8* fn_800CBED8(u8* base, u32 offset);
u8* fn_800CBEF0(u8* base, u32 offset);
GXColorS10* fn_800B187C(const void* base, u32 offset);
GXColor* fn_800B18F4(const void* base, u32 offset);
u32* fn_800B190C(const void* base, u32 offset);
struct J3DNBTScaleInfo* fn_800CBF08(const void* base, u32 offset);
struct J3DZModeInfo* fn_800CBF20(const void* base, u32 offset);
struct J3DBlendInfo* fn_800CBF38(const void* base, u32 offset);
struct J3DAlphaCompInfo* fn_800CBF50(const void* base, u32 offset);
struct J3DFog* fn_800CBF68(const void* base, u32 offset);
struct J3DTevSwapModeTableInfo* fn_800CBF80(const void* base, u32 offset);
void* fn_800CBF98(const void* base, u32 offset);
struct J3DTevStageInfo* fn_800CBFB0(const void* base, u32 offset);
struct J3DTevOrderInfo* fn_800CBFC8(const void* base, u32 offset);
struct J3DTexMtxInfo* fn_800CBFE0(const void* base, u32 offset);
void* fn_800CBFF8(const void* base, u32 offset);
struct J3DTexCoordInfo* fn_800CC010(const void* base, u32 offset);
void* fn_800CC028(const void* base, u32 offset);
struct J3DColorChanInfo* fn_800CC040(const void* base, u32 offset);
struct J3DIndInitData* fn_800CC058(const void* base, u32 offset);
J3DMaterialInitData* fn_800CC070(const void* base, u32 offset);

/* J3DAnmBase::J3DAnmBase */
static inline void J3DAnmBase_ct(J3DAnmBase* self) {
    self->vtable = lbl_8049AA08;
    self->mAttribute = 0;
    self->unk_0x5 = 0;
    self->mFrameMax = 0;
    self->mFrame = 0.0f;
}

/* J3DAnmColor::J3DAnmColor */
static inline J3DAnmColor* J3DAnmColor_ct(J3DAnmColor* self) {
    J3DAnmBase_ct(&self->base);
    self->base.vtable = lbl_8049A930;
    self->unk_0x0C = 0;
    self->unk_0x0E = 0;
    self->unk_0x10 = 0;
    self->unk_0x12 = 0;
    self->mUpdateMaterialNum = 0;
    self->mUpdateMaterialID = NULL;
    fn_8008E93C(&self->mUpdateMaterialName);
    return self;
}

/* The constructor of UnkStruct_800C54B4's base class */
static inline void UnkStruct_800C54B4_baseCt(UnkStruct_800C54B4* self) {
    J3DAnmBase_ct(&self->base);
    self->base.vtable = lbl_8049A96C;
    self->unk_0xC = 0;
    self->unk_0xE = 0;
    self->unk_0x10 = NULL;
    self->unk_0x14 = NULL;
}

#pragma cplusplus on
/* J3DModel::initialize */
extern "C" void fn_800C2710(J3DModel* self) {
    self->mModelData = 0;
    self->mFlags = 0;
    self->mDiffFlag = 0;
    self->mCalcCallBack = 0;
    self->mUserArea = 0;
    self->mBaseScale.x = 1.0f;
    self->mBaseScale.y = 1.0f;
    self->mBaseScale.z = 1.0f;
    fn_80046898(self->mBaseTransformMtx);
    fn_80046898(self->mInternalView);
    self->mMtxBuffer = 0;
    self->mMatPacket = 0;
    self->mShapePacket = 0;
    self->mDeformData = NULL;
    self->mSkinDeform = NULL;
    self->mVtxColorCalc = NULL;
    self->unk_0xD4 = NULL;
    self->unk_0xD8 = NULL;
}

extern "C" s32 fn_800C2794(J3DModel* self, J3DModelData* modelData, u32 flags, u32 viewNum) {
    s32 ret;

    self->mModelData = modelData;
    self->mMtxBuffer = UnkStruct_800C35C0_new();

    ret = fn_800E3A20(self->mMtxBuffer, modelData, viewNum);
    if (ret != 0) {
        return ret;
    }

    ret = fn_800C28F8(self, modelData);
    if (ret != 0) {
        return ret;
    }

    ret = fn_800C29B4(self, modelData, flags);
    if (ret != 0) {
        return ret;
    }

    fn_800BB680(&self->mVertexBuffer, J3DModelData_getVertexData(modelData));
    fn_800C34F8(self);

    if (flags & 0x1) {
        self->mFlags |= 0x1;
    }
    if (flags & 0x2) {
        self->mFlags |= 0x2;
    }
    if (flags & 0x10) {
        self->mFlags |= 0x10;
    }
    if (flags & 0x20000) {
        self->mFlags |= 0x20000;
    }
    if (flags & 0x40000) {
        self->mFlags |= 0x40000;
    }
    if (flags & 0x80000) {
        self->mFlags |= 0x80000;
    }
    if (flags & 0x4) {
        self->mFlags |= 0x4;
    }
    if (flags & 0x8) {
        self->mFlags |= 0x8;
    }

    return 0;
}

/* new J3DShapePacket[count] */
static inline J3DShapePacket* J3DShapePacket_newArray(u32 count) {
    return (J3DShapePacket*)fn_800671B0(fn_80084478(count * sizeof(J3DShapePacket) + 0x10), (void*)fn_800BC900,
                                        (void*)fn_800BC958, sizeof(J3DShapePacket), count);
}

extern "C" {
void fn_800BC69C(void);                                       /* J3DMatPacket::J3DMatPacket */
void fn_800BC6F8(void);                                       /* J3DMatPacket::~J3DMatPacket */
void fn_800BC764(J3DMatPacket* self, J3DShapePacket* packet); /* J3DMatPacket::addShapePacket */
s32 fn_800BC254(void* self);                                  /* J3DDisplayListObj::single_To_Double */
s32 fn_800BC530(J3DMatPacket* self, u32 size);                /* J3DDrawPacket::newDisplayList */
s32 fn_800BC5D4(J3DMatPacket* self, u32 size);                /* J3DDrawPacket::newSingleDisplayList */
u32 fn_800BEBFC(J3DMaterial* self);                           /* J3DMaterial::countDLSize */
s32 fn_800BFACC(J3DMaterial* self, u32 maxSize);              /* J3DMaterial::newSharedDisplayList */
s32 fn_800BFB60(J3DMaterial* self, u32 maxSize);              /* J3DMaterial::newSingleSharedDisplayList */
}

/* new J3DMatPacket[count] */
static inline J3DMatPacket* J3DMatPacket_newArray(u32 count) {
    return (J3DMatPacket*)fn_800671B0(fn_80084478(count * sizeof(J3DMatPacket) + 0x10), (void*)fn_800BC69C,
                                      (void*)fn_800BC6F8, sizeof(J3DMatPacket), count);
}

/* J3DModel::createShapePacket */
extern "C" s32 fn_800C28F8(J3DModel* self, J3DModelData* modelData) {
    if (modelData->mShapeTable.mShapeNum != 0) {
        self->mShapePacket = J3DShapePacket_newArray(modelData->mShapeTable.mShapeNum);

        for (int i = 0; i < modelData->getShapeNum(); i++) {
            self->mShapePacket[i].setShape(modelData->getShapeNodePointer(i));
            self->mShapePacket[i].setModel(self);
        }
    }

    return 0;
}

#pragma cplusplus on
extern "C" s32 fn_800C29B4(J3DModel* self, J3DModelData* modelData, u32 flags) {
    if (modelData->mMaterialTable.mMaterialNum != 0) {
        self->mMatPacket = J3DMatPacket_newArray(modelData->mMaterialTable.mMaterialNum);
    }

    u32 materialNum = modelData->getMaterialNum();
    for (u16 i = 0; i < materialNum; i++) {
        J3DMaterial* material = modelData->getMaterialNodePointer(i);
        J3DMatPacket* matPacket = &self->mMatPacket[i];
        J3DShapePacket* shapePacket = &self->mShapePacket[material->getShape()->getIndex()];

        matPacket->setMaterial(material);
        matPacket->setInitShapePacket(shapePacket);
        fn_800BC764(matPacket, shapePacket);
        matPacket->setTexture(modelData->getTexture());
        matPacket->setMaterialID(material->mDiffFlag);

        if (modelData->getModelDataType() == 1) {
            matPacket->lock();
        }

        if (flags & 0x80000) {
            matPacket->setDisplayListObj(material->mSharedDLObj);
        } else if (modelData->getModelDataType() == 1) {
            if (flags & 0x40000) {
                matPacket->setDisplayListObj(material->mSharedDLObj);
            } else {
                void* displayListObj = material->mSharedDLObj;
                s32 ret = fn_800BC254(displayListObj);
                if (ret != 0) {
                    return ret;
                }
                matPacket->setDisplayListObj(displayListObj);
            }
        } else if (flags & 0x20000) {
            if (flags & 0x40000) {
                fn_800BFB60(material, fn_800BEBFC(material));
                matPacket->setDisplayListObj(material->mSharedDLObj);
            } else {
                fn_800BFACC(material, fn_800BEBFC(material));
                void* displayListObj = material->mSharedDLObj;
                fn_800BC254(displayListObj);
                matPacket->setDisplayListObj(displayListObj);
            }
        } else if (flags & 0x40000) {
            fn_800BC5D4(matPacket, fn_800BEBFC(material));
        } else {
            fn_800BC530(matPacket, fn_800BEBFC(material));
        }
    }

    return 0;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800C2B8C(J3DModel* self) {
    lbl_80536C50.setModel(self);

    if (self->checkFlag(4)) {
        lbl_80536C50.onFlag(4);
    } else {
        lbl_80536C50.offFlag(4);
    }

    if (self->checkFlag(8)) {
        lbl_80536C50.onFlag(8);
    } else {
        lbl_80536C50.offFlag(8);
    }

    fn_800DF908(self->getModelData());
    lbl_80536C50.setTexture(self->getModelData()->getTexture());

    u16 materialNum = self->getModelData()->getMaterialNum();
    for (u16 i = 0; i < materialNum; i++) {
        lbl_80536C50.setMatPacket(self->getMatPacket(i));

        J3DMaterial* material = self->getModelData()->getMaterialNodePointer(i);
        if (material->getMaterialAnm() != 0) {
            material->getMaterialAnm()->calc(material);
        }
        material->calc(self->getAnmMtx(material->getJoint()->mJntNo));
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800C2CF0(J3DModel* self) {
    lbl_80536C50.setModel(self);

    u16 materialNum = self->getModelData()->getMaterialNum();
    for (u16 i = 0; i < materialNum; i++) {
        lbl_80536C50.setMatPacket(self->getMatPacket(i));

        J3DMaterial* material = self->getModelData()->getMaterialNodePointer(i);
        material->calcDiffTexMtx(self->getAnmMtx(material->getJoint()->mJntNo));
    }

    u16 shapeNum = self->getModelData()->getShapeNum();
    for (u16 i = 0; i < shapeNum; i++) {
        J3DShapePacket* shapePacket = self->getShapePacket(i);
        J3DTexGenBlock* texGenBlock = self->getModelData()->getShapeNodePointer(i)->getMaterial()->getTexGenBlock();

        for (u16 j = 0; (int)j < 8; j++) {
            J3DTexMtx* texMtx = texGenBlock->getTexMtx(j);
            J3DTexMtxObj* texMtxObj = shapePacket->getTexMtxObj();

            if (texMtx != NULL && texMtxObj != NULL) {
                fn_800468C4(texMtx->mMtx, texMtxObj->getMtx(j));
            }
        }
    }
}
#pragma cplusplus reset

/* J3DModel::update */
extern "C" void fn_800C2E30(J3DModelVirtual* self) {
    self->calc();
    self->entry();
}

#pragma cplusplus on
extern "C" void fn_800C2E7C(J3DModel* self) {
    lbl_80536C50.setModel(self);

    if (self->checkFlag(4)) {
        lbl_80536C50.onFlag(4);
    } else {
        lbl_80536C50.offFlag(4);
    }

    if (self->checkFlag(8)) {
        lbl_80536C50.onFlag(8);
    } else {
        lbl_80536C50.offFlag(8);
    }

    fn_800DF908(self->getModelData());
    J3DVertexBuffer_frameInit(&self->mVertexBuffer);

    if (self->unk_0xD8 != NULL) {
        ((UnkClass_J3DModel_0xD8*)self->unk_0xD8)->calc(self->getModelData());
    }
    if (self->mDeformData != NULL) {
        fn_800C7954((J3DDeformData*)self->mDeformData, self);
    }
    if (self->mVtxColorCalc != NULL) {
        fn_800E3920(self->mVtxColorCalc, self);
    }
    if (self->unk_0xD4 != NULL) {
        ((UnkClass_J3DModel_0xD4*)self->unk_0xD4)->calc(self);
    }

    lbl_80536C50.setModel(self);

    if (self->checkFlag(2)) {
        ((J3DJointTreeVirtual*)&self->getModelData()->getJointTree())->calc(self->mMtxBuffer, lbl_80463408, lbl_80463414);
    } else {
        ((J3DJointTreeVirtual*)&self->getModelData()->getJointTree())
            ->calc(self->mMtxBuffer, self->mBaseScale, self->mBaseTransformMtx);
    }

    if (self->getModelData()->getJointTree().mWEvlpMtxNum != 0 && !self->checkFlag(0x10) &&
        !(self->getModelData()->mFlags & 0x100)) {
        fn_800E3F1C(self->mMtxBuffer);
    }
    if (self->mSkinDeform != NULL) {
        fn_800E3898(self->mSkinDeform, self);
    }
    if (self->mCalcCallBack != 0) {
        self->mCalcCallBack(self, 0);
    }
}
#pragma cplusplus reset

/* J3DModel::entry */
extern "C" void fn_800C305C(J3DModel* self) {
    lbl_80536C50.setModel(self);

    if (self->checkFlag(4)) {
        lbl_80536C50.onFlag(4);
    } else {
        lbl_80536C50.offFlag(4);
    }

    if (self->checkFlag(8)) {
        lbl_80536C50.onFlag(8);
    } else {
        lbl_80536C50.offFlag(8);
    }

    fn_800DF908(self->getModelData());
    lbl_80536C50.setTexture(self->getModelData()->getTexture());

    for (u16 i = 0; i < self->getModelData()->getJointNum(); i++) {
        J3DJoint* joint = self->getModelData()->getJointNodePointer(i);

        if (joint->getMesh() != NULL) {
            fn_800C8C10(joint);
        }
    }
}

#pragma cplusplus on
extern "C" void fn_800C3150(J3DModel* self) {
    self->mMtxBuffer->swapDrawMtx();
    self->mMtxBuffer->swapNrmMtx();

    if (self->getModelData()->mFlags & 0x10) {
        if (self->getMtxCalcMode() == 2) {
            fn_800E46C0(lbl_80536C50.mViewMtx, &self->mBaseScale, self->mBaseTransformMtx, self->mInternalView);
        }
    } else if (self->isCpuSkinningOn()) {
        if (self->getMtxCalcMode() == 2) {
            fn_800E46C0(lbl_80536C50.mViewMtx, &self->mBaseScale, self->mBaseTransformMtx, self->mInternalView);
        }
    } else if (self->checkFlag(4)) {
        fn_800E413C(self->mMtxBuffer, self->getMtxCalcMode(), &self->mBaseScale, &self->mBaseTransformMtx);
        fn_800C33A0(self);
        fn_800C33C4(self);
        fn_80040FEC(self->getDrawMtxPtr(), self->getModelData()->getDrawMtxNum() * sizeof(Mtx));
        fn_80040F90(self->getNrmMtxPtr(), self->getModelData()->getDrawMtxNum() * sizeof(Mtx33));
    } else if (self->checkFlag(8)) {
        fn_800E413C(self->mMtxBuffer, self->getMtxCalcMode(), &self->mBaseScale, &self->mBaseTransformMtx);
        fn_800C34C4(self);
        fn_80040F90(self->getDrawMtxPtr(), self->getModelData()->getDrawMtxNum() * sizeof(Mtx));
    } else {
        fn_800E413C(self->mMtxBuffer, self->getMtxCalcMode(), &self->mBaseScale, &self->mBaseTransformMtx);
        fn_800C33A0(self);
        fn_800C34C4(self);
        fn_800C33C4(self);
        fn_80040FEC(self->getDrawMtxPtr(), self->getModelData()->getDrawMtxNum() * sizeof(Mtx));
        fn_80040F90(self->getNrmMtxPtr(), self->getModelData()->getDrawMtxNum() * sizeof(Mtx33));
    }

    fn_800C34F8(self);
}
#pragma cplusplus reset

/* J3DModel::calcNrmMtx */
extern "C" void fn_800C33A0(J3DModel* self) {
    fn_800E43B4(self->mMtxBuffer);
}

/* J3DModel::calcBumpMtx */
extern "C" void fn_800C33C4(J3DModel* self) {
    if (self->getModelData()->mbHasBumpArray == 1) {
        int bumpMtxIdx = 0;
        u32 materialNum = self->getModelData()->getMaterialNum();

        for (u16 i = 0; i < materialNum; i++) {
            J3DMaterial* material = self->getModelData()->getMaterialNodePointer(i);

            if (material->getNBTScale()->mbHasScale == 1) {
                fn_800BCDEC(material->getShape(), material->getNBTScale()->mScale, self->getNrmMtxPtr(),
                            self->getBumpMtxPtr(bumpMtxIdx));
                fn_80040F90(self->getBumpMtxPtr(bumpMtxIdx),
                            self->getModelData()->mJointTree.mDrawMtxData.mEntryNum * sizeof(Mtx33));
                bumpMtxIdx++;
            }
        }
    }
}

#pragma cplusplus reset

/* J3DModel::calcBBoardMtx */
void fn_800C34C4(J3DModel* self) {
    if (self->mModelData->mbHasBillboard == 1) {
        fn_800E4570(self->mMtxBuffer);
    }
}

/* J3DModel::prepareShapePackets */
void fn_800C34F8(J3DModel* self) {
    u16 shapeNum = self->mModelData->mShapeTable.mShapeNum;
    u16 i;

    for (i = 0; i < shapeNum; i++) {
        J3DShapePacket* packet = &self->mShapePacket[i];

        packet->mpMtxBuffer = self->mMtxBuffer;
        if ((self->mFlags & 3) == 2) {
            packet->mpBaseMtxPtr = &self->mInternalView;
        } else {
            packet->mpBaseMtxPtr = &lbl_80536C50.mViewMtx;
        }
    }
}

J3DModel* fn_800C355C(J3DModel* self, s16 flag) {
    if (self != NULL) {
        self->vtable = lbl_8049A8B8;
        dtor_800BB738(&self->mVertexBuffer, -1);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

UnkStruct_800C35C0* fn_800C35C0(UnkStruct_800C35C0* self, s16 flag) {
    if (self != NULL) {
        self->vtable = lbl_8049A8DC;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_800C3608(J3DFrameCtrl* self, s16 endFrame) {
    self->mAttribute = 2;
    self->mState = 0;
    self->mStart = 0;
    self->mEnd = endFrame;
    self->mLoop = 0;
    self->mRate = 1.0f;
    self->mFrame = 0.0f;
}

void fn_800C3BD8(J3DFrameCtrl* self) {
    self->mState = 0;
    self->mFrame += self->mRate;

    switch (self->mAttribute) {
    case 0: /* play once, stop at the end */
        if (self->mFrame < self->mStart) {
            self->mFrame = self->mStart;
            self->mRate = 0.0f;
            self->mState |= 1;
        }
        if (self->mFrame >= self->mEnd) {
            self->mFrame = self->mEnd - 0.001f;
            self->mRate = 0.0f;
            self->mState |= 1;
        }
        break;
    case 1: /* play once, back to the start */
        if (self->mFrame < self->mStart) {
            self->mFrame = self->mStart;
            self->mRate = 0.0f;
            self->mState |= 1;
        }
        if (self->mFrame >= self->mEnd) {
            self->mFrame = self->mStart;
            self->mRate = 0.0f;
            self->mState |= 1;
        }
        break;
    case 2: /* loop */
        while (self->mFrame < self->mStart) {
            self->mState |= 2;
            if (self->mLoop - self->mStart <= 0.0f) {
                break;
            }
            self->mFrame += self->mLoop - self->mStart;
        }
        while (self->mFrame >= self->mEnd) {
            self->mState |= 2;
            if (self->mEnd - self->mLoop <= 0.0f) {
                break;
            }
            self->mFrame -= self->mEnd - self->mLoop;
        }
        break;
    case 3: /* there and back once */
        if (self->mFrame >= self->mEnd) {
            self->mFrame = self->mEnd - (self->mFrame - self->mEnd);
            self->mRate = -self->mRate;
        }
        if (self->mFrame < self->mStart) {
            self->mFrame = self->mStart - (self->mFrame - self->mStart);
            self->mRate = 0.0f;
            self->mState |= 1;
        }
        break;
    case 4: /* there and back, looped */
        if (self->mFrame >= self->mEnd - 1.0f) {
            self->mFrame = (self->mEnd - 1.0f) - (self->mFrame - (self->mEnd - 1.0f));
            self->mRate = -self->mRate;
        }
        if (self->mFrame < self->mStart) {
            self->mFrame = self->mStart - (self->mFrame - self->mStart);
            self->mRate = -self->mRate;
            self->mState |= 2;
        }
        break;
    }
}

void* fn_800C404C(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_8049AA08;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

J3DAnmTransform* fn_800C4094(J3DAnmTransform* self, s16 frameMax, f32* scaleData, s16* rotData, f32* transData) {
    self->base.vtable = lbl_8049AA08;
    self->base.mAttribute = 0;
    self->base.unk_0x5 = 0;
    self->base.mFrameMax = frameMax;
    self->base.mFrame = 0.0f;
    self->base.vtable = lbl_8049A9F4;
    self->mScaleData = scaleData;
    self->mRotData = rotData;
    self->mTransData = transData;
    self->unk_0x18 = 0;
    self->unk_0x1A = 0;
    self->unk_0x1C = 0;
    self->unk_0x1E = 0;
    return self;
}

void fn_800C40E4(const J3DAnmTransformFull* self, u16 idx, J3DTransformInfo* __restrict info) {
    u16 track = idx * 3;
    J3DAnmTransformFullTable* xTable = &((J3DAnmTransformFullTable*)self->mAnmTable)[track];
    J3DAnmTransformFullTable* yTable = &((J3DAnmTransformFullTable*)self->mAnmTable)[track + 1];
    J3DAnmTransformFullTable* zTable = &((J3DAnmTransformFullTable*)self->mAnmTable)[track + 2];

    if (self->base.base.mFrame < 0.0f) {
        info->mScale.x = self->base.mScaleData[xTable->mScaleOffset];
        info->mScale.y = self->base.mScaleData[yTable->mScaleOffset];
        info->mScale.z = self->base.mScaleData[zTable->mScaleOffset];
        info->mRotation[0] = self->base.mRotData[xTable->mRotationOffset];
        info->mRotation[1] = self->base.mRotData[yTable->mRotationOffset];
        info->mRotation[2] = self->base.mRotData[zTable->mRotationOffset];
        info->mTranslate.x = self->base.mTransData[xTable->mTranslateOffset];
        info->mTranslate.y = self->base.mTransData[yTable->mTranslateOffset];
        info->mTranslate.z = self->base.mTransData[zTable->mTranslateOffset];
    } else {
        u32 frame = (s32)(0.5f + self->base.base.mFrame);

        if (frame >= xTable->mScaleMaxFrame) {
            info->mScale.x = self->base.mScaleData[xTable->mScaleOffset + (xTable->mScaleMaxFrame - 1)];
        } else {
            info->mScale.x = self->base.mScaleData[xTable->mScaleOffset + frame];
        }
        if (frame >= xTable->mRotationMaxFrame) {
            info->mRotation[0] = self->base.mRotData[xTable->mRotationOffset + (xTable->mRotationMaxFrame - 1)];
        } else {
            info->mRotation[0] = self->base.mRotData[xTable->mRotationOffset + frame];
        }
        if (frame >= xTable->mTranslateMaxFrame) {
            info->mTranslate.x = self->base.mTransData[xTable->mTranslateOffset + (xTable->mTranslateMaxFrame - 1)];
        } else {
            info->mTranslate.x = self->base.mTransData[xTable->mTranslateOffset + frame];
        }

        if (frame >= yTable->mScaleMaxFrame) {
            info->mScale.y = self->base.mScaleData[yTable->mScaleOffset + (yTable->mScaleMaxFrame - 1)];
        } else {
            info->mScale.y = self->base.mScaleData[yTable->mScaleOffset + frame];
        }
        if (frame >= yTable->mRotationMaxFrame) {
            info->mRotation[1] = self->base.mRotData[yTable->mRotationOffset + (yTable->mRotationMaxFrame - 1)];
        } else {
            info->mRotation[1] = self->base.mRotData[yTable->mRotationOffset + frame];
        }
        if (frame >= yTable->mTranslateMaxFrame) {
            info->mTranslate.y = self->base.mTransData[yTable->mTranslateOffset + (yTable->mTranslateMaxFrame - 1)];
        } else {
            info->mTranslate.y = self->base.mTransData[yTable->mTranslateOffset + frame];
        }

        if (frame >= zTable->mScaleMaxFrame) {
            info->mScale.z = self->base.mScaleData[zTable->mScaleOffset + (zTable->mScaleMaxFrame - 1)];
        } else {
            info->mScale.z = self->base.mScaleData[zTable->mScaleOffset + frame];
        }
        if (frame >= zTable->mRotationMaxFrame) {
            info->mRotation[2] = self->base.mRotData[zTable->mRotationOffset + (zTable->mRotationMaxFrame - 1)];
        } else {
            info->mRotation[2] = self->base.mRotData[zTable->mRotationOffset + frame];
        }
        if (frame >= zTable->mTranslateMaxFrame) {
            info->mTranslate.z = self->base.mTransData[zTable->mTranslateOffset + (zTable->mTranslateMaxFrame - 1)];
        } else {
            info->mTranslate.z = self->base.mTransData[zTable->mTranslateOffset + frame];
        }
    }
}

void fn_800C4C5C(const J3DAnmTransformKey* self, f32 frame, u16 idx, J3DTransformInfo* info) {
    u16 track = idx * 3;
    J3DAnmTransformKeyTable* xTable = &((J3DAnmTransformKeyTable*)self->mAnmTable)[track];
    J3DAnmTransformKeyTable* yTable = &((J3DAnmTransformKeyTable*)self->mAnmTable)[track + 1];
    J3DAnmTransformKeyTable* zTable = &((J3DAnmTransformKeyTable*)self->mAnmTable)[track + 2];

    switch (xTable->mScaleInfo.mMaxFrame) {
    case 0:
        info->mScale.x = 1.0f;
        break;
    case 1:
        info->mScale.x = self->base.mScaleData[xTable->mScaleInfo.mOffset];
        break;
    default:
        info->mScale.x = fn_800C7270(&xTable->mScaleInfo, &self->base.mScaleData[xTable->mScaleInfo.mOffset], frame);
        break;
    }

    switch (yTable->mScaleInfo.mMaxFrame) {
    case 0:
        info->mScale.y = 1.0f;
        break;
    case 1:
        info->mScale.y = self->base.mScaleData[yTable->mScaleInfo.mOffset];
        break;
    default:
        info->mScale.y = fn_800C7270(&yTable->mScaleInfo, &self->base.mScaleData[yTable->mScaleInfo.mOffset], frame);
        break;
    }

    switch (zTable->mScaleInfo.mMaxFrame) {
    case 0:
        info->mScale.z = 1.0f;
        break;
    case 1:
        info->mScale.z = self->base.mScaleData[zTable->mScaleInfo.mOffset];
        break;
    default:
        info->mScale.z = fn_800C7270(&zTable->mScaleInfo, &self->base.mScaleData[zTable->mScaleInfo.mOffset], frame);
        break;
    }

    switch (xTable->mRotationInfo.mMaxFrame) {
    case 0:
        info->mRotation[0] = 0;
        break;
    case 1:
        info->mRotation[0] = self->base.mRotData[xTable->mRotationInfo.mOffset] << self->mDecShift;
        break;
    default:
        info->mRotation[0] =
            (s32)fn_800C703C(&xTable->mRotationInfo, &self->base.mRotData[xTable->mRotationInfo.mOffset], frame)
            << self->mDecShift;
        break;
    }

    switch (yTable->mRotationInfo.mMaxFrame) {
    case 0:
        info->mRotation[1] = 0;
        break;
    case 1:
        info->mRotation[1] = self->base.mRotData[yTable->mRotationInfo.mOffset] << self->mDecShift;
        break;
    default:
        info->mRotation[1] =
            (s32)fn_800C703C(&yTable->mRotationInfo, &self->base.mRotData[yTable->mRotationInfo.mOffset], frame)
            << self->mDecShift;
        break;
    }

    switch (zTable->mRotationInfo.mMaxFrame) {
    case 0:
        info->mRotation[2] = 0;
        break;
    case 1:
        info->mRotation[2] = self->base.mRotData[zTable->mRotationInfo.mOffset] << self->mDecShift;
        break;
    default:
        info->mRotation[2] =
            (s32)fn_800C703C(&zTable->mRotationInfo, &self->base.mRotData[zTable->mRotationInfo.mOffset], frame)
            << self->mDecShift;
        break;
    }

    switch (xTable->mTranslateInfo.mMaxFrame) {
    case 0:
        info->mTranslate.x = 0.0f;
        break;
    case 1:
        info->mTranslate.x = self->base.mTransData[xTable->mTranslateInfo.mOffset];
        break;
    default:
        info->mTranslate.x =
            fn_800C7270(&xTable->mTranslateInfo, &self->base.mTransData[xTable->mTranslateInfo.mOffset], frame);
        break;
    }

    switch (yTable->mTranslateInfo.mMaxFrame) {
    case 0:
        info->mTranslate.y = 0.0f;
        break;
    case 1:
        info->mTranslate.y = self->base.mTransData[yTable->mTranslateInfo.mOffset];
        break;
    default:
        info->mTranslate.y =
            fn_800C7270(&yTable->mTranslateInfo, &self->base.mTransData[yTable->mTranslateInfo.mOffset], frame);
        break;
    }

    switch (zTable->mTranslateInfo.mMaxFrame) {
    case 0:
        info->mTranslate.z = 0.0f;
        break;
    case 1:
        info->mTranslate.z = self->base.mTransData[zTable->mTranslateInfo.mOffset];
        break;
    default:
        info->mTranslate.z =
            fn_800C7270(&zTable->mTranslateInfo, &self->base.mTransData[zTable->mTranslateInfo.mOffset], frame);
        break;
    }
}

J3DAnmTextureSRTKey* fn_800C507C(J3DAnmTextureSRTKey* self) {
    self->vtable = lbl_8049AA08;
    self->mAttribute = 0;
    self->unk_0x5 = 0;
    self->mFrameMax = 0;
    self->mFrame = 0.0f;
    self->vtable = lbl_8049A9BC;
    fn_8008E93C(&self->mUpdateMaterialName);
    fn_8008E93C(&self->mPostUpdateMaterialName);
    self->mDecShift = 0;
    self->mTransNum = 0;
    self->mRotNum = 0;
    self->mScaleNum = 0;
    self->mTrackNum = 0;
    self->mAnmTable = NULL;
    self->mTransData = NULL;
    self->mScaleData = NULL;
    self->mRotData = NULL;
    self->mPostTransNum = 0;
    self->mPostRotNum = 0;
    self->mPostScaleNum = 0;
    self->mPostTrackNum = 0;
    self->mPostAnmTable = NULL;
    self->mPostTransData = NULL;
    self->mPostScaleData = NULL;
    self->mPostRotData = NULL;
    self->mTexMtxCalcType = 0;
    return self;
}

void fn_800C5134(const J3DAnmTextureSRTKey* self, f32 frame, u16 idx, J3DTextureSRTInfo* srt) {
    u16 track = idx * 3;
    J3DAnmTransformKeyTable* xTable = &((J3DAnmTransformKeyTable*)self->mAnmTable)[track];
    J3DAnmTransformKeyTable* yTable = &((J3DAnmTransformKeyTable*)self->mAnmTable)[track + 1];
    J3DAnmTransformKeyTable* zTable = &((J3DAnmTransformKeyTable*)self->mAnmTable)[track + 2];

    switch (xTable->mScaleInfo.mMaxFrame) {
    case 0:
        srt->mScaleX = 1.0f;
        break;
    case 1:
        srt->mScaleX = self->mScaleData[xTable->mScaleInfo.mOffset];
        break;
    default:
        srt->mScaleX = fn_800C7270(&xTable->mScaleInfo, &self->mScaleData[xTable->mScaleInfo.mOffset], frame);
        break;
    }

    switch (yTable->mScaleInfo.mMaxFrame) {
    case 0:
        srt->mScaleY = 1.0f;
        break;
    case 1:
        srt->mScaleY = self->mScaleData[yTable->mScaleInfo.mOffset];
        break;
    default:
        srt->mScaleY = fn_800C7270(&yTable->mScaleInfo, &self->mScaleData[yTable->mScaleInfo.mOffset], frame);
        break;
    }

    switch (zTable->mRotationInfo.mMaxFrame) {
    case 0:
        srt->mRotation = 0;
        break;
    case 1:
        srt->mRotation = self->mRotData[zTable->mRotationInfo.mOffset] << self->mDecShift;
        break;
    default:
        srt->mRotation = (s32)fn_800C703C(&zTable->mRotationInfo, &self->mRotData[zTable->mRotationInfo.mOffset], frame)
                         << self->mDecShift;
        break;
    }

    switch (xTable->mTranslateInfo.mMaxFrame) {
    case 0:
        srt->mTranslationX = 0.0f;
        break;
    case 1:
        srt->mTranslationX = self->mTransData[xTable->mTranslateInfo.mOffset];
        break;
    default:
        srt->mTranslationX =
            fn_800C7270(&xTable->mTranslateInfo, &self->mTransData[xTable->mTranslateInfo.mOffset], frame);
        break;
    }

    switch (yTable->mTranslateInfo.mMaxFrame) {
    case 0:
        srt->mTranslationY = 0.0f;
        break;
    case 1:
        srt->mTranslationY = self->mTransData[yTable->mTranslateInfo.mOffset];
        break;
    default:
        srt->mTranslationY =
            fn_800C7270(&yTable->mTranslateInfo, &self->mTransData[yTable->mTranslateInfo.mOffset], frame);
        break;
    }
}

f32 fn_800C539C(const J3DAnmClusterFull* self, u16 idx) {
    s32 frame = (s32)(0.5f + self->base.mFrame);
    u16 maxFrame = self->mAnmTable[idx].mMaxFrame;

    if (self->base.mFrame < 0.0f) {
        return self->mWeight[self->mAnmTable[idx].mOffset];
    }
    if (frame >= maxFrame) {
        return self->mWeight[self->mAnmTable[idx].mOffset + (maxFrame - 1)];
    }
    return self->mWeight[self->mAnmTable[idx].mOffset + frame];
}

#pragma cplusplus on
extern "C" f32 fn_800C5430(const J3DAnmClusterKey* self, u16 idx) {
    const J3DAnmKeyTableBase* table = self->mAnmTable;

    switch (table[idx].mMaxFrame) {
    case 0:
        return 1.0f;
    case 1:
        return self->mWeight[table[idx].mOffset];
    default:
        return fn_800C7270(&table[idx], &self->mWeight[table[idx].mOffset], self->base.mFrame);
    }
}
#pragma cplusplus reset

UnkStruct_800C54B4* fn_800C54B4(UnkStruct_800C54B4* __restrict self) {
    UnkStruct_800C54B4_baseCt(self);
    self->base.vtable = lbl_8049A958;
    self->unk_0x18 = NULL;
    self->unk_0x1C = NULL;
    return self;
}

HandlerTable* fn_800C550C(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049A96C;
        if (self != NULL) {
            self->vtable = lbl_8049AA08;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus on
extern "C" void fn_800C5568(const J3DAnmVtxColorFull* self, u8 tableNo, u16 idx, GXColor* __restrict color) {
    const J3DAnmColorFullTable* table = &((const J3DAnmColorFullTable*)self->mAnmTable[tableNo])[idx];
    s32 frame;

    if (self->base.base.mFrame < 0.0f) {
        color->r = self->mColorR[table->mROffset];
        color->g = self->mColorG[table->mGOffset];
        color->b = self->mColorB[table->mBOffset];
        color->a = self->mColorA[table->mAOffset];
        return;
    }

    frame = (s32)(0.5f + self->base.base.mFrame);
    if (frame >= table->mRMaxFrame) {
        color->r = self->mColorR[table->mROffset + (table->mRMaxFrame - 1)];
    } else {
        color->r = self->mColorR[table->mROffset + frame];
    }
    if (frame >= table->mGMaxFrame) {
        color->g = self->mColorG[table->mGOffset + (table->mGMaxFrame - 1)];
    } else {
        color->g = self->mColorG[table->mGOffset + frame];
    }
    if (frame >= table->mBMaxFrame) {
        color->b = self->mColorB[table->mBOffset + (table->mBMaxFrame - 1)];
    } else {
        color->b = self->mColorB[table->mBOffset + frame];
    }
    if (frame >= table->mAMaxFrame) {
        color->a = self->mColorA[table->mAOffset + (table->mAMaxFrame - 1)];
    } else {
        color->a = self->mColorA[table->mAOffset + frame];
    }
}

extern "C" void fn_800C5738(const J3DAnmVtxColorKey* self, u8 tableNo, u16 index, GXColor* color) {
    J3DAnmColorKeyTable* info = &((J3DAnmColorKeyTable*)self->mAnmTable[tableNo])[index];
    f32 value;

    switch (info->mRInfo.mMaxFrame) {
    case 0:
        color->r = 0;
        break;
    case 1:
        color->r = self->mColorR[info->mRInfo.mOffset];
        break;
    default:
        value = fn_800C703C(&info->mRInfo, &self->mColorR[info->mRInfo.mOffset], self->base.base.mFrame);
        if (value <= 0.0f) {
            color->r = 0;
        } else if (value <= 255.0f) {
            color->r = (u8)value;
        } else {
            color->r = 255;
        }
        break;
    }

    switch (info->mGInfo.mMaxFrame) {
    case 0:
        color->g = 0;
        break;
    case 1:
        color->g = self->mColorG[info->mGInfo.mOffset];
        break;
    default:
        value = fn_800C703C(&info->mGInfo, &self->mColorG[info->mGInfo.mOffset], self->base.base.mFrame);
        if (value <= 0.0f) {
            color->g = 0;
        } else if (value <= 255.0f) {
            color->g = (u8)value;
        } else {
            color->g = 255;
        }
        break;
    }

    switch (info->mBInfo.mMaxFrame) {
    case 0:
        color->b = 0;
        break;
    case 1:
        color->b = self->mColorB[info->mBInfo.mOffset];
        break;
    default:
        value = fn_800C703C(&info->mBInfo, &self->mColorB[info->mBInfo.mOffset], self->base.base.mFrame);
        if (value <= 0.0f) {
            color->b = 0;
        } else if (value <= 255.0f) {
            color->b = (u8)value;
        } else {
            color->b = 255;
        }
        break;
    }

    switch (info->mAInfo.mMaxFrame) {
    case 0:
        color->a = 0;
        break;
    case 1:
        color->a = self->mColorA[info->mAInfo.mOffset];
        break;
    default:
        value = fn_800C703C(&info->mAInfo, &self->mColorA[info->mAInfo.mOffset], self->base.base.mFrame);
        if (value <= 0.0f) {
            color->a = 0;
        } else if (value <= 255.0f) {
            color->a = (u8)value;
        } else {
            color->a = 255;
        }
        break;
    }
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" J3DAnmColorFull* fn_800C5A2C(J3DAnmColorFull* self) {
    J3DAnmColor_ct(self);
    self->base.vtable = lbl_8049A91C;
    self->mColorR = 0;
    self->mColorG = 0;
    self->mColorB = 0;
    self->mColorA = 0;
    self->mAnmTable = 0;
    return self;
}
#pragma cplusplus reset
J3DAnmColor* fn_800C5AD0(J3DAnmColor* self, s16 flag) {
    if (self != NULL) {
        self->base.vtable = lbl_8049A930;
        if (&self->mUpdateMaterialName != NULL) {
            self->mUpdateMaterialName.vtable = lbl_804994B0;
        }
        if (self != NULL) {
            self->base.vtable = lbl_8049AA08;
        }
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus on
extern "C" void fn_800C5B44(const J3DAnmColorFull* __restrict self, u16 idx, GXColor* __restrict color) {
    const J3DAnmColorFullTable* table = &((const J3DAnmColorFullTable*)self->mAnmTable)[idx];

    if (self->base.mFrame < 0.0f) {
        color->r = self->mColorR[table->mROffset];
        color->g = self->mColorG[table->mGOffset];
        color->b = self->mColorB[table->mBOffset];
        color->a = self->mColorA[table->mAOffset];
    } else {
        s32 frame = (s32)(0.5f + self->base.mFrame);

        if (frame >= table->mRMaxFrame) {
            color->r = self->mColorR[table->mROffset + (table->mRMaxFrame - 1)];
        } else {
            color->r = self->mColorR[table->mROffset + frame];
        }
        if (frame >= table->mGMaxFrame) {
            color->g = self->mColorG[table->mGOffset + (table->mGMaxFrame - 1)];
        } else {
            color->g = self->mColorG[table->mGOffset + frame];
        }
        if (frame >= table->mBMaxFrame) {
            color->b = self->mColorB[table->mBOffset + (table->mBMaxFrame - 1)];
        } else {
            color->b = self->mColorB[table->mBOffset + frame];
        }
        if (frame >= table->mAMaxFrame) {
            color->a = self->mColorA[table->mAOffset + (table->mAMaxFrame - 1)];
        } else {
            color->a = self->mColorA[table->mAOffset + frame];
        }
    }
}

extern "C" void fn_800C5D58(const J3DAnmColorKey* self, u16 index, GXColor* color) {
    J3DAnmColorKeyTable* info = &((J3DAnmColorKeyTable*)self->mAnmTable)[index];
    f32 value;

    switch (info->mRInfo.mMaxFrame) {
    case 0:
        color->r = 0;
        break;
    case 1:
        color->r = self->mColorR[info->mRInfo.mOffset];
        break;
    default:
        value = fn_800C703C(&info->mRInfo, &self->mColorR[info->mRInfo.mOffset], self->base.base.mFrame);
        if (value < 0.0f) {
            color->r = 0;
        } else if (value > 255.0f) {
            color->r = 255;
        } else {
            color->r = (u8)value;
        }
        break;
    }

    switch (info->mGInfo.mMaxFrame) {
    case 0:
        color->g = 0;
        break;
    case 1:
        color->g = self->mColorG[info->mGInfo.mOffset];
        break;
    default:
        value = fn_800C703C(&info->mGInfo, &self->mColorG[info->mGInfo.mOffset], self->base.base.mFrame);
        if (value < 0.0f) {
            color->g = 0;
        } else if (value > 255.0f) {
            color->g = 255;
        } else {
            color->g = (u8)value;
        }
        break;
    }

    switch (info->mBInfo.mMaxFrame) {
    case 0:
        color->b = 0;
        break;
    case 1:
        color->b = self->mColorB[info->mBInfo.mOffset];
        break;
    default:
        value = fn_800C703C(&info->mBInfo, &self->mColorB[info->mBInfo.mOffset], self->base.base.mFrame);
        if (value < 0.0f) {
            color->b = 0;
        } else if (value > 255.0f) {
            color->b = 255;
        } else {
            color->b = (u8)value;
        }
        break;
    }

    switch (info->mAInfo.mMaxFrame) {
    case 0:
        color->a = 0;
        break;
    case 1:
        color->a = self->mColorA[info->mAInfo.mOffset];
        break;
    default:
        value = fn_800C703C(&info->mAInfo, &self->mColorA[info->mAInfo.mOffset], self->base.base.mFrame);
        if (value < 0.0f) {
            color->a = 0;
        } else if (value > 255.0f) {
            color->a = 255;
        } else {
            color->a = (u8)value;
        }
        break;
    }
}

#pragma cplusplus reset

J3DAnmTevRegKey* fn_800C6024(J3DAnmTevRegKey* self) {
    J3DAnmBase_ct(&self->base);
    self->base.vtable = lbl_8049A8F8;
    fn_8008E93C(&self->mCRegUpdateMaterialName);
    fn_8008E93C(&self->mKRegUpdateMaterialName);
    self->mKRegUpdateMaterialNum = 0;
    self->mCRegUpdateMaterialNum = 0;
    self->mCRegDataCountA = 0;
    self->mCRegDataCountB = 0;
    self->mCRegDataCountG = 0;
    self->mCRegDataCountR = 0;
    self->mKRegDataCountA = 0;
    self->mKRegDataCountB = 0;
    self->mKRegDataCountG = 0;
    self->mKRegDataCountR = 0;
    self->mKRegUpdateMaterialID = NULL;
    self->mCRegUpdateMaterialID = NULL;
    self->mAnmCRegDataA = NULL;
    self->mAnmCRegDataB = NULL;
    self->mAnmCRegDataG = NULL;
    self->mAnmCRegDataR = NULL;
    self->mAnmKRegDataA = NULL;
    self->mAnmKRegDataB = NULL;
    self->mAnmKRegDataG = NULL;
    self->mAnmKRegDataR = NULL;
    return self;
}

J3DAnmTexPatternFull* fn_800C60E4(J3DAnmTexPatternFull* self) {
    J3DAnmBase_ct(&self->base);
    self->base.vtable = lbl_8049A8E8;
    self->mTextureIndex = NULL;
    self->mAnmTable = NULL;
    self->mUpdateMaterialNum = 0;
    self->unk_0x16 = 0;
    self->mUpdateMaterialID = NULL;
    fn_8008E93C(&self->mUpdateMaterialName);
    return self;
}

/* Probably in another original file than its caller fn_800C765C, which doesn't inline it */
#pragma auto_inline off
void fn_800C615C(const J3DAnmTexPatternFull* self, u16 idx, u16* texNo) {
    u16 maxFrame = self->mAnmTable[idx].mMaxFrame;

    if (self->base.mFrame < 0.0f) {
        *texNo = self->mTextureIndex[self->mAnmTable[idx].mOffset];
    } else if (self->base.mFrame >= maxFrame) {
        *texNo = self->mTextureIndex[self->mAnmTable[idx].mOffset + (maxFrame - 1)];
    } else {
        *texNo = self->mTextureIndex[self->mAnmTable[idx].mOffset + (s32)self->base.mFrame];
    }
}

void fn_800C6210(J3DAnmTextureSRTKey* self, J3DModelData* modelData) {
    u16 i;

    for (i = 0; i < (u16)(self->mTrackNum / 3); i++) {
        JUTNameTab* materialName = modelData->mMaterialTable.mMaterialName;
        s32 index = fn_8008E9F4(materialName, fn_8008EA8C(&self->mUpdateMaterialName, i));
        if (index != -1) {
            self->mUpdateMaterialID[i] = index;
        } else {
            self->mUpdateMaterialID[i] = 0xFFFF;
        }
    }
    for (i = 0; i < (u16)(self->mPostTrackNum / 3); i++) {
        JUTNameTab* materialName = modelData->mMaterialTable.mMaterialName;
        s32 index = fn_8008E9F4(materialName, fn_8008EA8C(&self->mPostUpdateMaterialName, i));
        if (index != -1) {
            self->mPostUpdateMaterialID[i] = index;
        } else {
            self->mPostUpdateMaterialID[i] = 0xFFFF;
        }
    }
}

void fn_800C6334(const J3DAnmTevRegKey* self, u16 idx, GXColorS10* color) {
    const J3DAnmTevRegKeyTable* table = (const J3DAnmTevRegKeyTable*)self->mAnmCRegKeyTable + idx;
    f32 value;

    switch (table->mRInfo.mMaxFrame) {
    case 0:
        color->r = 0;
        break;
    case 1:
        color->r = self->mAnmCRegDataR[table->mRInfo.mOffset];
        break;
    default:
        value = fn_800C703C(&table->mRInfo, &self->mAnmCRegDataR[table->mRInfo.mOffset], self->base.mFrame);
        if (value < -1024.0f) {
            color->r = -1024;
        } else if (value > 1023.0f) {
            color->r = 1023;
        } else {
            color->r = (s16)value;
        }
        break;
    }

    switch (table->mGInfo.mMaxFrame) {
    case 0:
        color->g = 0;
        break;
    case 1:
        color->g = self->mAnmCRegDataG[table->mGInfo.mOffset];
        break;
    default:
        value = fn_800C703C(&table->mGInfo, &self->mAnmCRegDataG[table->mGInfo.mOffset], self->base.mFrame);
        if (value < -1024.0f) {
            color->g = -1024;
        } else if (value > 1023.0f) {
            color->g = 1023;
        } else {
            color->g = (s16)value;
        }
        break;
    }

    switch (table->mBInfo.mMaxFrame) {
    case 0:
        color->b = 0;
        break;
    case 1:
        color->b = self->mAnmCRegDataB[table->mBInfo.mOffset];
        break;
    default:
        value = fn_800C703C(&table->mBInfo, &self->mAnmCRegDataB[table->mBInfo.mOffset], self->base.mFrame);
        if (value < -1024.0f) {
            color->b = -1024;
        } else if (value > 1023.0f) {
            color->b = 1023;
        } else {
            color->b = (s16)value;
        }
        break;
    }

    switch (table->mAInfo.mMaxFrame) {
    case 0:
        color->a = 0;
        break;
    case 1:
        color->a = self->mAnmCRegDataA[table->mAInfo.mOffset];
        break;
    default:
        value = fn_800C703C(&table->mAInfo, &self->mAnmCRegDataA[table->mAInfo.mOffset], self->base.mFrame);
        if (value < -1024.0f) {
            color->a = -1024;
        } else if (value > 1023.0f) {
            color->a = 1023;
        } else {
            color->a = (s16)value;
        }
        break;
    }
}

void fn_800C6600(const J3DAnmTevRegKey* self, u16 idx, GXColor* color) {
    J3DAnmTevRegKeyTable* info = (J3DAnmTevRegKeyTable*)self->mAnmKRegKeyTable + idx;
    f32 value;

    switch (info->mRInfo.mMaxFrame) {
    case 0:
        color->r = 0;
        break;
    case 1:
        color->r = self->mAnmKRegDataR[info->mRInfo.mOffset];
        break;
    default:
        value = fn_800C703C(&info->mRInfo, &self->mAnmKRegDataR[info->mRInfo.mOffset], self->base.mFrame);
        if (value < 0.0f) {
            color->r = 0;
        } else if (value > 255.0f) {
            color->r = 255;
        } else {
            color->r = (u8)value;
        }
        break;
    }

    switch (info->mGInfo.mMaxFrame) {
    case 0:
        color->g = 0;
        break;
    case 1:
        color->g = self->mAnmKRegDataG[info->mGInfo.mOffset];
        break;
    default:
        value = fn_800C703C(&info->mGInfo, &self->mAnmKRegDataG[info->mGInfo.mOffset], self->base.mFrame);
        if (value < 0.0f) {
            color->g = 0;
        } else if (value > 255.0f) {
            color->g = 255;
        } else {
            color->g = (u8)value;
        }
        break;
    }

    switch (info->mBInfo.mMaxFrame) {
    case 0:
        color->b = 0;
        break;
    case 1:
        color->b = self->mAnmKRegDataB[info->mBInfo.mOffset];
        break;
    default:
        value = fn_800C703C(&info->mBInfo, &self->mAnmKRegDataB[info->mBInfo.mOffset], self->base.mFrame);
        if (value < 0.0f) {
            color->b = 0;
        } else if (value > 255.0f) {
            color->b = 255;
        } else {
            color->b = (u8)value;
        }
        break;
    }

    switch (info->mAInfo.mMaxFrame) {
    case 0:
        color->a = 0;
        break;
    case 1:
        color->a = self->mAnmKRegDataA[info->mAInfo.mOffset];
        break;
    default:
        value = fn_800C703C(&info->mAInfo, &self->mAnmKRegDataA[info->mAInfo.mOffset], self->base.mFrame);
        if (value < 0.0f) {
            color->a = 0;
        } else if (value > 255.0f) {
            color->a = 255;
        } else {
            color->a = (u8)value;
        }
        break;
    }
}

void fn_800C68CC(J3DAnmTevRegKey* self, J3DModelData* modelData) {
    u16 i;

    for (i = 0; i < self->mCRegUpdateMaterialNum; i++) {
        JUTNameTab* materialName = modelData->mMaterialTable.mMaterialName;
        s32 index = fn_8008E9F4(materialName, fn_8008EA8C(&self->mCRegUpdateMaterialName, i));
        if (index != -1) {
            self->mCRegUpdateMaterialID[i] = index;
        } else {
            self->mCRegUpdateMaterialID[i] = 0xFFFF;
        }
    }
    for (i = 0; i < self->mKRegUpdateMaterialNum; i++) {
        JUTNameTab* materialName = modelData->mMaterialTable.mMaterialName;
        s32 index = fn_8008E9F4(materialName, fn_8008EA8C(&self->mKRegUpdateMaterialName, i));
        if (index != -1) {
            self->mKRegUpdateMaterialID[i] = index;
        } else {
            self->mKRegUpdateMaterialID[i] = 0xFFFF;
        }
    }
}

J3DAnmColor* fn_800C69D8(J3DAnmColor* self, s16 flag) {
    if (self != NULL) {
        self->base.vtable = lbl_8049A8E8;
        if (&self->mUpdateMaterialName != NULL) {
            self->mUpdateMaterialName.vtable = lbl_804994B0;
        }
        if (self != NULL) {
            self->base.vtable = lbl_8049AA08;
        }
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma auto_inline reset

s32 fn_800C6A4C(void) {
    return 2;
}

J3DAnmTevRegKey* fn_800C6A54(J3DAnmTevRegKey* self, s16 flag) {
    if (self != NULL) {
        self->base.vtable = lbl_8049A8F8;
        if (&self->mKRegUpdateMaterialName != NULL) {
            self->mKRegUpdateMaterialName.vtable = lbl_804994B0;
        }
        if (&self->mCRegUpdateMaterialName != NULL) {
            self->mCRegUpdateMaterialName.vtable = lbl_804994B0;
        }
        if (self != NULL) {
            self->base.vtable = lbl_8049AA08;
        }
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

s32 fn_800C6ADC(void) {
    return 5;
}

J3DAnmColor* fn_800C6AE4(J3DAnmColor* self, s16 flag) {
    if (self != NULL) {
        self->base.vtable = lbl_8049A908;
        if (self != NULL) {
            self->base.vtable = lbl_8049A930;
            if (&self->mUpdateMaterialName != NULL) {
                self->mUpdateMaterialName.vtable = lbl_804994B0;
            }
            if (self != NULL) {
                self->base.vtable = lbl_8049AA08;
            }
        }
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

s32 fn_800C6B68(void) {
    return 0xB;
}

J3DAnmColor* fn_800C6B70(J3DAnmColor* self, s16 flag) {
    if (self != NULL) {
        self->base.vtable = lbl_8049A91C;
        if (self != NULL) {
            self->base.vtable = lbl_8049A930;
            if (&self->mUpdateMaterialName != NULL) {
                self->mUpdateMaterialName.vtable = lbl_804994B0;
            }
            if (self != NULL) {
                self->base.vtable = lbl_8049AA08;
            }
        }
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

s32 fn_800C6BF4(void) {
    return 0xA;
}

s32 fn_800C6BFC(void) {
    return 1;
}

void fn_800C6C04(void) {

}

extern u8 lbl_8049A944[]; /* JSURandomInputStream's vtable */
JSUIosBase* fn_800C6C08(JSUIosBase* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtbl = lbl_8049A944;
        if (self != NULL) {
            self->vtbl = lbl_8049A96C;
            if (self != NULL) {
                self->vtbl = lbl_8049AA08;
            }
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

s32 fn_800C6C74(void) {
    return 0xF;
}

UnkStruct_800C54B4* fn_800C6C7C(UnkStruct_800C54B4* self, s16 flag) {
    if (self != NULL) {
        self->base.vtable = lbl_8049A958;
        if (self != NULL) {
            self->base.vtable = lbl_8049A96C;
            if (self != NULL) {
                self->base.vtable = lbl_8049AA08;
            }
        }
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

s32 fn_800C6CE8(void) {
    return 0xE;
}

s32 fn_800C6CF0(void) {
    return 7;
}

void fn_800C6CF8(void) {

}

extern u8 lbl_8049A980[]; /* JSURandomInputStream's vtable */
extern u8 lbl_8049A994[]; /* JSUInputStream's vtable */
JSUIosBase* fn_800C6CFC(JSUIosBase* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtbl = lbl_8049A980;
        if (self != NULL) {
            self->vtbl = lbl_8049A994;
            if (self != NULL) {
                self->vtbl = lbl_8049AA08;
            }
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

s32 fn_800C6D68(void) {
    return 13;
}

HandlerTable* fn_800C6D70(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049A994;
        if (self != NULL) {
            self->vtable = lbl_8049AA08;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

s32 fn_800C6DCC(void) {
    return 3;
}

f32 fn_800C6DD4(void) {
    extern f32 lbl_8053BC00;
    return lbl_8053BC00;
}

extern u8 lbl_8049A9A8[]; /* JSURandomInputStream's vtable */
JSUIosBase* fn_800C6DDC(JSUIosBase* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtbl = lbl_8049A9A8;
        if (self != NULL) {
            self->vtbl = lbl_8049A994;
            if (self != NULL) {
                self->vtbl = lbl_8049AA08;
            }
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

s32 fn_800C6E48(void) {
    return 12;
}

J3DAnmTextureSRTKey* fn_800C6E50(J3DAnmTextureSRTKey* self, s16 flag) {
    if (self != NULL) {
        self->vtable = lbl_8049A9BC;
        if (&self->mPostUpdateMaterialName != NULL) {
            self->mPostUpdateMaterialName.vtable = lbl_804994B0;
        }
        if (&self->mUpdateMaterialName != NULL) {
            self->mUpdateMaterialName.vtable = lbl_804994B0;
        }
        if (self != NULL) {
            self->vtable = lbl_8049AA08;
        }
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

s32 fn_800C6ED8(void) {
    return 4;
}

J3DAnmTransform* fn_800C6EE0(J3DAnmTransform* self, s16 flag) {
    if (self != NULL) {
        self->base.vtable = lbl_8049A9CC;
        if (self != NULL) {
            self->base.vtable = lbl_8049A9E0;
            if (self != NULL) {
                self->base.vtable = lbl_8049A9F4;
                if (self != NULL) {
                    self->base.vtable = lbl_8049AA08;
                }
            }
        }
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

s32 fn_800C6F5C(void) {
    return 0x10;
}

JSUIosBase* fn_800C6F64(JSUIosBase* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtbl = lbl_8049A9E0;
        if (self != NULL) {
            self->vtbl = lbl_8049A9F4;
            if (self != NULL) {
                self->vtbl = lbl_8049AA08;
            }
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

s32 fn_800C6FD0(void) {
    return 9;
}

HandlerTable* fn_800C6FD8(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049A9F4;
        if (self != NULL) {
            self->vtable = lbl_8049AA08;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

s32 fn_800C7034(void) {
    return 0;
}

void fn_800C73EC(J3DMaterialAnm* self) {
    s32 i;

    for (i = 0; i < 2; i++) {
        self->mMatColorAnm[i].mAnmFlag = 0;
    }
    for (i = 0; i < 8; i++) {
        self->mTexNoAnm[i].mAnmFlag = 0;
    }
    for (i = 0; i < 4; i++) {
        self->mTevColorAnm[i].mAnmFlag = 0;
    }
    for (i = 0; i < 4; i++) {
        self->mTevKColorAnm[i].mAnmFlag = 0;
    }
    for (i = 0; i < 8; i++) {
        self->mTexMtxAnm[i].mAnmFlag = 0;
    }
}

#pragma cplusplus on
extern "C" void fn_800C745C(const J3DMaterialAnm* self, J3DMaterial* material) {
    for (u32 i = 0; i < 2; i++) {
        if (self->mMatColorAnm[i].mAnmFlag != 0) {
            ((const J3DMatColorAnm*)&self->mMatColorAnm[i])->calc(material->getMatColor(i));
        }
    }
    for (u32 i = 0; i < 8; i++) {
        if (self->mTexNoAnm[i].mAnmFlag != 0) {
            u16 texNo;
            ((const J3DTexNoAnmVirtual*)&self->mTexNoAnm[i])->calc(&texNo);
            material->getTevBlock()->setTexNo(i, texNo);
        }
    }
    for (u32 i = 0; i < 3; i++) {
        if (self->mTevColorAnm[i].mAnmFlag != 0) {
            ((const J3DTevColorAnm*)&self->mTevColorAnm[i])->calc(material->getTevColor(i));
        }
    }
    for (u32 i = 0; i < 4; i++) {
        if (self->mTevKColorAnm[i].mAnmFlag != 0) {
            ((const J3DTevKColorAnm*)&self->mTevKColorAnm[i])->calc(material->getTevKColor(i));
        }
    }
    for (u32 i = 0; i < 8; i++) {
        if (self->mTexMtxAnm[i].mAnmFlag != 0) {
            J3DTexMtxAnm_calc(&self->mTexMtxAnm[i],
                              (J3DTextureSRTInfo*)material->getTexGenBlock()->getTexMtx(i)->mScale);
        }
    }
}
#pragma cplusplus reset

s32 fn_800C7648(void) {
    return 0;
}

s32 fn_800C7650(void) {
    return 0;
}

void fn_800C7658(void) {

}

void fn_800C765C(J3DTexNoAnm* self, u16* texNo) {
    J3DAnmTexPatternFull* anmTexPattern = self->mAnmTexPattern;

    fn_800C615C(anmTexPattern, self->mAnmIndex, texNo);
}
void fn_800C768C(J3DMaterialAnm* self, s32 idx, const J3DMaterialValueAnm* anm) {
    if (anm == NULL) {
        self->mTexMtxAnm[idx].mAnmFlag = 0;
    } else {
        J3DMaterialValueAnm_copy(&self->mTexMtxAnm[idx], anm);
    }
}

void fn_800C76CC(J3DMaterialAnm* self, s32 idx, const J3DMaterialValueAnm* anm) {
    if (anm == NULL) {
        self->mTevColorAnm[idx].mAnmFlag = 0;
    } else {
        J3DMaterialValueAnm_copy(&self->mTevColorAnm[idx], anm);
    }
}

void fn_800C770C(J3DMaterialAnm* self, s32 idx, const J3DMaterialValueAnm* anm) {
    if (anm == NULL) {
        self->mTevKColorAnm[idx].mAnmFlag = 0;
    } else {
        J3DMaterialValueAnm_copy(&self->mTevKColorAnm[idx], anm);
    }
}

J3DMaterialAnm* fn_800C774C(J3DMaterialAnm* self, s16 flag) {
    if (self != NULL) {
        self->vtable = lbl_8049AA18;
        fn_80066F84(self->mTevKColorAnm, dtor_800C7918, sizeof(J3DMaterialValueAnm), 4);
        fn_80066F84(self->mTevColorAnm, dtor_800C78DC, sizeof(J3DMaterialValueAnm), 4);
        fn_80066F84(self->mTexNoAnm, dtor_800C7894, sizeof(J3DTexNoAnm), 8);
        fn_80066F84(self->mTexMtxAnm, dtor_800C7858, sizeof(J3DMaterialValueAnm), 8);
        fn_80066F84(self->mMatColorAnm, dtor_800C781C, sizeof(J3DMaterialValueAnm), 2);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

J3DMaterialValueAnm* dtor_800C781C(J3DMaterialValueAnm* self, s16 flag) {
    if (self != NULL) {
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

J3DMaterialValueAnm* dtor_800C7858(J3DMaterialValueAnm* self, s16 flag) {
    if (self != NULL) {
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

J3DTexNoAnm* dtor_800C7894(J3DTexNoAnm* self, s16 flag) {
    if (self != NULL) {
        self->vtable = lbl_8049AA28;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

J3DMaterialValueAnm* dtor_800C78DC(J3DMaterialValueAnm* self, s16 flag) {
    if (self != NULL) {
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

J3DMaterialValueAnm* dtor_800C7918(J3DMaterialValueAnm* self, s16 flag) {
    if (self != NULL) {
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern void* lbl_8049AA18[]; /* J3DMaterialAnm vtable */
void fn_8003F648(void); /* PPCSync */
void fn_80040FEC(void* addr, u32 size); /* DCStoreRangeNoSync */
void fn_800C7978(J3DDeformData* self, J3DVertexBuffer* buffer);
void fn_800C7A4C(J3DDeformer* self, J3DVertexBuffer* buffer, u16 idx); /* J3DDeformer::deform */
void fn_800C8290(J3DDeformer* self, J3DVertexBuffer* buffer, u16 idx, f32* weightList); /* J3DDeformer::deform */
void fn_800C845C(J3DDeformer* self, int keyNum, f32* weightList); /* J3DDeformer::normalizeWeight */
/* J3DDeformer::deform_VtxPosF32 */
void fn_800C7BB4(J3DDeformer* self, J3DVertexBuffer* buffer, J3DCluster* cluster, J3DClusterKey* key, f32* weightList);
/* J3DDeformer::deform_VtxNrmF32 */
void fn_800C7E20(J3DDeformer* self, J3DVertexBuffer* buffer, J3DCluster* cluster, J3DClusterKey* key, f32* weightList);
void fn_8004704C(const Vec3f* src, Vec3f* unit); /* PSVECNormalize */
extern f32 lbl_80535C20[1025];                   /* JMath asin/acos table */

/* JMAAcosRadian */
static inline f32 acosRadian(f32 value) {
    if (value >= 1.0f) {
        return 0.0f;
    }
    if (value <= -1.0f) {
        return 3.1415927f;
    }
    if (value < 0.0f) {
        return lbl_80535C20[fn_80067334(-value * 1023.5f)] + 1.5707964f;
    }
    return 1.5707964f - lbl_80535C20[fn_80067334(value * 1023.5f)];
}

/* The angle whose cosine is value, in degrees */
static inline f32 acosDegree(f32 value) {
    if (value >= 1.0f) {
        return 0.0f;
    }
    if (value > -1.0f) {
        return acosRadian(value) * 57.29578f;
    }
    return 180.0f;
}

void fn_800C7954(J3DDeformData* self, J3DModel* model) {
    fn_800C7978(self, &model->mVertexBuffer);
}

void fn_800C7978(J3DDeformData* self, J3DVertexBuffer* buffer) {
    u16 i;

    J3DVertexBuffer_swapVtxPosArrayPointer(buffer);
    J3DVertexBuffer_swapVtxNrmArrayPointer(buffer);
    for (i = 0; i < self->mClusterNum; i++) {
        fn_800C7A4C(self->mClusterPointer[i].mDeformer, buffer, i);
    }
    fn_80040FEC(buffer->mVtxPosArray[0], buffer->mVtxData->mVtxNum * sizeof(struct Vec));
    fn_80040FEC(buffer->mVtxNrmArray[0], buffer->mVtxData->mNrmNum * sizeof(struct Vec));
    fn_8003F648();
    buffer->mCurrentVtxPos = buffer->mVtxPosArray[0];
    buffer->mCurrentVtxNrm = buffer->mVtxNrmArray[0];
}

#pragma cplusplus on
extern "C" void fn_800C7A4C(J3DDeformer* self, J3DVertexBuffer* buffer, u16 idx) {
    u16 weightIdx = 0;

    if (self->mAnmCluster != 0) {
        for (u16 i = 0; i < idx; i++) {
            weightIdx += J3DDeformData_getClusterPointer(self->mDeformData, i)->mKeyNum;
        }

        u16 keyNum = J3DDeformData_getClusterPointer(self->mDeformData, idx)->mKeyNum;
        for (u16 i = 0; i < keyNum; i++) {
            self->mWeightList[i] = self->mAnmCluster->getWeight(weightIdx++);
        }

        fn_800C8290(self, buffer, idx, self->mWeightList);
    }
}

#pragma cplusplus on
extern "C" void fn_800C7BB4(J3DDeformer* self, J3DVertexBuffer* buffer, J3DCluster* cluster, J3DClusterKey* key, f32* weightList) {
    int posNum = cluster->mPosNum;
    int keyNum = cluster->mKeyNum;
    f32* dstArray = (f32*)buffer->mVtxPosArray[0];
    f32* srcArray = self->mDeformData->mVtxPos;
    u16* posDstIdx = cluster->mPosDstIdx;

    for (int i = 0; i < posNum; i++) {
        int idx = posDstIdx[i] * 3;
        dstArray[idx + 0] = 0.0f;
        dstArray[idx + 1] = 0.0f;
        dstArray[idx + 2] = 0.0f;
    }

    f32 sign[2] = {1.0f, -1.0f};

    for (u16 i = 0; i < posNum; i++) {
        int dstIdx = cluster->mPosDstIdx[i] * 3;
        f32* dst = &dstArray[dstIdx];

        for (u16 j = 0; j < keyNum; j++) {
            u32 posIdx = key[j].mPosIdx[i];
            u32 signX = (posIdx >> 15) & 1;
            u32 signY = (posIdx >> 14) & 1;
            u32 signZ = (posIdx >> 13) & 1;
            f32* src = &srcArray[(posIdx & ~0xE000) * 3];
            f32 x = src[0];
            f32 y = src[1];
            f32 z = src[2];

            x *= sign[signX];
            y *= sign[signY];
            z *= sign[signZ];

            dst[0] += x * weightList[j];
            dst[1] += y * weightList[j];
            dst[2] += z * weightList[j];
        }
    }
}

#pragma cplusplus on
extern "C" void fn_800C7E20(J3DDeformer* self, J3DVertexBuffer* buffer, J3DCluster* cluster, J3DClusterKey* key, f32* weightList) {
    f32* dstArray = (f32*)buffer->mVtxNrmArray[0];
    f32* srcArray = self->mDeformData->mVtxNrm;
    f32* nrmList = self->mNrmList;
    u16 keyNum = cluster->mKeyNum;
    int vertexNum = cluster->mVertexNum;

    for (u16 i = 0; i < cluster->mNrmNum; i++) {
        int nrmIdx = i * 3;
        f32* nrm = &nrmList[nrmIdx];

        nrm[0] = 0.0f;
        nrm[1] = 0.0f;
        nrm[2] = 0.0f;

        for (u16 j = 0; j < keyNum; j++) {
            u32 idx = key[j].mNrmIdx[i];
            f32 x;
            f32 y;
            f32 z;

            if (idx & 0x8000) {
                x = -srcArray[(idx & ~0xE000) * 3 + 0];
            } else {
                x = srcArray[(idx & ~0xE000) * 3 + 0];
            }
            if (idx & 0x4000) {
                y = -srcArray[(idx & ~0xE000) * 3 + 1];
            } else {
                y = srcArray[(idx & ~0xE000) * 3 + 1];
            }
            if (idx & 0x2000) {
                z = -srcArray[(idx & ~0xE000) * 3 + 2];
            } else {
                z = srcArray[(idx & ~0xE000) * 3 + 2];
            }

            nrm[0] += x * weightList[j];
            nrm[1] += y * weightList[j];
            nrm[2] += z * weightList[j];
        }

        fn_8004704C((Vec3f*)nrm, (Vec3f*)nrm);
    }

    for (u16 i = 0; i < vertexNum; i++) {
        J3DClusterVertex* vertex = &cluster->mClusterVertex[i];
        Vec3f average;

        average.x = 0.0f;
        average.y = 0.0f;
        average.z = 0.0f;

        f32 scale = 1.0f / vertex->mNum;
        for (u16 j = 0; j < vertex->mNum; j++) {
            int srcIdx = vertex->mSrcIdx[j] * 3;
            f32* src = &nrmList[srcIdx];

            average.x += scale * src[0];
            average.y += scale * src[1];
            average.z += scale * src[2];
        }

        fn_8004704C(&average, &average);

        for (u16 j = 0; j < vertex->mNum; j++) {
            u16 dstNrm = vertex->mDstIdx[j];

            if (dstNrm != 0xFFFF) {
                int dstIdx = dstNrm * 3;
                u16 srcNrm = vertex->mSrcIdx[j];
                int srcIdx = srcNrm * 3;
                f32* src = &nrmList[srcIdx];
                f32 angle = acosDegree(average.x * src[0] + average.y * src[1] + average.z * src[2]);

                if (angle <= cluster->mMinAngle) {
                    dstArray[dstIdx + 0] = average.x;
                    dstArray[dstIdx + 1] = average.y;
                    dstArray[dstIdx + 2] = average.z;
                } else if (angle > cluster->mMaxAngle) {
                    dstArray[dstIdx + 0] = nrmList[srcNrm * 3 + 0];
                    dstArray[dstIdx + 1] = nrmList[srcNrm * 3 + 1];
                    dstArray[dstIdx + 2] = nrmList[srcNrm * 3 + 2];
                } else {
                    f32 ratio = (angle - cluster->mMinAngle) / (cluster->mMaxAngle - cluster->mMinAngle);
                    f32 invRatio = 1.0f - ratio;

                    dstArray[dstIdx + 0] = ratio * src[0] + invRatio * average.x;
                    dstArray[dstIdx + 1] = ratio * src[1] + invRatio * average.y;
                    dstArray[dstIdx + 2] = ratio * src[2] + invRatio * average.z;
                }
            }
        }
    }
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800C8290(J3DDeformer* self, J3DVertexBuffer* buffer, u16 idx, f32* weightList) {
    if ((self->mFlags & 2) && buffer->mVtxData->mVtxPosType == 4 /* GX_F32 */) {
        J3DCluster* cluster = J3DDeformData_getClusterPointer(self->mDeformData, idx);
        u16 keyIdx = 0;

        for (u16 i = 0; i < idx; i++) {
            keyIdx += J3DDeformData_getClusterPointer(self->mDeformData, i)->mKeyNum + 1;
        }

        J3DClusterKey* key = J3DDeformData_getClusterKeyPointer(self->mDeformData, keyIdx);
        fn_800C845C(self, cluster->mKeyNum, weightList);
        fn_800C7BB4(self, buffer, cluster, key, weightList);
        if ((self->mFlags & 1) && cluster->mFlags != 0 && buffer->mVtxData->mVtxNrmType == 4 /* GX_F32 */) {
            fn_800C7E20(self, buffer, cluster, key, weightList);
        }
    }
}
#pragma cplusplus reset

#pragma cplusplus reset

void fn_800C845C(J3DDeformer* self, int keyNum, f32* weightList) {
    f32 totalWeight = 0.0f;
    f32 scale;
    u16 i;

    for (i = 0; i < keyNum; i++) {
        totalWeight += weightList[i];
    }

    scale = 1.0f / totalWeight;
    for (i = 0; i < keyNum; i++) {
        weightList[i] *= scale;
    }
}

/* fn_800CDFD0 calls fn_800C8650, it doesn't inline it */
#pragma cplusplus on
#pragma auto_inline off
extern "C" void fn_800C85B8(Vec* __restrict scale, const Mtx mtx) {
    lbl_80536E24 = *scale;
    Vec3f init = lbl_80463558;
    lbl_80536E30 = init;
    fn_800932D4(mtx, lbl_80536DF4, scale->x, scale->y, scale->z);
}

extern "C" void fn_800C8650(Vec* __restrict scale, const Mtx mtx) {
    Vec3f init = lbl_80463564;

    lbl_80536E30 = init;
    lbl_80536E24 = *scale;
    fn_800932D4(mtx, lbl_80536DF4, scale->x, scale->y, scale->z);
}

extern "C" void fn_800C86E8(const J3DTransformInfo* info) {
    J3DJoint* joint = lbl_8053A9EC;
    J3DMtxBuffer* mtxBuffer = lbl_8053A9E8;
    u16 jntNo = joint->mJntNo;
    f32 (*anmMtx)[4] = mtxBuffer->getAnmMtx(jntNo);

    lbl_80536E24.x *= info->mScale.x;
    lbl_80536E24.y *= info->mScale.y;
    lbl_80536E24.z *= info->mScale.z;
    fn_800BBADC(info, anmMtx);
    if (!checkScaleOne(&lbl_80536E24)) {
        mtxBuffer->setScaleFlag(jntNo, 0);
        fn_800932D4(anmMtx, anmMtx, info->mScale.x, info->mScale.y, info->mScale.z);
    } else {
        mtxBuffer->setScaleFlag(jntNo, 1);
    }
    fn_800468F8(lbl_80536DF4, anmMtx, lbl_80536DF4);
    fn_800468C4(lbl_80536DF4, anmMtx);
}

extern "C" void fn_800BBB8C(s16 rotX, s16 rotY, s16 rotZ, f32 x, f32 y, f32 z, f32 (*dst)[4]); /* J3DGetTranslateRotateMtx */
extern "C" void fn_800C8800(J3DTransformInfo* __restrict info) {
    J3DJoint* joint = lbl_8053A9EC;
    J3DMtxBuffer* mtxBuffer = lbl_8053A9E8;
    u16 jntNo = joint->mJntNo;
    f32 (*anmMtx)[4] = mtxBuffer->getAnmMtx(jntNo);

    fn_800BBB8C(info->mRotation[0], info->mRotation[1], info->mRotation[2], info->mTranslate.x * lbl_80536E24.x,
                info->mTranslate.y * lbl_80536E24.y, info->mTranslate.z * lbl_80536E24.z, anmMtx);
    fn_800468F8(lbl_80536DF4, anmMtx, lbl_80536DF4);
    lbl_80536E24.x *= info->mScale.x;
    lbl_80536E24.y *= info->mScale.y;
    lbl_80536E24.z *= info->mScale.z;
    if (!checkScaleOne(&lbl_80536E24)) {
        mtxBuffer->setScaleFlag(jntNo, 0);
        fn_800932D4(lbl_80536DF4, anmMtx, lbl_80536E24.x, lbl_80536E24.y, lbl_80536E24.z);
        anmMtx[0][3] = lbl_80536DF4[0][3];
        anmMtx[1][3] = lbl_80536DF4[1][3];
        anmMtx[2][3] = lbl_80536DF4[2][3];
    } else {
        mtxBuffer->setScaleFlag(jntNo, 1);
        fn_800468C4(lbl_80536DF4, anmMtx);
    }
}

extern "C" void fn_800C8968(const J3DTransformInfo* info) {
    J3DJoint* joint = lbl_8053A9EC;
    J3DMtxBuffer* mtxBuffer = lbl_8053A9E8;
    u16 jntNo = joint->mJntNo;
    f32 (*anmMtx)[4] = mtxBuffer->getAnmMtx(jntNo);

    fn_800BBADC(info, anmMtx);
    if (info->mScale.x == 1.0f && info->mScale.y == 1.0f && info->mScale.z == 1.0f) {
        mtxBuffer->setScaleFlag(jntNo, 1);
    } else {
        mtxBuffer->setScaleFlag(jntNo, 0);
        fn_800932D4(anmMtx, anmMtx, info->mScale.x, info->mScale.y, info->mScale.z);
    }
    if (joint->mScaleCompensate == 1) {
        f32 invX = __fres(lbl_80536E30.x);
        f32 invY = __fres(lbl_80536E30.y);
        f32 invZ = __fres(lbl_80536E30.z);

        anmMtx[0][0] *= invX;
        anmMtx[0][1] *= invX;
        anmMtx[0][2] *= invX;
        anmMtx[1][0] *= invY;
        anmMtx[1][1] *= invY;
        anmMtx[1][2] *= invY;
        anmMtx[2][0] *= invZ;
        anmMtx[2][1] *= invZ;
        anmMtx[2][2] *= invZ;
    }
    fn_800468F8(lbl_80536DF4, anmMtx, lbl_80536DF4);
    fn_800468C4(lbl_80536DF4, anmMtx);
    lbl_80536E30 = info->mScale;
}

extern "C" void fn_800C8AE0(J3DJoint* self, J3DJoint* child) {
    J3DJoint* joint;

    if (self->mChild == 0) {
        self->mChild = child;
        return;
    }
    joint = self->mChild;
    while (joint->mYounger != 0) {
        joint = joint->mYounger;
    }
    joint->mYounger = child;
}

/* J3DJoint::initialize */
extern "C" J3DJoint* fn_800C8B14(J3DJoint* self) {
    self->mCallBackUserData = NULL;
    self->mCallBack = NULL;
    self->unk_0x08 = NULL;
    self->mChild = 0;
    self->mYounger = 0;
    self->mJntNo = 0;
    self->mKind = 1;
    self->mScaleCompensate = 0;
    self->mTransformInfo = lbl_804633E8;
    self->mBoundingSphereRadius = 0.0f;
    self->mMtxCalc = 0;
    self->mMesh = 0;

    Vec3f min = lbl_80463570;
    self->mMin = min;
    Vec3f max = lbl_8046357C;
    self->mMax = max;
    return self;
}

extern "C" void fn_800C8C10(J3DJoint* self) {
    f32 (*anmMtx)[4] = lbl_80536C50.getModel()->getAnmMtx(self->mJntNo);

    lbl_80536C50.getDrawBuffer(0)->setZMtx(anmMtx);
    lbl_80536C50.getDrawBuffer(1)->setZMtx(anmMtx);

    for (J3DMaterial* mesh = self->getMesh(); mesh != NULL;) {
        if (mesh->getShape()->checkFlag(1)) {
            mesh = mesh->getNext();
        } else {
            J3DMatPacket* matPacket = lbl_80536C50.getModel()->getMatPacket(mesh->mIndex);
            J3DShapePacket* shapePacket = lbl_80536C50.getModel()->getShapePacket(mesh->getShape()->getIndex());

            if (!matPacket->isLocked()) {
                if (mesh->getMaterialAnm() != 0) {
                    mesh->getMaterialAnm()->calc(mesh);
                }
                mesh->calc(anmMtx);
            }

            fn_800BF700(mesh);
            matPacket->setMaterialAnmID(mesh->getMaterialAnm());
            matPacket->setShapePacket(shapePacket);

            J3DDrawBuffer* drawBuffer = lbl_80536C50.getDrawBuffer(mesh->isDrawModeOpaTexEdge());
            if (matPacket->entry(drawBuffer)) {
                lbl_80536C50.setMatPacket(matPacket);
                lbl_8053A9E0++;
                mesh->makeDisplayList();
            }
            mesh = mesh->getNext();
        }
    }
}

#pragma cplusplus on
extern "C" void fn_800C8DAC(J3DJoint* self) {
    J3DJointCallBack callBack;
    J3DMtxCalc* prevMtxCalc = 0;
    Mtx prevMtx;

    fn_800468C4(lbl_80536DF4, prevMtx);
    Vec prevS = lbl_80536E24;
    Vec prevParentS = lbl_80536E30;

    if (self->mMtxCalc != 0) {
        J3DMtxCalc* mtxCalc = self->mMtxCalc;
        prevMtxCalc = lbl_8053A9F0;
        lbl_8053A9EC = self;
        lbl_8053A9F0 = mtxCalc;
        mtxCalc->calc();
    } else if (lbl_8053A9F0 != 0) {
        lbl_8053A9EC = self;
        lbl_8053A9F0->calc();
    }

    callBack = (J3DJointCallBack)self->mCallBack;
    if (callBack != 0) {
        callBack(self, 0);
    }

    if (self->mChild != 0) {
        fn_800C8DAC(self->mChild);
    }

    fn_800468C4(prevMtx, lbl_80536DF4);
    lbl_80536E24 = prevS;
    lbl_80536E30 = prevParentS;
    if (prevMtxCalc != 0) {
        lbl_8053A9F0 = prevMtxCalc;
    }

    if (callBack != 0) {
        callBack(self, 1);
    }

    if (self->mYounger != 0) {
        fn_800C8DAC(self->mYounger);
    }
}

extern "C" J3DMaterialFactory* fn_800C8F54(J3DMaterialFactory* __restrict self, const J3DMaterialBlock* __restrict block) {
    self->mMaterialNum = block->mMaterialNum;
    self->mpMaterialInitData = fn_800CC070(block, (u32)block->mpMaterialInitData);
    self->mpMaterialID = fn_800A64FC(block, (u32)block->mpMaterialID);
    if (block->mIndInitDataOffset != 0 && block->mIndInitDataOffset - (u32)block->mpNameTable > 4) {
        self->mpIndInitData = fn_800CC058(block, block->mIndInitDataOffset);
    } else {
        self->mpIndInitData = 0;
    }
    self->mpCullMode = fn_800B190C(block, block->mCullModeOffset);
    self->mpMatColor = fn_800B18F4(block, block->mMatColorOffset);
    self->mpColorChanNum = fn_800A64CC(block, block->mColorChanNumOffset);
    self->mpColorChanInfo = fn_800CC040(block, block->mColorChanInfoOffset);
    self->mpAmbColor = fn_800B18F4(block, block->mAmbColorOffset);
    self->mpLightInfo = fn_800CC028(block, block->mLightInfoOffset);
    self->mpTexGenNum = fn_800A64CC(block, block->mTexGenNumOffset);
    self->mpTexCoordInfo = fn_800CC010(block, block->mTexCoordInfoOffset);
    self->unk_0x2C = fn_800CBFF8(block, block->unk_0x3C);
    self->mpTexMtxInfo = fn_800CBFE0(block, block->mTexMtxInfoOffset);
    self->unk_0x34 = fn_800CBFE0(block, block->unk_0x44);
    self->mpTexNo = fn_800A64FC(block, block->mTexNoOffset);
    self->mpTevOrderInfo = fn_800CBFC8(block, block->mTevOrderInfoOffset);
    self->mpTevColor = fn_800B187C(block, block->mTevColorOffset);
    self->mpTevKColor = fn_800B18F4(block, block->mTevKColorOffset);
    self->mpTevStageNum = fn_800A64CC(block, block->mTevStageNumOffset);
    self->mpTevStageInfo = fn_800CBFB0(block, block->mTevStageInfoOffset);
    self->unk_0x54 = fn_800CBF98(block, block->unk_0x60);
    self->mpTevSwapModeTableInfo = fn_800CBF80(block, block->mTevSwapModeTableInfoOffset);
    self->mpFogInfo = fn_800CBF68(block, block->mFogInfoOffset);
    self->mpAlphaCompInfo = fn_800CBF50(block, block->mAlphaCompInfoOffset);
    self->mpBlendInfo = fn_800CBF38(block, block->mBlendInfoOffset);
    self->mpZModeInfo = fn_800CBF20(block, block->mZModeInfoOffset);
    self->mpZCompLoc = fn_800A64CC(block, block->mZCompLocOffset);
    self->mpDither = fn_800A64CC(block, block->mDitherOffset);
    self->mpNBTScaleInfo = fn_800CBF08(block, block->mNBTScaleInfoOffset);
    self->mpDisplayListInit = 0;
    self->mpPatchingInfo = 0;
    self->mpCurrentMtxInfo = 0;
    self->mpMaterialMode = 0;
    return self;
}

#pragma cplusplus reset

extern "C" J3DMaterialFactory* fn_800C919C(J3DMaterialFactory* __restrict self, const J3DMaterialDLBlock* __restrict block) {
    self->mMaterialNum = block->mMaterialNum;
    self->mpMaterialInitData = 0;
    self->mpDisplayListInit = (struct J3DDisplayListInit*)fn_800CBEF0((u8*)block, block->mDisplayListInitOffset);
    self->mpPatchingInfo = (struct J3DPatchingInfo*)fn_800CBED8((u8*)block, block->mPatchingInfoOffset);
    self->mpCurrentMtxInfo = (struct J3DCurrentMtxInfo*)fn_800CBEC0((u8*)block, block->mCurrentMtxInfoOffset);
    self->mpMaterialMode = fn_800A64CC(block, block->mMaterialModeOffset);
    return self;
}

extern "C" s32 fn_800C9224(const J3DMaterialFactory* self) {
    s32 count = 0;
    s32 maxID = -1;
    u16 i;

    for (i = 0; i < self->mMaterialNum; i++) {
        if (maxID < self->mpMaterialID[i]) {
            maxID = self->mpMaterialID[i];
            count++;
        }
    }
    return count;
}

extern "C" J3DMaterial* fn_800C926C(J3DMaterialFactory* self, J3DMaterial* material, s32 type, s32 idx, u32 flags) {
    switch (type) {
    case 0:
        material = fn_800C92E8(self, material, idx, flags);
        break;
    case 1:
        material = fn_800CA7F0(self, material, idx, flags);
        break;
    case 2:
        material = fn_800C9D20(self, material, idx, flags);
        break;
    }
    return material;
}

#pragma auto_inline reset
#pragma cplusplus reset

void fn_800C9CF4(void) {

}

void fn_800C9CF8(void) {

}

void fn_800C9CFC(void) {

}

void fn_800C9D00(void) {

}

void fn_800C9D04(void) {

}

void fn_800C9D08(void) {

}

s32 fn_800C9D0C(void) {
    return 0;
}

void fn_800C9D14(void) {

}

void fn_800C9D18(void) {

}

void fn_800C9D1C(void) {

}

/* J3DCurrentMtx::setCurrentTexMtx */
static inline void J3DCurrentMtx_setCurrentTexMtx(u32* currentMtx, u32 mtx0, u32 mtx1, u32 mtx2, u32 mtx3, u32 mtx4,
                                                  u32 mtx5, u32 mtx6, u32 mtx7) {
    currentMtx[0] = mtx0 << 6 | mtx1 << 12 | mtx2 << 18 | mtx3 << 24;
    currentMtx[1] = mtx4 | mtx5 << 6 | mtx6 << 12 | mtx7 << 18;
}

/* J3DMaterialFactory::newTexGenNum */
static inline u32 J3DMaterialFactory_newTexGenNum(const J3DMaterialFactory* factory, s32 idx) {
    J3DMaterialInitData* initData = &factory->mpMaterialInitData[factory->mpMaterialID[idx]];

    if (initData->mTexGenNumIdx != 0xFF) {
        return factory->mpTexGenNum[initData->mTexGenNumIdx];
    }
    return 0;
}

void* fn_800CA644(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_8049A4A0;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus on
extern "C" J3DTexCoord fn_800CB194(J3DMaterialFactory* factory, s32 idx, s32 no);
extern "C" void fn_800CA68C(J3DMaterialFactory* self, J3DMaterial* material, s32 idx) {
    J3DTexCoord coord[8];
    u32 texGenNum = J3DMaterialFactory_newTexGenNum(self, idx);

    for (u8 i = 0; i < texGenNum; i++) {
        coord[i] = fn_800CB194(self, idx, i);
    }
    J3DCurrentMtx_setCurrentTexMtx(material->mCurrentMtx, coord[0].getTexGenMtx(), coord[1].getTexGenMtx(),
                                   coord[2].getTexGenMtx(), coord[3].getTexGenMtx(), coord[4].getTexGenMtx(),
                                   coord[5].getTexGenMtx(), coord[6].getTexGenMtx(), coord[7].getTexGenMtx());
}

#pragma cplusplus on
/* J3DMaterialFactory::createLockedMaterial */
extern "C" J3DMaterial* fn_800CA7F0(J3DMaterialFactory* self, J3DMaterial* material, s32 idx, u32 flags) {
    if (material == 0) {
        material = new J3DLockedMaterial();
        material->mColorBlock = (J3DColorBlock*)new J3DColorBlockNull();
        material->mTexGenBlock = (J3DTexGenBlock*)new J3DTexGenBlockNull();
        material->mTevBlock = (J3DTevBlock*)new J3DTevBlockNull();
        material->mIndBlock = (J3DIndBlock*)new J3DIndBlockNull();
        material->mPEBlock = (J3DPEBlock*)new J3DPEBlockNull();
        material->mIndex = idx;
        material->mMaterialMode = self->mpMaterialMode[idx];
    }

    material->mCurrentMtx = self->mpCurrentMtxInfo[idx];

    material->mColorBlock->setMatColorOffset(self->mpPatchingInfo[idx].mMatColorOffset);
    material->mColorBlock->setColorChanOffset(self->mpPatchingInfo[idx].mColorChanOffset);
    material->mTexGenBlock->setTexMtxOffset(self->mpPatchingInfo[idx].mTexMtxOffset);
    material->mTevBlock->setTexNoOffset(self->mpPatchingInfo[idx].mTexNoOffset);
    material->mTevBlock->setTevRegOffset(self->mpPatchingInfo[idx].mTevRegOffset);
    material->mPEBlock->setFogOffset(self->mpPatchingInfo[idx].mFogOffset);

    if (material->mSharedDLObj == 0) {
        material->mSharedDLObj = new J3DDisplayListObj();
        J3DDisplayListInit* init = &self->mpDisplayListInit[idx];
        fn_800BC2BC((J3DDisplayListObj*)material->mSharedDLObj, (void*)(init->mOffset + (u32)init), init->mSize);
    }
    return material;
}
#pragma cplusplus reset

#pragma cplusplus reset

void fn_800CAAA8(void) {

}

void fn_800CAAAC(UnkStruct_800CAAAC* arg0, s32 arg1) {
    arg0->unk_0x4 = arg1;
}

/* J3DMaterialFactory::countStages */
static inline u32 J3DMaterialFactory_countStages(const J3DMaterialFactory* factory, s32 idx) {
    J3DMaterialInitData* initData = &factory->mpMaterialInitData[factory->mpMaterialID[idx]];
    u32 stageCount = 0;
    u32 tevStageNum = 0;
    u32 i;

    if (initData->mTevStageNumIdx != 0xFF) {
        tevStageNum = factory->mpTevStageNum[initData->mTevStageNumIdx];
    }
    for (i = 0; i < 8; i++) {
        if (initData->mTexNoIdx[i] != 0xFFFF) {
            stageCount++;
        }
    }
    if (tevStageNum != stageCount && stageCount != 0) {
        return tevStageNum > stageCount ? tevStageNum : stageCount;
    }
    return tevStageNum;
}

s32 fn_800CAAB4(J3DMaterialFactory* factory, void* material, s32 type, s32 idx, u32 flags) {
    s32 size = 0;

    switch (type) {
    case 0:
        size = fn_800CAB34(factory, material, idx, flags);
        break;
    case 1:
        size = fn_800CAEC8(factory, material, idx, flags);
        break;
    case 2:
        size = fn_800CAD8C(factory, material, idx, flags);
        break;
    }
    return size;
}

#pragma cplusplus on
extern "C" s32 fn_800CAB34(J3DMaterialFactory* factory, void* material, s32 idx, u32 flags) {
    s32 size = 0;
    u32 stageNum;
    u32 tevStageNum;
    u32 texGenFlag;
    u32 colorFlag;
    u32 peFlag;
    u32 indFlag;
    J3DMaterialInitData* initData;
    s32 i;

    if (factory->mpDisplayListInit != NULL) {
        return fn_800CAEC8(factory, material, idx, flags);
    }
    stageNum = J3DMaterialFactory_countStages(factory, idx);
    tevStageNum = (flags & 0x001F0000) >> 16;
    if (stageNum > tevStageNum) {
        tevStageNum = stageNum;
    }
    if (J3DMaterialFactory_newTexGenNum(factory, idx) > 4) {
        texGenFlag = 0;
    } else {
        texGenFlag = flags & 0x0C000000;
    }
    colorFlag = flags & 0xC0000000;
    peFlag = flags & 0x30000000;
    indFlag = (flags & 0x01000000) ? 1 : 0;
    if (material == NULL) {
        size = 0x4C;
    }
    size += fn_800BEA6C(colorFlag);
    size += fn_800BEABC(texGenFlag);
    size += fn_800BEAE8((u16)tevStageNum);
    size += fn_800BEB30(indFlag);
    size += fn_800BEB44(peFlag, factory->mpMaterialInitData[factory->mpMaterialID[idx]].mMaterialMode);
    initData = &factory->mpMaterialInitData[factory->mpMaterialID[idx]];
    for (i = 0; i < 8; i++) {
        if (initData->mTexMtxIdx[i] != 0xFFFF) {
            size += 0x94;
        }
    }
    return size;
}
#pragma cplusplus reset
s32 fn_800CAD8C(J3DMaterialFactory* factory, void* material, s32 idx, u32 flags) {
    s32 size = 0;
    u32 indFlag;
    J3DMaterialInitData* initData;
    s32 i;

    if (material == NULL) {
        size = 0x4C;
    }
    indFlag = (flags & 0x03000000) ? 1 : 0;
    size += fn_800BEA6C(0x40000000);
    size += 0x134;
    size += fn_800BEB30(indFlag);
    size += fn_800BEB44(0x10000000, factory->mpMaterialInitData[factory->mpMaterialID[idx]].mMaterialMode);
    initData = &factory->mpMaterialInitData[factory->mpMaterialID[idx]];
    for (i = 0; i < 8; i++) {
        if (initData->mTexMtxIdx[i] != 0xFFFF) {
            size += 0x94;
        }
    }
    return size;
}

s32 fn_800CAEC8(J3DMaterialFactory* factory, void* material, s32 idx, u32 flags) {
    s32 size = 0;

    if (material == NULL) {
        size = 0x64;
    }
    size += 0x10;
    return size;
}

#pragma cplusplus on
extern "C" J3DGXColor fn_800CAEE0(J3DMaterialFactory* factory, s32 idx, s32 no) {
    J3DGXColor defaultColor = (GXColor){0xFF, 0xFF, 0xFF, 0xFF};
    u16 materialID = factory->mpMaterialID[idx];
    J3DMaterialInitData* initData = &factory->mpMaterialInitData[materialID];

    if (initData->mMatColorIdx[no] != 0xFFFF) {
        return factory->mpMatColor[initData->mMatColorIdx[no]];
    }
    return defaultColor;
}

extern "C" u8 fn_800CAF38(J3DMaterialFactory* factory, s32 idx) {
    u16 materialID = factory->mpMaterialID[idx];
    J3DMaterialInitData* initData = &factory->mpMaterialInitData[materialID];

    if (initData->mColorChanNumIdx != 0xFF) {
        return factory->mpColorChanNum[initData->mColorChanNumIdx];
    }
    return 0;
}

#pragma cplusplus on
extern "C" J3DColorChan fn_800CAF70(J3DMaterialFactory* factory, s32 idx, s32 no) {
    J3DMaterialInitData* initData = &factory->mpMaterialInitData[factory->mpMaterialID[idx]];

    if (initData->mColorChanIdx[no] != 0xFFFF) {
        return J3DColorChan(factory->mpColorChanInfo[initData->mColorChanIdx[no]]);
    }
    return J3DColorChan();
}
#pragma cplusplus reset

extern "C" J3DGXColor fn_800CB104(J3DMaterialFactory* factory, s32 idx, s32 no) {
    J3DGXColor defaultColor = (GXColor){0x32, 0x32, 0x32, 0x32};
    const J3DMaterialInitData& initData = factory->mpMaterialInitData[factory->mpMaterialID[idx]];
    u16 colorIdx = initData.mAmbColorIdx[no];

    if (colorIdx != 0xFFFF) {
        return factory->mpAmbColor[colorIdx];
    }
    return defaultColor;
}

extern "C" u8 fn_800CB15C(J3DMaterialFactory* factory, s32 idx) {
    u16 materialID = factory->mpMaterialID[idx];
    J3DMaterialInitData* initData = &factory->mpMaterialInitData[materialID];

    if (initData->mTexGenNumIdx != 0xFF) {
        return factory->mpTexGenNum[initData->mTexGenNumIdx];
    }
    return 0;
}

extern "C" J3DTexCoord fn_800CB194(J3DMaterialFactory* factory, s32 idx, s32 no) {
    u16 materialID = factory->mpMaterialID[idx];
    J3DMaterialInitData* initData = &factory->mpMaterialInitData[materialID];

    if (initData->mTexCoordIdx[no] != 0xFFFF) {
        return J3DTexCoord(factory->mpTexCoordInfo[initData->mTexCoordIdx[no]]);
    }
    return J3DTexCoord(lbl_80463450[0]);
}

extern "C" J3DTexMtx* fn_800CB1F4(J3DMaterialFactory* factory, s32 idx, s32 no) {
    J3DTexMtx* texMtx = 0;
    u16 materialID = factory->mpMaterialID[idx];
    J3DMaterialInitData* initData = &factory->mpMaterialInitData[materialID];

    if (initData->mTexMtxIdx[no] != 0xFFFF) {
        texMtx = new J3DTexMtx(factory->mpTexMtxInfo[initData->mTexMtxIdx[no]]);
    }
    return texMtx;
}

extern "C" u8 fn_800CB28C(J3DMaterialFactory* factory, s32 idx) {
    u16 materialID = factory->mpMaterialID[idx];
    J3DMaterialInitData* initData = &factory->mpMaterialInitData[materialID];

    if (initData->mCullModeIdx != 0xFF) {
        return factory->mpCullMode[initData->mCullModeIdx];
    }
    return 0xFF;
}

extern "C" u16 fn_800CB2CC(J3DMaterialFactory* factory, s32 idx, s32 no) {
    u16 materialID = factory->mpMaterialID[idx];
    J3DMaterialInitData* initData = &factory->mpMaterialInitData[materialID];

    if (initData->mTexNoIdx[no] != 0xFFFF) {
        return factory->mpTexNo[initData->mTexNoIdx[no]];
    }
    return 0xFFFF;
}

extern "C" J3DTevOrder fn_800CB314(J3DMaterialFactory* factory, s32 idx, s32 no) {
    u16 materialID = factory->mpMaterialID[idx];
    J3DMaterialInitData* initData = &factory->mpMaterialInitData[materialID];

    if (initData->mTevOrderIdx[no] != 0xFFFF) {
        return factory->mpTevOrderInfo[initData->mTevOrderIdx[no]];
    }
    return lbl_8053BBB4;
}

extern "C" J3DGXColorS10 fn_800CB360(J3DMaterialFactory* factory, s32 idx, s32 no) {
    J3DGXColorS10 defaultColor = (GXColorS10){0, 0, 0, 0};
    u16 materialID = factory->mpMaterialID[idx];
    J3DMaterialInitData* initData = &factory->mpMaterialInitData[materialID];

    if (initData->mTevColorIdx[no] != 0xFFFF) {
        return factory->mpTevColor[initData->mTevColorIdx[no]];
    }
    return defaultColor;
}

#pragma cplusplus on
extern "C" J3DGXColor fn_800CB3D0(J3DMaterialFactory* factory, s32 idx, s32 no) {
    J3DGXColor defaultColor = (GXColor){0xFF, 0xFF, 0xFF, 0xFF};
    u16 materialID = factory->mpMaterialID[idx];
    J3DMaterialInitData* initData = &factory->mpMaterialInitData[materialID];

    if (initData->mTevKColorIdx[no] != 0xFFFF) {
        return factory->mpTevKColor[initData->mTevKColorIdx[no]];
    }
    return defaultColor;
}
#pragma cplusplus reset

extern "C" u8 fn_800CB428(J3DMaterialFactory* factory, s32 idx) {
    u16 materialID = factory->mpMaterialID[idx];
    J3DMaterialInitData* initData = &factory->mpMaterialInitData[materialID];

    if (initData->mTevStageNumIdx != 0xFF) {
        return factory->mpTevStageNum[initData->mTevStageNumIdx];
    }
    return 0xFF;
}

#pragma cplusplus on
extern "C" void fn_800CB460(J3DTevStage* stage, J3DMaterialFactory* factory, s32 idx, s32 no) {
    J3DMaterialInitData* initData = &factory->mpMaterialInitData[factory->mpMaterialID[idx]];

    if (initData->mTevStageIdx[no] != 0xFFFF) {
        fn_800CB4C0(stage, &factory->mpTevStageInfo[initData->mTevStageIdx[no]]);
    } else {
        fn_800BE3F0(stage);
    }
}

J3DTevStage* fn_800CB4C0(J3DTevStage* self, const J3DTevStageInfo* info) {
    fn_800BE458(self, info);
    J3DTevStage_setTevSwapModeInfo(self, &lbl_8053BBCC);
    return self;
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" J3DTevSwapModeTable fn_800CB520(J3DMaterialFactory* factory, s32 idx, s32 no) {
    J3DMaterialInitData* initData = &factory->mpMaterialInitData[factory->mpMaterialID[idx]];

    if (initData->mTevSwapModeTableIdx[no] != 0xFFFF) {
        return J3DTevSwapModeTable(factory->mpTevSwapModeTableInfo[initData->mTevSwapModeTableIdx[no]]);
    }
    return J3DTevSwapModeTable(lbl_8053BBD0);
}

extern "C" u8 fn_800CB5BC(J3DMaterialFactory* factory, s32 idx) {
    if (factory->mpIndInitData[idx].mEnabled == 1) {
        return factory->mpIndInitData[idx].mIndTexStageNum;
    }
    return 0;
}

#pragma cplusplus on
extern "C" J3DIndTexOrder fn_800CB5E4(const J3DMaterialFactory* factory, s32 idx, s32 no) {
    J3DIndTexOrder defaultOrder;

    if (factory->mpIndInitData[idx].mEnabled == 1) {
        return J3DIndTexOrder(factory->mpIndInitData[idx].mIndTexOrderInfo[no]);
    }
    return defaultOrder;
}
#pragma cplusplus reset

extern "C" J3DIndTexMtx fn_800CB628(J3DMaterialFactory* factory, s32 idx, s32 no) {
    J3DIndTexMtx defaultMtx;

    if (factory->mpIndInitData[idx].mEnabled == 1) {
        return factory->mpIndInitData[idx].mIndTexMtxInfo[no];
    }
    return defaultMtx;
}

extern "C" J3DIndTevStage fn_800CB6F0(const J3DMaterialFactory* __restrict factory, s32 idx, s32 no) {
    J3DIndTevStage defaultStage;

    if (factory->mpIndInitData[idx].mEnabled == 1) {
        return J3DIndTevStage(factory->mpIndInitData[idx].mIndTevStageInfo[no]);
    }
    return defaultStage;
}

extern "C" J3DIndTexCoordScale fn_800CB884(const J3DMaterialFactory* __restrict factory, s32 idx, s32 no) {
    J3DIndTexCoordScale defaultScale;

    if (factory->mpIndInitData[idx].mEnabled == 1) {
        return factory->mpIndInitData[idx].mIndTexCoordScaleInfo[no];
    }
    return defaultScale;
}

#pragma cplusplus on
extern "C" J3DFogObj fn_800CB8C8(J3DMaterialFactory* factory, s32 idx) {
    J3DFogObj fog;
    J3DMaterialInitData* initData = &factory->mpMaterialInitData[factory->mpMaterialID[idx]];

    if (initData->mFogIdx != 0xFFFF) {
        J3DFog_setFogInfo(&fog, factory->mpFogInfo[initData->mFogIdx]);
    }
    return fog;
}
#pragma cplusplus reset

extern "C" J3DAlphaComp fn_800CBA08(J3DMaterialFactory* factory, s32 idx) {
    u16 materialID = factory->mpMaterialID[idx];
    J3DMaterialInitData* initData = &factory->mpMaterialInitData[materialID];

    if (initData->mAlphaCompIdx != 0xFFFF) {
        return J3DAlphaComp(factory->mpAlphaCompInfo[initData->mAlphaCompIdx]);
    }
    return J3DAlphaComp();
}

extern "C" J3DBlend fn_800CBA88(J3DMaterialFactory* factory, s32 idx) {
    u16 materialID = factory->mpMaterialID[idx];
    J3DMaterialInitData* initData = &factory->mpMaterialInitData[materialID];

    if (initData->mBlendIdx != 0xFFFF) {
        return factory->mpBlendInfo[initData->mBlendIdx];
    }
    return lbl_8053BBD4;
}

extern "C" J3DZMode fn_800CBACC(J3DMaterialFactory* factory, s32 idx) {
    u16 materialID = factory->mpMaterialID[idx];
    J3DMaterialInitData* initData = &factory->mpMaterialInitData[materialID];

    if (initData->mZModeIdx != 0xFF) {
        return J3DZMode(factory->mpZModeInfo[initData->mZModeIdx]);
    }
    return J3DZMode();
}

extern "C" u8 fn_800CBB2C(J3DMaterialFactory* factory, s32 idx) {
    u16 materialID = factory->mpMaterialID[idx];
    J3DMaterialInitData* initData = &factory->mpMaterialInitData[materialID];

    if (initData->mZCompLocIdx != 0xFF) {
        return factory->mpZCompLoc[initData->mZCompLocIdx];
    }
    return 0;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" u8 fn_800CBB64(J3DMaterialFactory* factory, s32 idx) {
    u16 materialID = factory->mpMaterialID[idx];
    J3DMaterialInitData* initData = &factory->mpMaterialInitData[materialID];

    if (initData->mDitherIdx != 0xFF) {
        return factory->mpDither[initData->mDitherIdx];
    }
    return 1;
}
extern "C" J3DNBTScale fn_800CBB9C(J3DMaterialFactory* factory, s32 idx) {
    J3DMaterialInitData* initData = &factory->mpMaterialInitData[factory->mpMaterialID[idx]];
    J3DNBTScale defaultScale = lbl_8046353C;

    if (initData->mNBTScaleIdx != 0xFFFF) {
        return factory->mpNBTScaleInfo[initData->mNBTScaleIdx];
    }
    return defaultScale;
}
#pragma cplusplus reset

#pragma cplusplus reset
void fn_800CBC44(void) {

}

s32 fn_800CBC48(void) {
    return 0x50454E4C;
}

extern u8 lbl_8049AA38[];
extern u8 lbl_8049A4D0[];
HandlerTable* fn_800CBC54(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049AA38;
        if (self != NULL) {
            self->vtable = lbl_8049A4D0;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_800CBCB0(void) {

}

void fn_800CBCB4(void) {

}

void fn_800D9FE4(J3DTevBlock16* self, u32 texNoOffset);
void fn_800CBCB8(J3DTevBlockNull* self) {
    fn_800D9FE4((J3DTevBlock16*)self, self->mTexNoOffset);
}

s32 fn_800CBCDC(void) {
    return 0x54564E4C;
}

extern u8 lbl_8049AAB4[];
extern u8 lbl_8049B930[];
HandlerTable* fn_800CBCE8(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049AAB4;
        if (self != NULL) {
            self->vtable = lbl_8049B930;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_800CBD44(void) {

}

void fn_800CBD48(void) {

}

void fn_800CBD4C(void) {

}

void fn_800CBD50(void) {

}

void fn_800CBD54(void) {

}

void fn_800CBD58(void) {

}

void fn_800CBD5C(void) {

}

void fn_800CBD60(void) {

}

void fn_800CBD64(void) {

}

void fn_800CBD68(void) {

}

s32 fn_800CBD6C(void) {
    return 0;
}

void fn_800CBD74(void) {

}

void fn_800CBD78(void) {

}

void fn_800CBD7C(void) {

}

s32 fn_800CBD80(void) {
    return 0;
}

void fn_800CBD88(void) {

}

s32 fn_800CBD8C(void) {
    return 0;
}

void fn_800CBD94(void) {

}

void fn_800CBD98(void) {

}

void fn_800CBD9C(void) {

}

void fn_800CBDA0(void) {

}

void fn_800CBDA4(void) {

}

s32 fn_800CBDA8(void) {
    return 0;
}

void fn_800CBDB0(void) {

}

s32 fn_800CBDB4(void) {
    return 0;
}

s32 fn_800CBDBC(void) {
    return 0;
}

s32 fn_800CBDC4(void) {
    return 0;
}

void fn_800CBDCC(void) {

}

void fn_800CBDD0(void) {

}

void fn_800CBDD4(void) {

}

void fn_800CBDD8(void) {

}

void fn_800CBDDC(void) {

}

void fn_800CBDE0(void) {

}

void fn_800CBDE4(void) {

}

void fn_800CBDE8(void) {

}

void fn_800CBDEC(void) {

}

s32 fn_800CBDF0(void) {
    return 0x54474E4C;
}

extern u8 lbl_8049AB90[];
extern u8 lbl_8049A5E4[];
HandlerTable* fn_800CBDFC(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049AB90;
        if (self != NULL) {
            self->vtable = lbl_8049A5E4;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

s32 fn_800CBE58(void) {
    return 0x434C4E4C;
}

extern u8 lbl_8049ABFC[];
extern u8 lbl_8049A650[];
HandlerTable* fn_800CBE64(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049ABFC;
        if (self != NULL) {
            self->vtable = lbl_8049A650;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

u8* fn_800CBEC0(u8* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return base + offset;
}

u8* fn_800CBED8(u8* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return base + offset;
}

u8* fn_800CBEF0(u8* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return base + offset;
}

struct J3DNBTScaleInfo* fn_800CBF08(const void* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return (struct J3DNBTScaleInfo*)((u8*)base + offset);
}

struct J3DZModeInfo* fn_800CBF20(const void* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return (struct J3DZModeInfo*)((u8*)base + offset);
}

struct J3DBlendInfo* fn_800CBF38(const void* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return (struct J3DBlendInfo*)((u8*)base + offset);
}

struct J3DAlphaCompInfo* fn_800CBF50(const void* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return (struct J3DAlphaCompInfo*)((u8*)base + offset);
}

struct J3DFog* fn_800CBF68(const void* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return (struct J3DFog*)((u8*)base + offset);
}

struct J3DTevSwapModeTableInfo* fn_800CBF80(const void* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return (struct J3DTevSwapModeTableInfo*)((u8*)base + offset);
}

void* fn_800CBF98(const void* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return (u8*)base + offset;
}

struct J3DTevStageInfo* fn_800CBFB0(const void* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return (struct J3DTevStageInfo*)((u8*)base + offset);
}

struct J3DTevOrderInfo* fn_800CBFC8(const void* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return (struct J3DTevOrderInfo*)((u8*)base + offset);
}

struct J3DTexMtxInfo* fn_800CBFE0(const void* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return (struct J3DTexMtxInfo*)((u8*)base + offset);
}

void* fn_800CBFF8(const void* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return (u8*)base + offset;
}

struct J3DTexCoordInfo* fn_800CC010(const void* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return (struct J3DTexCoordInfo*)((u8*)base + offset);
}

void* fn_800CC028(const void* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return (u8*)base + offset;
}

struct J3DColorChanInfo* fn_800CC040(const void* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return (struct J3DColorChanInfo*)((u8*)base + offset);
}

struct J3DIndInitData* fn_800CC058(const void* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return (struct J3DIndInitData*)((u8*)base + offset);
}

J3DMaterialInitData* fn_800CC070(const void* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return (J3DMaterialInitData*)((u8*)base + offset);
}

s32 fn_800CC088(void) {
    return 0x534D5458;
}

#pragma cplusplus on
extern "C" J3DModelData* fn_800CC094(const void* data, u32 flags) {
    const JUTDataFileHeader* header = (const JUTDataFileHeader*)data;
    if (data == 0) {
        return 0;
    }
    if (header->mMagic == 'J3D1' && header->mType == 'bmd1') {
        return 0;
    }
    if (header->mMagic == 'J3D2' && header->mType == 'bmd2') {
        J3DModelLoader_v21 loader;
        return loader.load(data, flags);
    }
    if (header->mMagic == 'J3D2' && header->mType == 'bmd3') {
        J3DModelLoader_v26 loader;
        return loader.load(data, flags);
    }
    return 0;
}
#pragma cplusplus reset

extern u8 lbl_8049ACCC[];
HandlerTable* fn_800CC1E8(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049ACCC;
        if (self != NULL) {
            self->vtable = lbl_8049ADCC;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern u8 lbl_8049AC88[];
HandlerTable* fn_800CC244(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049AC88;
        if (self != NULL) {
            self->vtable = lbl_8049ADCC;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus on
extern "C" {
void fn_800DF700(J3DModelData* self);          /* J3DModelData::clear */
J3DModelData* fn_800DF718(J3DModelData* self); /* J3DModelData::J3DModelData */
void fn_800DF844(J3DModelData* self);          /* J3DModelData::indexToPtr */
/* J3DJointTree::makeHierarchy */
void fn_800E3550(J3DJointTree* self, J3DJoint* joint, const J3DModelHierarchy** hierarchy,
                 J3DMaterialTable* materialTable, J3DShapeTable* shapeTable);
void fn_800E36AC(J3DJointTree* self); /* J3DJointTree::findImportantMtxIndex */
/* J3DShapeTable::initShapeNodes */
void fn_800E4778(J3DShapeTable* self, J3DDrawMtxData* drawMtxData, J3DVertexData* vertexData);
void fn_800E47DC(J3DShapeTable* self); /* J3DShapeTable::sortVcdVatCmd */

/* J3DModelLoader's readers of the blocks */
void fn_800CCAEC(J3DModelLoader* self, const J3DModelInfoBlock* block, u32 flags);
void fn_800CCCB0(J3DModelLoader* self, const J3DVertexBlock* block);
void fn_800CCEE8(J3DModelLoader* self, const J3DEnvelopeBlock* block);
void fn_800CCF80(J3DModelLoader* self, const J3DDrawBlock* block);
void fn_800CD038(J3DModelLoader* self, const J3DJointBlock* block);
void fn_800CD648(J3DModelLoader* self, const J3DShapeBlock* block, u32 flags);
void fn_800CD764(J3DModelLoader* __restrict const self, const J3DTextureBlock* __restrict const block);
void fn_800CDB84(J3DModelLoader* self, const J3DMaterialBlock* block, u32 flags);
void fn_800CDCD4(J3DModelLoader* self, const J3DMaterialDLBlock* block, u32 flags);
void fn_800CDE90(J3DModelLoader* self, u32 flags);
}

/* J3DModelData::makeHierarchy */
static inline void J3DModelData_makeHierarchy(J3DModelData* self, J3DJoint* joint, const J3DModelHierarchy** hierarchy) {
    fn_800E3550(&self->mJointTree, joint, hierarchy, &self->mMaterialTable, &self->mShapeTable);
    fn_800E4778(&self->mShapeTable, &self->mJointTree.mDrawMtxData, J3DModelData_getVertexData(self));
}
#pragma cplusplus reset

extern u8 lbl_8049ADCC[];
void* fn_800CC2A0(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_8049ADCC;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus on
extern "C" J3DModelData* fn_800CC2E8(J3DModelLoader* self, const void* data, u32 flags) {
    const JUTDataFileHeader* file = (const JUTDataFileHeader*)data;
    const JUTDataBlockHeader* block;
    u32 i;

    fn_80083A68(lbl_8053A8AC);
    J3DModelData* modelData = (J3DModelData*)fn_80084370(0xE4); /* sizeof(J3DModelData) */
    if (modelData != 0) {
        modelData = fn_800DF718(modelData);
    }
    self->mpModelData = modelData;
    fn_800DF700(self->mpModelData);
    self->mpModelData->mpRawData = data;
    self->mpModelData->getJointTree().mModelDataType = 0;
    self->mpMaterialTable = &self->mpModelData->mMaterialTable;

    u32 blockNum = file->mBlockNum;
    block = &file->mFirstBlock;
    for (i = 0; i < blockNum; i++) {
        switch (block->mType) {
            case 'INF1':
                fn_800CCAEC(self, (const J3DModelInfoBlock*)block, flags);
                break;
            case 'VTX1':
                fn_800CCCB0(self, (const J3DVertexBlock*)block);
                break;
            case 'EVP1':
                fn_800CCEE8(self, (const J3DEnvelopeBlock*)block);
                break;
            case 'DRW1':
                fn_800CCF80(self, (const J3DDrawBlock*)block);
                break;
            case 'JNT1':
                fn_800CD038(self, (const J3DJointBlock*)block);
                break;
            case 'MAT3':
                self->readMaterial((const J3DMaterialBlock*)block, flags);
                break;
            case 'MAT2':
                self->readMaterial_v21((const J3DMaterialBlock*)block, flags);
                break;
            case 'SHP1':
                fn_800CD648(self, (const J3DShapeBlock*)block, flags);
                break;
            case 'TEX1':
                fn_800CD764(self, (const J3DTextureBlock*)block);
                break;
        }
        block = (const JUTDataBlockHeader*)((const u8*)block + block->mSize);
    }

    const J3DModelHierarchy* hierarchy = self->mpModelData->getHierarchy();
    J3DModelData_makeHierarchy(self->mpModelData, 0, &hierarchy);
    fn_800E47DC(self->mpModelData->getShapeTable());
    fn_800E36AC(&self->mpModelData->getJointTree());
    self->setupBBoardInfo();
    if (self->mpModelData->mFlags & 0x100) {
        for (u16 j = 0; j < self->mpModelData->getShapeNum(); j++) {
            self->mpModelData->getShapeNodePointer(j)->onFlag(0x200);
        }
    }
    return self->mpModelData;
}
#pragma cplusplus reset

void fn_800CC5A4(void) {

}

void fn_800CC5A8(void) {

}

#pragma cplusplus on
extern "C" J3DMaterialTable* fn_800CC5AC(J3DModelLoader* self, const JUTDataFileHeader* file) {
    J3DMaterialTable* table = (J3DMaterialTable*)fn_80084370(sizeof(J3DMaterialTable));
    if (table != 0) {
        table = fn_800DFA04(table);
    }
    self->mpMaterialTable = table;
    fn_800DF9DC(self->mpMaterialTable);

    u32 blockNum = file->mBlockNum;
    const JUTDataBlockHeader* block = &file->mFirstBlock;
    for (u32 i = 0; i < blockNum; i++) {
        switch (block->mType) {
            case 'MAT3':
                self->readMaterialTable((const J3DMaterialBlock*)block, 0x51100000);
                break;
            case 'MAT2':
                self->readMaterialTable_v21((const J3DMaterialBlock*)block, 0x51100000);
                break;
            case 'TEX1':
                fn_800CDAC0(self, (const J3DTextureBlock*)block);
                break;
        }
        block = (const JUTDataBlockHeader*)((const u8*)block + block->mSize);
    }

    if (self->mpMaterialTable->mTexture == 0) {
        self->mpMaterialTable->mTexture = new J3DTexture(0, 0);
    }
    return self->mpMaterialTable;
}
#pragma cplusplus reset

void fn_800CC6F4(void) {

}

void fn_800CC6F8(void) {

}

#pragma cplusplus on
extern "C" J3DModelData* fn_800CC6FC(J3DModelLoader* self, const JUTDataFileHeader* file, u32 flags) {
    J3DModelData* modelData = (J3DModelData*)fn_80084370(0xE4); /* sizeof(J3DModelData) */
    if (modelData != 0) {
        modelData = fn_800DF718(modelData);
    }
    self->mpModelData = modelData;
    fn_800DF700(self->mpModelData);
    self->mpModelData->mpRawData = file;
    self->mpModelData->getJointTree().mModelDataType = 1;
    self->mpMaterialTable = &self->mpModelData->mMaterialTable;

    const JUTDataBlockHeader* block = &file->mFirstBlock;
    for (u32 i = 0; i < file->mBlockNum; i++) {
        switch (block->mType) {
            case 'INF1':
                fn_800CCAEC(self, (const J3DModelInfoBlock*)block, flags);
                break;
            case 'VTX1':
                fn_800CCCB0(self, (const J3DVertexBlock*)block);
                break;
            case 'EVP1':
                fn_800CCEE8(self, (const J3DEnvelopeBlock*)block);
                break;
            case 'DRW1':
                fn_800CCF80(self, (const J3DDrawBlock*)block);
                break;
            case 'JNT1':
                fn_800CD038(self, (const J3DJointBlock*)block);
                break;
            case 'SHP1':
                fn_800CD648(self, (const J3DShapeBlock*)block, flags);
                break;
            case 'TEX1':
                fn_800CD764(self, (const J3DTextureBlock*)block);
                break;
            case 'MDL3':
                fn_800CDCD4(self, (const J3DMaterialDLBlock*)block, flags);
                fn_800CDE90(self, flags);
                break;
            case 'MAT3': {
                u32 materialFlags = 0x50100000;
                materialFlags |= flags & 0x3000000;
                self->mpMaterialBlock = (void*)block;
                u32 materialType = flags & 0x3000;
                if (materialType == 0) {
                    self->readMaterial((const J3DMaterialBlock*)block, materialFlags);
                } else if (materialType == 0x2000) {
                    fn_800CDB84(self, (const J3DMaterialBlock*)block, materialFlags);
                }
                break;
            }
        }
        block = (const JUTDataBlockHeader*)((const u8*)block + block->mSize);
    }

    const J3DModelHierarchy* hierarchy = self->mpModelData->getHierarchy();
    J3DModelData_makeHierarchy(self->mpModelData, 0, &hierarchy);
    fn_800E47DC(self->mpModelData->getShapeTable());
    fn_800E36AC(&self->mpModelData->getJointTree());
    self->setupBBoardInfo();
    fn_800DF844(self->mpModelData);
    return self->mpModelData;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800CC9A0(J3DModelLoader* self) {
    for (u16 i = 0; i < self->mpModelData->getJointNum(); i++) {
        J3DMaterial* mesh = self->mpModelData->getJointNodePointer(i)->getMesh();
        if (mesh != NULL) {
            u16 shapeIndex = mesh->getShape()->getIndex();
            u16* indexTable = fn_800CE24C(self->mpShapeBlock, self->mpShapeBlock->mIndexTableOffset);
            J3DShapeInitData* initData = fn_800CE234(self->mpShapeBlock, self->mpShapeBlock->mShapeInitDataOffset);

            switch (initData[indexTable[shapeIndex]].mShapeMtxType) {
            case 0:
                self->mpModelData->getJointNodePointer(i)->setMtxType(0);
                break;
            case 1:
                self->mpModelData->getJointNodePointer(i)->setMtxType(1);
                self->mpModelData->mbHasBillboard = 1;
                break;
            case 2:
                self->mpModelData->getJointNodePointer(i)->setMtxType(2);
                self->mpModelData->mbHasBillboard = 1;
                break;
            case 3:
                self->mpModelData->getJointNodePointer(i)->setMtxType(0);
                break;
            }
        }
    }
}

#pragma cplusplus on
extern "C" void fn_800CCAEC(J3DModelLoader* self, const J3DModelInfoBlock* block, u32 flags) {
    J3DMtxCalcObj* mtxCalc = 0;

    self->mpModelData->mFlags = flags | block->mFlags;
    self->mpModelData->getJointTree().mFlags = self->mpModelData->mFlags;
    switch (self->mpModelData->mFlags & 0xF) {
        case 0:
            mtxCalc = new J3DMtxCalcNoAnmBasic();
            break;
        case 1:
            mtxCalc = new J3DMtxCalcNoAnmSoftimage();
            break;
        case 2:
            mtxCalc = new J3DMtxCalcNoAnmMaya();
            break;
    }
    self->mpModelData->getJointTree().mBasicMtxCalc = mtxCalc;
    J3DModelData_getVertexData(self->mpModelData)->mPacketNum = block->mPacketNum;
    J3DModelData_getVertexData(self->mpModelData)->mVtxNum = block->mVtxNum;
    self->mpModelData->getJointTree().setHierarchy(fn_800CE21C(block, block->mHierarchyOffset));
}
#pragma cplusplus reset

#pragma cplusplus reset

extern u8 lbl_8049AD94[];
extern u8 lbl_80498B20[];
HandlerTable* fn_800CCC54(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049AD94;
        if (self != NULL) {
            self->vtable = lbl_80498B20;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus on
extern "C" void fn_800CCCB0(J3DModelLoader* self, const J3DVertexBlock* block) {
    J3DVertexData* const vertexData = J3DModelData_getVertexData(self->mpModelData);

    vertexData->mVtxAttrFmtList = fn_800CE204(block, block->mVtxAttrFmtListOffset);
    vertexData->mVtxPosArray = fn_800CE1EC(block, block->mVtxPosArrayOffset);
    vertexData->mVtxNrmArray = fn_800CE1EC(block, block->mVtxNrmArrayOffset);
    vertexData->mVtxNBTArray = fn_800CE1EC(block, block->mVtxNBTArrayOffset);
    for (int i = 0; i < 2; i++) {
        vertexData->mVtxColorArray[i] = fn_800CE1EC(block, block->mVtxColorArrayOffset[i]);
    }
    for (int i = 0; i < 8; i++) {
        vertexData->mVtxTexCoordArray[i] = fn_800CE1EC(block, block->mVtxTexCoordArrayOffset[i]);
    }

    s32 nrmType = getFmtType(vertexData->mVtxAttrFmtList, 0xA); /* GX_VA_NRM */
    u32 nrmSize = nrmType == 4 ? 12 : 6;                        /* GX_F32 */

    void* nrmEnd = 0;
    if (vertexData->mVtxNBTArray != 0) {
        nrmEnd = vertexData->mVtxNBTArray;
    } else if (vertexData->mVtxColorArray[0] != 0) {
        nrmEnd = vertexData->mVtxColorArray[0];
    } else if (vertexData->mVtxTexCoordArray[0] != 0) {
        nrmEnd = vertexData->mVtxTexCoordArray[0];
    }

    if (vertexData->mVtxNrmArray == 0) {
        vertexData->mNrmNum = 0;
    } else if (nrmEnd != 0) {
        vertexData->mNrmNum = ((u32)nrmEnd - (u32)vertexData->mVtxNrmArray) / nrmSize + 1;
    } else {
        vertexData->mNrmNum = (block->mBlockSize - block->mVtxNrmArrayOffset) / nrmSize + 1;
    }

    void* colEnd = 0;
    if (vertexData->mVtxColorArray[1] != 0) {
        colEnd = vertexData->mVtxColorArray[1];
    } else if (vertexData->mVtxTexCoordArray[0] != 0) {
        colEnd = vertexData->mVtxTexCoordArray[0];
    }

    if (vertexData->mVtxColorArray[0] == 0) {
        vertexData->mColNum = 0;
    } else if (colEnd != 0) {
        vertexData->mColNum = ((u32)colEnd - (u32)vertexData->mVtxColorArray[0]) / 4 + 1;
    } else {
        vertexData->mColNum = (block->mBlockSize - block->mVtxColorArrayOffset[0]) / 4 + 1;
    }

    if (vertexData->mVtxTexCoordArray[0] == 0) {
        vertexData->mTexCoordNum = 0;
    } else {
        vertexData->mTexCoordNum = (block->mBlockSize - block->mVtxTexCoordArrayOffset[0]) / 8 + 1;
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800CCEE8(J3DModelLoader* self, const J3DEnvelopeBlock* block) {
    self->mpModelData->getJointTree().mWEvlpMtxNum = block->mWEvlpMtxNum;
    self->mpModelData->getJointTree().mWEvlpMixMtxNum = fn_800A64CC(block, block->mWEvlpMixMtxNumOffset);
    self->mpModelData->getJointTree().mWEvlpMixMtxIndex = fn_800A64FC(block, block->mWEvlpMixMtxIndexOffset);
    self->mpModelData->getJointTree().mWEvlpMixWeight = fn_800A652C(block, block->mWEvlpMixWeightOffset);
    self->mpModelData->getJointTree().mInvJointMtx = fn_800CE1D4(block, block->mInvJointMtxOffset);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800CCF80(J3DModelLoader* self, const J3DDrawBlock* block) {
    J3DDrawMtxData* drawMtxData = self->mpModelData->getDrawMtxData();
    u16 i;

    drawMtxData->mEntryNum = block->mMtxNum - self->mpModelData->getJointTree().mWEvlpMtxNum;
    drawMtxData->mDrawMtxFlag = fn_800A64CC(block, block->mDrawMtxFlagOffset);
    drawMtxData->mDrawMtxIndex = fn_800A64FC(block, block->mDrawMtxIndexOffset);
    for (i = 0; i < drawMtxData->mEntryNum; i++) {
        if (drawMtxData->mDrawMtxFlag[i] == 1) {
            break;
        }
    }
    drawMtxData->mDrawFullWgtMtxNum = i;
    self->mpModelData->getJointTree().mWEvlpImportantMtxIdx = (u16*)fn_80084478(drawMtxData->mEntryNum * sizeof(u16));
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800CD038(J3DModelLoader* self, const J3DJointBlock* block) {
    J3DJointFactory factory;
    JUTNameTab* nameTab;
    u16 i;

    fn_800CE264(&factory, block);
    self->mpModelData->getJointTree().mJointNum = block->mJointNum;
    if (block->mNameTabOffset != 0) {
        nameTab = (JUTNameTab*)fn_80084370(sizeof(JUTNameTab));
        if (nameTab != 0) {
            nameTab = fn_8008E97C(nameTab, fn_800A64E4(block, block->mNameTabOffset));
        }
        self->mpModelData->getJointTree().mJointName = nameTab;
    } else {
        self->mpModelData->getJointTree().mJointName = 0;
    }
    self->mpModelData->getJointTree().mJointNodePointer =
        (J3DJoint**)fn_80084478(self->mpModelData->getJointTree().mJointNum * sizeof(J3DJoint*));
    for (i = 0; i < self->mpModelData->getJointNum(); i++) {
        self->mpModelData->getJointTree().mJointNodePointer[i] = fn_800CE2BC(&factory, i);
    }
}
#pragma cplusplus reset

J3DMaterial* fn_800CD398(J3DMaterial* self); /* J3DMaterial::J3DMaterial */

#pragma cplusplus on
/* J3DModelLoader_v26::readMaterial */
extern "C" void fn_800CD124(J3DModelLoader* self, const J3DMaterialBlock* block, u32 flags) {
    J3DMaterialFactory factory;
    JUTNameTab* nameTab;

    fn_800C8F54(&factory, block);
    self->mpMaterialTable->mMaterialNum = block->mMaterialNum;
    self->mpMaterialTable->mUniqueMatNum = fn_800C9224(&factory);
    if (block->mpNameTable != 0) {
        nameTab = (JUTNameTab*)fn_80084370(sizeof(JUTNameTab));
        if (nameTab != 0) {
            nameTab = fn_8008E97C(nameTab, fn_800A64E4(block, (u32)block->mpNameTable));
        }
        self->mpMaterialTable->mMaterialName = nameTab;
    } else {
        self->mpMaterialTable->mMaterialName = 0;
    }
    self->mpMaterialTable->mMaterialNodePointer =
        (J3DMaterial**)fn_80084478(self->mpMaterialTable->mMaterialNum * sizeof(J3DMaterial*));
    if (flags & 0x200000) {
        u32 count = self->mpMaterialTable->mUniqueMatNum;
        self->mpMaterialTable->unk_0x10 =
            fn_800671B0(fn_800844C4(count * sizeof(J3DMaterial) + 0x10, 0x20), (void*)fn_800CD398, (void*)fn_800CA644,
                        sizeof(J3DMaterial), count);
    } else {
        self->mpMaterialTable->unk_0x10 = 0;
    }
    if (flags & 0x200000) {
        for (u16 i = 0; i < self->mpMaterialTable->mUniqueMatNum; i++) {
            fn_800C926C(&factory, &((J3DMaterial*)self->mpMaterialTable->unk_0x10)[i], 0, i, flags);
            ((J3DMaterial*)self->mpMaterialTable->unk_0x10)[i].mDiffFlag =
                (u32)&((J3DMaterial*)self->mpMaterialTable->unk_0x10)[i] >> 4;
        }
    }
    for (u16 i = 0; i < self->mpMaterialTable->mMaterialNum; i++) {
        self->mpMaterialTable->mMaterialNodePointer[i] = fn_800C926C(&factory, 0, 0, i, flags);
    }
    if (flags & 0x200000) {
        for (u16 i = 0; i < self->mpMaterialTable->mMaterialNum; i++) {
            self->mpMaterialTable->mMaterialNodePointer[i]->mDiffFlag =
                (u32)&((J3DMaterial*)self->mpMaterialTable->unk_0x10)[factory.mpMaterialID[i]] >> 4;
            self->mpMaterialTable->mMaterialNodePointer[i]->mpOrigMaterial =
                &((J3DMaterial*)self->mpMaterialTable->unk_0x10)[factory.mpMaterialID[i]];
        }
    } else {
        for (u16 i = 0; i < self->mpMaterialTable->mMaterialNum; i++) {
            self->mpMaterialTable->mMaterialNodePointer[i]->mDiffFlag =
                ((u32)self->mpMaterialTable->mMaterialNodePointer >> 4) + factory.mpMaterialID[i];
        }
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" J3DMaterial* fn_800CD398(J3DMaterial* self) {
    self->vtable = lbl_8049A4A0;
    self->mCurrentMtx[0] = 0x3CF3CF00;
    self->mCurrentMtx[1] = 0x00F3CF3C;
    fn_800BEBAC(self);
    return self;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800CD3EC(J3DModelLoader* self, const J3DMaterialBlock& block, u32 flags) {
    J3DMaterialFactory_v21 factory;
    JUTNameTab* nameTab;

    fn_800DFEFC(&factory, &block);
    self->mpMaterialTable->mMaterialNum = block.mMaterialNum;
    self->mpMaterialTable->mUniqueMatNum = fn_800E00DC(&factory);
    if (block.mpNameTable != 0) {
        nameTab = (JUTNameTab*)fn_80084370(sizeof(JUTNameTab));
        if (nameTab != 0) {
            nameTab = fn_8008E97C(nameTab, fn_800A64E4(&block, (u32)block.mpNameTable));
        }
        self->mpMaterialTable->mMaterialName = nameTab;
    } else {
        self->mpMaterialTable->mMaterialName = 0;
    }
    self->mpMaterialTable->mMaterialNodePointer =
        (J3DMaterial**)fn_80084478(self->mpMaterialTable->mMaterialNum * sizeof(J3DMaterial*));
    if (flags & 0x200000) {
        u32 count = self->mpMaterialTable->mUniqueMatNum;
        self->mpMaterialTable->unk_0x10 =
            fn_800671B0(fn_800844C4(count * sizeof(J3DMaterial) + 0x10, 0x20), (void*)fn_800CD398, (void*)fn_800CA644,
                        sizeof(J3DMaterial), count);
    } else {
        self->mpMaterialTable->unk_0x10 = 0;
    }
    if (flags & 0x200000) {
        for (u16 i = 0; i < self->mpMaterialTable->mUniqueMatNum; i++) {
            fn_800E0128(&factory, &((J3DMaterial*)self->mpMaterialTable->unk_0x10)[i], i, flags);
            ((J3DMaterial*)self->mpMaterialTable->unk_0x10)[i].mDiffFlag =
                (u32)&((J3DMaterial*)self->mpMaterialTable->unk_0x10)[i] >> 4;
        }
    }
    for (u16 i = 0; i < self->mpMaterialTable->mMaterialNum; i++) {
        self->mpMaterialTable->mMaterialNodePointer[i] = fn_800E0128(&factory, 0, i, flags);
    }
    if (flags & 0x200000) {
        for (u16 i = 0; i < self->mpMaterialTable->mMaterialNum; i++) {
            self->mpMaterialTable->mMaterialNodePointer[i]->mDiffFlag =
                (u32)&((J3DMaterial*)self->mpMaterialTable->unk_0x10)[factory.mpMaterialID[i]] >> 4;
            self->mpMaterialTable->mMaterialNodePointer[i]->mpOrigMaterial =
                &((J3DMaterial*)self->mpMaterialTable->unk_0x10)[factory.mpMaterialID[i]];
        }
    } else {
        for (u16 i = 0; i < self->mpMaterialTable->mMaterialNum; i++) {
            self->mpMaterialTable->mMaterialNodePointer[i]->mDiffFlag = 0xC0000000;
        }
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800CD648(J3DModelLoader* self, const J3DShapeBlock* block, u32 flags) {
    J3DShapeFactory factory;
    J3DShapeTable* shapeTable;
    JUTNameTab* nameTab;
    const J3DModelHierarchy* hierarchy;
    void* vtxDescList;

    self->mpShapeBlock = (J3DShapeBlock*)block;
    shapeTable = self->mpModelData->getShapeTable();
    fn_800CE43C(&factory, block);
    shapeTable->mShapeNum = block->mShapeNum;
    if (block->mNameTabOffset != 0) {
        nameTab = (JUTNameTab*)fn_80084370(sizeof(JUTNameTab));
        if (nameTab != 0) {
            nameTab = fn_8008E97C(nameTab, fn_800A64E4(block, block->mNameTabOffset));
        }
        shapeTable->mShapeName = nameTab;
    } else {
        shapeTable->mShapeName = 0;
    }
    shapeTable->mShapeNodePointer = (J3DShape**)fn_80084478(shapeTable->mShapeNum * sizeof(J3DShape*));
    fn_800CEA1C(&factory, shapeTable->mShapeNum);
    vtxDescList = 0;
    for (hierarchy = self->mpModelData->getHierarchy(); hierarchy->mType != 0; hierarchy++) {
        if (hierarchy->mType == 0x12) {
            shapeTable->mShapeNodePointer[hierarchy->mValue] = fn_800CE4EC(&factory, hierarchy->mValue, flags, vtxDescList);
            vtxDescList = J3DShapeFactory_getVtxDescList(&factory, hierarchy->mValue);
        }
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800CD764(J3DModelLoader* __restrict const self, const J3DTextureBlock* __restrict const block) {
    const u16 num = block->mTextureNum;
    ResTIMG* const res = (ResTIMG*)fn_800CE1BC(block, block->mTextureResOffset);

    if (block->mNameTabOffset != 0) {
        self->mpMaterialTable->mTextureName = J3DTextureBlock_newNameTab(block);
    } else {
        self->mpMaterialTable->mTextureName = 0;
    }
    self->mpMaterialTable->mTexture = new J3DTexture(num, res);
}

#pragma cplusplus on
extern "C" void fn_800CD828(J3DModelLoader* self, const J3DMaterialBlock* block, u32 flags) {
    J3DMaterialFactory factory;
    JUTNameTab* nameTab;
    u16 i;

    fn_800C8F54(&factory, block);
    self->mpMaterialTable->mMaterialNum = block->mMaterialNum;
    if (block->mpNameTable != 0) {
        nameTab = (JUTNameTab*)fn_80084370(sizeof(JUTNameTab));
        if (nameTab != 0) {
            nameTab = fn_8008E97C(nameTab, fn_800A64E4(block, (u32)block->mpNameTable));
        }
        self->mpMaterialTable->mMaterialName = nameTab;
    } else {
        self->mpMaterialTable->mMaterialName = 0;
    }
    self->mpMaterialTable->mMaterialNodePointer =
        (J3DMaterial**)fn_80084478(self->mpMaterialTable->mMaterialNum * sizeof(J3DMaterial*));
    for (i = 0; i < self->mpMaterialTable->mMaterialNum; i++) {
        self->mpMaterialTable->mMaterialNodePointer[i] = fn_800C926C(&factory, 0, 0, i, flags);
    }
    for (i = 0; i < self->mpMaterialTable->mMaterialNum; i++) {
        self->mpMaterialTable->mMaterialNodePointer[i]->mDiffFlag =
            (u32)self->mpMaterialTable->mMaterialNodePointer + factory.mpMaterialID[i];
    }
}
#pragma cplusplus reset
extern "C" void fn_800CD974(J3DModelLoader* self, const J3DMaterialBlock* block, u32 flags) {
    J3DMaterialFactory_v21 factory;

    fn_800DFEFC(&factory, block);
    self->mpMaterialTable->mMaterialNum = block->mMaterialNum;
    if (block->mpNameTable != 0) {
        self->mpMaterialTable->mMaterialName = J3DMaterialBlock_newNameTab(block);
    } else {
        self->mpMaterialTable->mMaterialName = 0;
    }
    self->mpMaterialTable->mMaterialNodePointer =
        (J3DMaterial**)fn_80084478(self->mpMaterialTable->mMaterialNum * sizeof(J3DMaterial*));
    for (u16 i = 0; i < self->mpMaterialTable->mMaterialNum; i++) {
        self->mpMaterialTable->mMaterialNodePointer[i] = fn_800E0128(&factory, 0, i, flags);
    }
    for (u16 i = 0; i < self->mpMaterialTable->mMaterialNum; i++) {
        self->mpMaterialTable->mMaterialNodePointer[i]->mDiffFlag =
            ((u32)self->mpMaterialTable->mMaterialNodePointer >> 4) + factory.mpMaterialID[i];
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800CDB84(J3DModelLoader* self, const J3DMaterialBlock* block, u32 flags) {
    J3DMaterialFactory factory;
    u16 i;

    fn_800C8F54(&factory, block);
    self->mpMaterialTable->mMaterialNum = block->mMaterialNum;
    self->mpMaterialTable->mUniqueMatNum = fn_800C9224(&factory);
    if (block->mpNameTable != 0) {
        self->mpMaterialTable->mMaterialName = J3DMaterialBlock_newNameTab(block);
    } else {
        self->mpMaterialTable->mMaterialName = 0;
    }
    self->mpMaterialTable->mMaterialNodePointer =
        (J3DMaterial**)fn_80084478(self->mpMaterialTable->mMaterialNum * sizeof(J3DMaterial*));
    self->mpMaterialTable->unk_0x10 = 0;
    for (i = 0; i < self->mpMaterialTable->mMaterialNum; i++) {
        self->mpMaterialTable->mMaterialNodePointer[i] = fn_800C926C(&factory, 0, 2, i, flags);
        self->mpMaterialTable->mMaterialNodePointer[i]->mDiffFlag =
            ((u32)self->mpMaterialTable->mMaterialNodePointer >> 4) + J3DMaterialFactory_getMaterialID(&factory, i);
    }
}

#pragma cplusplus on
extern "C" void fn_800CDCD4(J3DModelLoader* self, const J3DMaterialDLBlock* block, u32 flags) {
    J3DMaterialFactory factory;

    fn_800C919C(&factory, block);
    if (self->mpMaterialTable->mMaterialNum == 0) {
        self->mpMaterialTable->unk_0x1C = 1;
        self->mpMaterialTable->mMaterialNum = block->mMaterialNum;
        self->mpMaterialTable->mUniqueMatNum = block->mMaterialNum;
        if (block->mNameTabOffset != 0) {
            self->mpMaterialTable->mMaterialName = J3DMaterialDLBlock_newNameTab(block);
        } else {
            self->mpMaterialTable->mMaterialName = 0;
        }
        self->mpMaterialTable->mMaterialNodePointer =
            (J3DMaterial**)fn_80084478(self->mpMaterialTable->mMaterialNum * sizeof(J3DMaterial*));
        self->mpMaterialTable->unk_0x10 = 0;
        for (u16 i = 0; i < self->mpMaterialTable->mMaterialNum; i++) {
            self->mpMaterialTable->mMaterialNodePointer[i] = fn_800C926C(&factory, 0, 1, i, flags);
        }
        for (u16 i = 0; i < self->mpMaterialTable->mMaterialNum; i++) {
            self->mpMaterialTable->mMaterialNodePointer[i]->mDiffFlag = 0xC0000000;
        }
    } else {
        for (u16 i = 0; i < self->mpMaterialTable->mMaterialNum; i++) {
            self->mpMaterialTable->mMaterialNodePointer[i] =
                fn_800C926C(&factory, self->mpMaterialTable->mMaterialNodePointer[i], 1, i, flags);
        }
    }
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset
void fn_800CDE90(J3DModelLoader* self, u32 flags) {
    J3DMaterialFactory factory;
    u16 i;

    if (flags & 0x2000) {
        fn_800C8F54(&factory, self->mpMaterialBlock);
        for (i = 0; i < self->mpMaterialTable->mMaterialNum; i++) {
            fn_800CA68C(&factory, self->mpMaterialTable->mMaterialNodePointer[i], i);
        }
    }
}

s32 fn_800CDF0C(void) {
    return 0;
}

s32 fn_800CDF14(void) {
    return 0;
}

J3DTexture* fn_800CDF1C(J3DTexture* self, s16 flag) {
    if (self != NULL) {
        self->vtable = lbl_8049ADC0;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern u8 lbl_8049AD10[]; /* JSURandomInputStream's vtable */
JSUIosBase* fn_800CDF64(JSUIosBase* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtbl = lbl_8049AD10;
        if (self != NULL) {
            self->vtbl = lbl_8049AD94;
            if (self != NULL) {
                self->vtbl = lbl_80498B20;
            }
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_800CDFD0(J3DMtxCalc* self, struct Vec* scale, const Mtx mtx) {
    fn_800C8650(scale, mtx);
}

void fn_800CDFF8(J3DMtxCalc* self) {
    fn_800C8968(&lbl_8053A9EC->mTransformInfo);
}

extern u8 lbl_8049AD3C[]; /* JSURandomInputStream's vtable */
JSUIosBase* fn_800CE020(JSUIosBase* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtbl = lbl_8049AD3C;
        if (self != NULL) {
            self->vtbl = lbl_8049AD94;
            if (self != NULL) {
                self->vtbl = lbl_80498B20;
            }
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus on
extern "C" void fn_800CE08C(J3DMtxCalc* self, const Vec* __restrict scale, const Mtx mtx) {
    lbl_80536E24 = *scale;
    fn_800468C4(mtx, lbl_80536DF4);
}

extern "C" void fn_800CE0D8(J3DMtxCalc* self) {
    fn_800C8800(&lbl_8053A9EC->mTransformInfo);
}

extern u8 lbl_8049AD68[]; /* vtable */
extern "C" JSUIosBase* fn_800CE100(JSUIosBase* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtbl = lbl_8049AD68;
        if (self != NULL) {
            self->vtbl = lbl_8049AD94;
            if (self != NULL) {
                self->vtbl = lbl_80498B20;
            }
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern "C" void fn_800CE16C(J3DMtxCalc* self, struct Vec* scale, const Mtx mtx) {
    fn_800C85B8(scale, mtx);
}

extern "C" void fn_800C86E8(const J3DTransformInfo* info);
extern "C" void fn_800CE194(J3DMtxCalc* self) {
    fn_800C86E8(&lbl_8053A9EC->mTransformInfo);
}

/* JSUConvertOffsetToPtr instances */
extern "C" void* fn_800CE1BC(const void* base, u32 offset) {
    if (offset == 0) {
        return 0;
    }
    return (u8*)base + offset;
}

extern "C" Mtx* fn_800CE1D4(const void* base, u32 offset) {
    if (offset == 0) {
        return 0;
    }
    return (Mtx*)((u8*)base + offset);
}

extern "C" void* fn_800CE1EC(const void* base, u32 offset) {
    if (offset == 0) {
        return 0;
    }
    return (u8*)base + offset;
}

extern "C" GXVtxAttrFmtList* fn_800CE204(const void* base, u32 offset) {
    if (offset == 0) {
        return 0;
    }
    return (GXVtxAttrFmtList*)((u8*)base + offset);
}

extern "C" J3DModelHierarchy* fn_800CE21C(const void* base, u32 offset) {
    if (offset == 0) {
        return 0;
    }
    return (J3DModelHierarchy*)((u8*)base + offset);
}

extern "C" J3DShapeInitData* fn_800CE234(const void* base, u32 offset) {
    if (offset == 0) {
        return 0;
    }
    return (J3DShapeInitData*)((u8*)base + offset);
}

extern "C" u16* fn_800CE24C(const void* base, u32 offset) {
    if (offset == 0) {
        return 0;
    }
    return (u16*)((u8*)base + offset);
}

extern "C" J3DJointFactory* fn_800CE264(J3DJointFactory* self, const J3DJointBlock* block) {
    self->mJointInitData = (struct J3DJointInitData*)fn_800CE424(block, block->mJointInitDataOffset);
    self->mIndexTable = fn_800CE24C(block, block->mIndexTableOffset);
    return self;
}

#pragma cplusplus on
extern "C" J3DJoint* fn_800CE2BC(J3DJointFactory* self, s32 idx) {
    J3DJoint* joint = (J3DJoint*)fn_80084370(sizeof(J3DJoint));
    if (joint != 0) {
        joint = fn_800C8B14(joint);
    }

    joint->mJntNo = idx;
    joint->mKind = self->getKind(idx);
    joint->mScaleCompensate = self->getScaleCompensate(idx);
    J3DTransformInfo_copy(joint->mTransformInfo, self->getTransformInfo(idx));
    joint->mBoundingSphereRadius = self->getRadius(idx);
    joint->mMin = self->getMin(idx);
    joint->mMax = self->getMax(idx);
    joint->mMtxCalc = 0;

    if (joint->mScaleCompensate == 0xFF) {
        joint->mScaleCompensate = 0;
    }

    return joint;
}
#pragma cplusplus reset

extern u8 lbl_8049AD68[];
void* fn_800CE424(const void* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return (u8*)base + offset;
}

extern "C" J3DShapeFactory* fn_800CE43C(J3DShapeFactory* self, const J3DShapeBlock* block) {
    self->mpShapeInitData = fn_800CE234(block, block->mShapeInitDataOffset);
    self->mpIndexTable = fn_800CE24C(block, block->mIndexTableOffset);
    self->mpVtxDescList = fn_800CECB4(block, block->mVtxDescListOffset);
    self->mpMtxTable = fn_800CE24C(block, block->mMtxTableOffset);
    self->mpDisplayListData = fn_800CEC9C(block, block->mDisplayListDataOffset);
    self->mpMtxInitData = (J3DShapeMtxInitData*)fn_800CEC84(block, block->mMtxInitDataOffset);
    self->mpDrawInitData = fn_800CEC6C(block, block->mDrawInitDataOffset);
    self->mpVcdVatCmdBuffer = 0;
    return self;
}

extern "C" void fn_800BCD7C(J3DShape* self); /* J3DShape::initialize */
extern "C" J3DShapeMtx* fn_800CE6A0(const J3DShapeFactory* self, u32 flags, s32 shapeNo, s32 mtxGroupNo); /* J3DShapeFactory::newShapeMtx */
extern "C" J3DShapeDraw* fn_800CE990(const J3DShapeFactory* self, s32 shapeNo, s32 mtxGroupNo); /* J3DShapeFactory::newShapeDraw */
extern "C" J3DShape* fn_800CE4EC(J3DShapeFactory* self, s32 shapeNo, u32 flags, void* vtxDescList) {
    J3DShape* shape = new J3DShape;

    shape->mMtxGroupNum = self->getMtxGroupNum(shapeNo);
    shape->mRadius = self->getRadius(shapeNo);
    shape->mVtxDesc = self->getVtxDescList(shapeNo);
    shape->mShapeMtx = (J3DShapeMtx**)fn_80084478(shape->mMtxGroupNum * sizeof(J3DShapeMtx*));
    shape->mShapeDraw = (J3DShapeDraw**)fn_80084478(shape->mMtxGroupNum * sizeof(J3DShapeDraw*));
    shape->mMin = self->getMin(shapeNo);
    shape->mMax = self->getMax(shapeNo);
    shape->mVcdVatCmd = self->mpVcdVatCmdBuffer + shapeNo * 0xC0;

    for (s32 i = 0; i < shape->mMtxGroupNum; i++) {
        shape->mShapeMtx[i] = fn_800CE6A0(self, flags, shapeNo, i);
        shape->mShapeDraw[i] = fn_800CE990(self, shapeNo, i);
    }

    shape->mIndex = shapeNo;
    return shape;
}

#pragma cplusplus on
extern "C" J3DShapeMtx* fn_800CE6A0(const J3DShapeFactory* self, u32 flags, s32 shapeNo, s32 mtxGroupNo) {
    J3DShapeMtx* shapeMtx = 0;
    const J3DShapeInitData& initData = self->mpShapeInitData[self->mpIndexTable[shapeNo]];
    const J3DShapeMtxInitData& mtxInitData = (&self->mpMtxInitData[initData.mMtxInitDataIndex])[mtxGroupNo];

    switch (flags & 0x10) {
        case 0x10:
            switch (initData.mShapeMtxType) {
                case 0:
                    shapeMtx = new J3DShapeMtxConcatView(mtxInitData.mUseMtxIndex);
                    break;
                case 1:
                    shapeMtx = new J3DShapeMtxBBoardConcatView(mtxInitData.mUseMtxIndex);
                    break;
                case 2:
                    shapeMtx = new J3DShapeMtxYBBoardConcatView(mtxInitData.mUseMtxIndex);
                    break;
                case 3:
                    shapeMtx = new J3DShapeMtxMultiConcatView(mtxInitData.mUseMtxIndex, mtxInitData.mUseMtxNum,
                                                              &self->mpMtxTable[mtxInitData.mFirstUseMtxIndex]);
                    break;
            }
            break;
        case 0:
        default:
            switch (initData.mShapeMtxType) {
                case 0:
                case 1:
                case 2:
                    shapeMtx = new J3DShapeMtx(mtxInitData.mUseMtxIndex);
                    break;
                case 3:
                    shapeMtx = new J3DShapeMtxMulti(mtxInitData.mUseMtxIndex, mtxInitData.mUseMtxNum,
                                                    &self->mpMtxTable[mtxInitData.mFirstUseMtxIndex]);
                    break;
            }
            break;
    }
    return shapeMtx;
}
#pragma cplusplus reset

extern "C" J3DShapeMtx* fn_800CE8EC(J3DShapeMtx* self, s16 flag) {
    if (self != NULL) {
        self->vtable = lbl_8049BD4C;
        if (self != NULL) {
            self->vtable = lbl_8049BD74;
        }
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern u8 lbl_8049BD74[];
extern "C" void* fn_800CE948(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_8049BD74;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern "C" J3DShapeDraw* fn_800CE990(const J3DShapeFactory* self, s32 shapeNo, s32 mtxGroupNo) {
    const J3DShapeInitData& initData = self->mpShapeInitData[self->mpIndexTable[shapeNo]];
    const J3DShapeDrawInitData* drawInitData = &self->mpDrawInitData[initData.mDrawInitDataIndex] + mtxGroupNo;
    J3DShapeDraw* shapeDraw = (J3DShapeDraw*)fn_80084370(sizeof(J3DShapeDraw));

    if (shapeDraw != 0) {
        shapeDraw = fn_800E3950(shapeDraw, &self->mpDisplayListData[drawInitData->mDisplayListIndex],
                                drawInitData->mDisplayListSize);
    }
    return shapeDraw;
}

#pragma cplusplus on
extern "C" void* fn_800844C4(u32 size, s32 alignment); /* operator new[] */
extern "C" void fn_800CEA1C(J3DShapeFactory* self, u32 count) {
    self->mpVcdVatCmdBuffer = (u8*)fn_800844C4(count * 0xC0, 0x20);
    for (u32 i = 0; i < (count * 0xC0) / 4; i++) {
        ((u32*)self->mpVcdVatCmdBuffer)[i] = 0;
    }
}
#pragma cplusplus reset

extern "C" s32 fn_800CEB28(J3DShapeFactory* self, s32 shapeNo, u32 flags) {
    s32 size = 0;
    u32 mtxGroupNum = self->mpShapeInitData[self->mpIndexTable[shapeNo]].mMtxGroupNum;
    u32 i;

    size += 0x68; /* sizeof(J3DShape) */
    size += mtxGroupNum * 4;
    size += mtxGroupNum * 4;
    for (i = 0; i < mtxGroupNum; i++) {
        size += fn_800CEBC4(self, flags, shapeNo, i);
        size += sizeof(J3DShapeDraw);
    }
    return size;
}

#pragma cplusplus on
extern "C" s32 fn_800CEBC4(const J3DShapeFactory* self, u32 flags, s32 shapeNo, s32 mtxGroupNo);
extern "C" s32 fn_800CEBB4(J3DShapeFactory* self, u32 count) {
    return (count * 0xC0 + 0x1F) & ~0x1F;
}

#pragma cplusplus on
extern "C" s32 fn_800CEBC4(const J3DShapeFactory* self, u32 flags, s32 shapeNo, s32 mtxGroupNo) {
    s32 size = 0;
    const J3DShapeInitData& initData = self->mpShapeInitData[self->mpIndexTable[shapeNo]];

    switch (flags & 0x10) {
        case 0x10:
            switch (initData.mShapeMtxType) {
                case 0:
                    size = 8;
                    break;
                case 1:
                    size = 8;
                    break;
                case 2:
                    size = 8;
                    break;
                case 3:
                    size = 0x10;
                    break;
            }
            break;
        case 0:
        default:
            switch (initData.mShapeMtxType) {
                case 0:
                case 1:
                case 2:
                    size = 8;
                    break;
                case 3:
                    size = 0x10;
                    break;
            }
            break;
    }
    return size;
}

extern "C" J3DShapeDrawInitData* fn_800CEC6C(const void* base, u32 offset) {
    if (offset == 0) {
        return 0;
    }
    return (J3DShapeDrawInitData*)((u8*)base + offset);
}

extern "C" u8 lbl_8049BD74[];
extern "C" void* fn_800CEC84(const void* base, u32 offset) {
    if (offset == 0) {
        return 0;
    }
    return (u8*)base + offset;
}

extern "C" u8 lbl_8049BD74[];
extern "C" u8* fn_800CEC9C(const void* base, u32 offset) {
    if (offset == 0) {
        return 0;
    }
    return (u8*)base + offset;
}

extern "C" void* fn_800CECB4(const void* base, u32 offset) {
    if (offset == 0) {
        return 0;
    }
    return (u8*)base + offset;
}


extern "C" void fn_800CF2B0(J3DAnmFullLoader* self) {
    self->vtable = lbl_8049AE38;
    self->vtable = lbl_8049AE24;
}

extern "C" J3DAnmFullLoader* fn_800CF2CC(J3DAnmFullLoader* self, s16 flag) {
    if (self != NULL) {
        self->vtable = lbl_8049AE38;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern "C" J3DAnmFullLoader* fn_800CF314(J3DAnmFullLoader* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049AE24;
        if (self != NULL) {
            self->vtable = lbl_8049AE38;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern "C" void fn_800CF370(J3DAnmKeyLoader* self) {
    self->vtable = lbl_8049AE38;
    self->vtable = lbl_8049AE10;
}

extern "C" HandlerTable* fn_800CF38C(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049AE10;
        if (self != NULL) {
            self->vtable = lbl_8049AE38;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern "C" void* fn_800CF3E8(J3DAnmFullLoader* self, const JUTDataFileHeader* file) {
    u32 blockNum = file->mBlockNum;
    const JUTDataBlockHeader* block = &file->mFirstBlock;
    u32 i;

    for (i = 0; i < blockNum; i++) {
        switch (block->mType) {
        case 'ANF1':
            fn_800CF650(self, (const J3DAnmTransformFullData*)block);
            break;
        case 'PAF1':
            fn_800CF70C(self, (const J3DAnmColorFullData*)block);
            break;
        case 'TPT1':
            fn_800CF800(self, (const J3DAnmTexPatternFullData*)block);
            break;
        case 'CLF1':
            fn_800CF970(self, (const J3DAnmClusterFullData*)block);
            break;
        case 'VAF1':
            fn_800CF8CC(self, (const J3DAnmVisibilityFullData*)block);
            break;
        case 'VCF1':
            fn_800CFA04(self, (const J3DAnmVtxColorData*)block);
            break;
        }
        block = (const JUTDataBlockHeader*)((const u8*)block + block->mSize);
    }
    return self->mAnm;
}

extern "C" void fn_800CF510(J3DAnmFullLoader* self, J3DAnmBase* anm, const JUTDataFileHeader* file) {
    u32 blockNum = file->mBlockNum;
    const JUTDataBlockHeader* block = &file->mFirstBlock;
    u32 i;

    for (i = 0; i < blockNum; i++) {
        switch (block->mType) {
            case 'ANF1':
                fn_800CF678(self, (J3DAnmTransformFull*)anm, (const J3DAnmTransformFullData*)block);
                break;
            case 'PAF1':
                fn_800CF734(self, (J3DAnmColorFull*)anm, (const J3DAnmColorFullData*)block);
                break;
            case 'TPT1':
                fn_800CF828(self, (J3DAnmTexPatternFull*)anm, (const J3DAnmTexPatternFullData*)block);
                break;
            case 'CLF1':
                fn_800CF998(self, (J3DAnmClusterFull*)anm, (const J3DAnmClusterFullData*)block);
                break;
            case 'VAF1':
                fn_800CF8F4(self, (J3DAnmVisibilityFull*)anm, (const J3DAnmVisibilityFullData*)block);
                break;
            case 'VCF1':
                fn_800CFA2C(self, (J3DAnmVtxColorFull*)anm, (const J3DAnmVtxColorData*)block);
                break;
        }
        block = (const JUTDataBlockHeader*)((const u8*)block + block->mSize);
    }
}

extern "C" void fn_800CF650(J3DAnmFullLoader* self, const J3DAnmTransformFullData* data) {
    fn_800CF678(self, (J3DAnmTransformFull*)self->mAnm, data);
}

#pragma cplusplus reset
extern "C" void fn_800CF678(void* self, J3DAnmTransformFull* __restrict anm, const J3DAnmTransformFullData* __restrict data) {
    anm->base.unk_0x1E = data->mTrackNum;
    anm->base.base.mFrameMax = data->mFrameMax;
    anm->base.base.mAttribute = data->mAttribute;
    anm->base.base.mFrame = 0.0f;
    anm->mAnmTable = fn_800A646C(data, data->mTableOffset);
    anm->base.mScaleData = fn_800A652C(data, data->mScaleOffset);
    anm->base.mRotData = fn_800A6514(data, data->mRotOffset);
    anm->base.mTransData = fn_800A652C(data, data->mTransOffset);
}

extern "C" void fn_800CF70C(J3DAnmFullLoader* self, const J3DAnmColorFullData* data) {
    fn_800CF734(self, (J3DAnmColorFull*)self->mAnm, data);
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800CF734(void* self, J3DAnmColorFull* __restrict anm, const J3DAnmColorFullData* __restrict data) {
    anm->base.mFrameMax = data->mFrameMax;
    anm->base.mAttribute = data->mAttribute;
    anm->base.mFrame = 0.0f;
    anm->mUpdateMaterialNum = data->mUpdateMaterialNum;
    anm->mAnmTable = fn_800A6454(data, data->mTableOffset);
    anm->mColorR = fn_800A64CC(data, data->mROffset);
    anm->mColorG = fn_800A64CC(data, data->mGOffset);
    anm->mColorB = fn_800A64CC(data, data->mBOffset);
    anm->mColorA = fn_800A64CC(data, data->mAOffset);
    anm->mUpdateMaterialID = fn_800A64FC(data, data->mUpdateMaterialIDOffset);
    fn_8008E9B8(&anm->mUpdateMaterialName, fn_800A64E4(data, data->mNameTabOffset));
}

extern "C" void fn_800CF800(J3DAnmFullLoader* self, const J3DAnmTexPatternFullData* data) {
    fn_800CF828(self, (J3DAnmTexPatternFull*)self->mAnm, data);
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800CF828(void* self, J3DAnmTexPatternFull* __restrict anm, const J3DAnmTexPatternFullData* __restrict data) {
    anm->base.mFrameMax = data->mFrameMax;
    anm->base.mAttribute = data->mAttribute;
    anm->base.mFrame = 0.0f;
    anm->unk_0x16 = data->unk_0x0C;
    anm->mUpdateMaterialNum = data->mUpdateMaterialNum;
    anm->mAnmTable = fn_800A643C(data, data->mTableOffset);
    anm->mTextureIndex = fn_800A64FC(data, data->mValuesOffset);
    anm->mUpdateMaterialID = fn_800A64FC(data, data->mUpdateMaterialIDOffset);
    fn_8008E9B8(&anm->mUpdateMaterialName, fn_800A64E4(data, data->mNameTabOffset));
}

extern "C" void fn_800CF8CC(J3DAnmFullLoader* self, const J3DAnmVisibilityFullData* data) {
    fn_800CF8F4(self, (J3DAnmVisibilityFull*)self->mAnm, data);
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800CF8F4(void* self, J3DAnmVisibilityFull* __restrict anm, const J3DAnmVisibilityFullData* __restrict data) {
    anm->base.mFrameMax = data->mFrameMax;
    anm->base.mAttribute = data->mAttribute;
    anm->base.mFrame = 0.0f;
    anm->unk_0x0C = data->unk_0x0C;
    anm->unk_0x0E = data->unk_0x0E;
    anm->mAnmTable = fn_800A63F4(data, data->mTableOffset);
    anm->mValues = fn_800A64CC(data, data->mValuesOffset);
}

extern "C" void fn_800CF970(J3DAnmFullLoader* self, const J3DAnmClusterFullData* data) {
    fn_800CF998(self, (J3DAnmClusterFull*)self->mAnm, data);
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800CF998(void* self, J3DAnmClusterFull* anm, const J3DAnmClusterFullData* __restrict data) {
    anm->base.mFrameMax = data->mFrameMax;
    anm->base.mAttribute = data->mAttribute;
    anm->base.mFrame = 0.0f;
    anm->mAnmTable = fn_800D06D0(data, data->mTableOffset);
    anm->mWeight = fn_800A652C(data, data->mWeightOffset);
}

extern "C" void fn_800CFA04(J3DAnmFullLoader* self, const J3DAnmVtxColorData* data) {
    fn_800CFA2C(self, (J3DAnmVtxColorFull*)self->mAnm, data);
}

#pragma cplusplus on
extern "C" void fn_800CFA2C(void* self, J3DAnmVtxColorFull* __restrict anm, const J3DAnmVtxColorData* __restrict data) {
    anm->base.base.mFrameMax = data->mFrameMax;
    anm->base.base.mAttribute = data->mAttribute;
    anm->base.base.mFrame = 0.0f;
    anm->base.mAnmTableNum[0] = data->mAnmTableNum[0];
    anm->base.mAnmTableNum[1] = data->mAnmTableNum[1];
    anm->mAnmTable[0] = fn_800A6454(data, data->mTableOffsets[0]);
    anm->mAnmTable[1] = fn_800A6454(data, data->mTableOffsets[1]);
    anm->base.mVtxColorIndexData[0] = fn_800A6484(data, data->mVtxColorIndexDataOffsets[0]);
    anm->base.mVtxColorIndexData[1] = fn_800A6484(data, data->mVtxColorIndexDataOffsets[1]);
    u16* indices0 = fn_800A64FC(data, data->mVtxColorIndexPointerOffsets[0]);
    u16* indices1 = fn_800A64FC(data, data->mVtxColorIndexPointerOffsets[1]);
    for (s32 i = 0; i < anm->base.mAnmTableNum[0]; i++) {
        anm->base.mVtxColorIndexData[0][i].mpData = indices0 + (u32)anm->base.mVtxColorIndexData[0][i].mpData;
    }
    for (s32 i = 0; i < anm->base.mAnmTableNum[1]; i++) {
        anm->base.mVtxColorIndexData[1][i].mpData = indices1 + (u32)anm->base.mVtxColorIndexData[1][i].mpData;
    }
    anm->mColorR = fn_800A64CC(data, data->mROffset);
    anm->mColorG = fn_800A64CC(data, data->mGOffset);
    anm->mColorB = fn_800A64CC(data, data->mBOffset);
    anm->mColorA = fn_800A64CC(data, data->mAOffset);
}

extern "C" void* fn_800CFB9C(J3DAnmKeyLoader* self, const JUTDataFileHeader* file) {
    u32 blockNum = file->mBlockNum;
    const JUTDataBlockHeader* block = &file->mFirstBlock;
    u32 i;

    for (i = 0; i < blockNum; i++) {
        switch (block->mType) {
            case 'ANK1':
                fn_800CFE04((J3DAnmTransformKeyLoader*)self, (const J3DAnmTransformKeyData*)block);
                break;
            case 'PAK1':
                fn_800D00C8((J3DAnmColorKeyLoader*)self, (const J3DAnmColorKeyData*)block);
                break;
            case 'CLK1':
                fn_800D01DC((J3DAnmClusterKeyLoader*)self, (const J3DAnmClusterKeyData*)block);
                break;
            case 'TTK1':
                fn_800CFEC8((J3DAnmTextureSRTKeyLoader*)self, (const J3DAnmTextureSRTKeyData*)block);
                break;
            case 'TRK1':
                fn_800D0270((J3DAnmTevRegKeyLoader*)self, (const J3DAnmTevRegKeyData*)block);
                break;
            case 'VCK1':
                fn_800D0424((J3DAnmVtxColorKeyLoader*)self, (const J3DAnmVtxColorData*)block);
                break;
        }
        block = (const JUTDataBlockHeader*)((const u8*)block + block->mSize);
    }
    return self->mAnm;
}

extern "C" void fn_800CFCC4(J3DAnmKeyLoader* self, J3DAnmBase* anm, const JUTDataFileHeader* file) {
    u32 blockNum = file->mBlockNum;
    const JUTDataBlockHeader* block = &file->mFirstBlock;
    u32 i;

    for (i = 0; i < blockNum; i++) {
        switch (block->mType) {
        case 'ANK1':
            fn_800CFE2C(self, (J3DAnmTransformKey*)anm, (const J3DAnmTransformKeyData*)block);
            break;
        case 'PAK1':
            fn_800D00F0(self, (J3DAnmColorKey*)anm, (const J3DAnmColorKeyData*)block);
            break;
        case 'CLK1':
            fn_800D0204(self, (J3DAnmClusterKey*)anm, (const J3DAnmClusterKeyData*)block);
            break;
        case 'TTK1':
            fn_800CFEF0(self, (J3DAnmTextureSRTKey*)anm, (const J3DAnmTextureSRTKeyData*)block);
            break;
        case 'TRK1':
            fn_800D0298((J3DAnmTevRegKeyLoader*)self, (J3DAnmTevRegKey*)anm, (const J3DAnmTevRegKeyData*)block);
            break;
        case 'VCK1':
            fn_800D044C((J3DAnmVtxColorKeyLoader*)self, (J3DAnmVtxColorKey*)anm, (const J3DAnmVtxColorData*)block);
            break;
        }
        block = (const JUTDataBlockHeader*)((const u8*)block + block->mSize);
    }
}

extern "C" void fn_800CFE04(J3DAnmTransformKeyLoader* self, const J3DAnmTransformKeyData* data) {
    fn_800CFE2C(self, self->mAnm, data);
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800CFE2C(void* self, J3DAnmTransformKey* __restrict anm, const J3DAnmTransformKeyData* __restrict data) {
    anm->base.unk_0x1E = data->mTrackNum;
    anm->base.base.mFrameMax = data->mFrameMax;
    anm->base.base.mAttribute = data->mAttribute;
    anm->mDecShift = data->mDecShift;
    anm->base.base.mFrame = 0.0f;
    anm->mAnmTable = fn_800A6544(data, data->mTableOffset);
    anm->base.mScaleData = fn_800A652C(data, data->mScaleOffset);
    anm->base.mRotData = fn_800A6514(data, data->mRotOffset);
    anm->base.mTransData = fn_800A652C(data, data->mTransOffset);
}

extern "C" void fn_800CFEC8(J3DAnmTextureSRTKeyLoader* self, const J3DAnmTextureSRTKeyData* data) {
    fn_800CFEF0(self, self->mAnm, data);
}

extern "C" void fn_800CFEF0(void* self, J3DAnmTextureSRTKey* __restrict anm, const J3DAnmTextureSRTKeyData* __restrict data) {
    anm->mTrackNum = data->mTrackNum;
    anm->mFrameMax = data->mFrameMax;
    anm->mAttribute = data->mAttribute;
    anm->mDecShift = data->mDecShift;
    anm->mFrame = 0.0f;
    anm->mTrackNum = data->mTrackNum;
    anm->mScaleNum = data->mScaleNum;
    anm->mRotNum = data->mRotNum;
    anm->mTransNum = data->mTransNum;
    anm->mAnmTable = fn_800A6544(data, data->mTableOffset);
    anm->mUpdateMaterialID = fn_800A64FC(data, data->mUpdateMaterialIDOffset);
    fn_8008E9B8(&anm->mUpdateMaterialName, fn_800A64E4(data, data->mNameTabOffset));
    anm->mUpdateTexMtxID = fn_800A64CC(data, data->mUpdateTexMtxIDOffset);
    anm->mSRTCenter = fn_800A64B4(data, data->mSRTCenterOffset);
    anm->mScaleData = fn_800A652C(data, data->mScaleOffset);
    anm->mRotData = fn_800A6514(data, data->mRotOffset);
    anm->mTransData = fn_800A652C(data, data->mTransOffset);
    if (data->mPostNameTabOffset != 0) {
        fn_8008E9B8(&anm->mPostUpdateMaterialName, fn_800A64E4(data, data->mPostNameTabOffset));
    }
    anm->mPostTrackNum = data->mPostTrackNum;
    anm->mPostScaleNum = data->mPostScaleNum;
    anm->mPostRotNum = data->mPostRotNum;
    anm->mPostTransNum = data->mPostTransNum;
    anm->mPostAnmTable = fn_800A6544(data, data->mPostTableOffset);
    anm->mPostUpdateMaterialID = fn_800A64FC(data, data->mPostUpdateMaterialIDOffset);
    anm->mPostUpdateTexMtxID = fn_800A64CC(data, data->mPostUpdateTexMtxIDOffset);
    anm->mPostSRTCenter = fn_800A64B4(data, data->mPostSRTCenterOffset);
    anm->mPostScaleData = fn_800A652C(data, data->mPostScaleOffset);
    anm->mPostRotData = fn_800A6514(data, data->mPostRotOffset);
    anm->mPostTransData = fn_800A652C(data, data->mPostTransOffset);
    switch (data->mTexMtxCalcType) {
        case 0:
        case 1:
            anm->mTexMtxCalcType = data->mTexMtxCalcType;
            break;
        default:
            anm->mTexMtxCalcType = 0;
            break;
    }
}

extern "C" void fn_800D00C8(J3DAnmColorKeyLoader* self, const J3DAnmColorKeyData* data) {
    fn_800D00F0(self, self->mAnm, data);
}

#pragma cplusplus on
extern "C" void fn_800D00F0(void* self, J3DAnmColorKey* __restrict anm, const J3DAnmColorKeyData* __restrict data) {
    anm->base.base.mFrameMax = data->mFrameMax;
    anm->base.base.mAttribute = data->mAttribute;
    anm->base.base.mFrame = 0.0f;
    anm->base.mUpdateMaterialNum = data->mUpdateMaterialNum;
    anm->base.unk_0x0C = data->unk_0x10;
    anm->base.unk_0x0E = data->unk_0x12;
    anm->base.unk_0x10 = data->unk_0x14;
    anm->base.unk_0x12 = data->unk_0x16;
    anm->mAnmTable = fn_800A649C(data, data->mTableOffset);
    anm->mColorR = fn_800A6514(data, data->mROffset);
    anm->mColorG = fn_800A6514(data, data->mGOffset);
    anm->mColorB = fn_800A6514(data, data->mBOffset);
    anm->mColorA = fn_800A6514(data, data->mAOffset);
    anm->base.mUpdateMaterialID = fn_800A64FC(data, data->mUpdateMaterialIDOffset);
    fn_8008E9B8(&anm->base.mUpdateMaterialName, fn_800A64E4(data, data->mNameTabOffset));
}

extern "C" void fn_800D01DC(J3DAnmClusterKeyLoader* self, const J3DAnmClusterKeyData* data) {
    fn_800D0204(self, self->mAnm, data);
}

extern "C" void fn_800D0270(J3DAnmTevRegKeyLoader* self, const J3DAnmTevRegKeyData* data) {
    fn_800D0298(self, self->mAnm, data);
}

extern "C" void fn_800D0298(J3DAnmTevRegKeyLoader* self, J3DAnmTevRegKey* __restrict anm, const J3DAnmTevRegKeyData* __restrict data) {
    anm->base.mFrameMax = data->mFrameMax;
    anm->base.mAttribute = data->mAttribute;
    anm->base.mFrame = 0.0f;
    anm->mCRegUpdateMaterialNum = data->mCRegUpdateMaterialNum;
    anm->mAnmCRegKeyTable = fn_800A6424(data, data->mCRegTableOffset);
    anm->mCRegUpdateMaterialID = fn_800A64FC(data, data->mCRegUpdateMaterialIDOffset);
    fn_8008E9B8(&anm->mCRegUpdateMaterialName, fn_800A64E4(data, data->mCRegNameTabOffset));
    anm->mKRegUpdateMaterialNum = data->mKRegUpdateMaterialNum;
    anm->mAnmKRegKeyTable = fn_800A640C(data, data->mKRegTableOffset);
    anm->mKRegUpdateMaterialID = fn_800A64FC(data, data->mKRegUpdateMaterialIDOffset);
    fn_8008E9B8(&anm->mKRegUpdateMaterialName, fn_800A64E4(data, data->mKRegNameTabOffset));
    anm->mCRegDataCountR = data->mCRegDataCountR;
    anm->mCRegDataCountG = data->mCRegDataCountG;
    anm->mCRegDataCountB = data->mCRegDataCountB;
    anm->mCRegDataCountA = data->mCRegDataCountA;
    anm->mAnmCRegDataR = fn_800A6514(data, data->mCROffset);
    anm->mAnmCRegDataG = fn_800A6514(data, data->mCGOffset);
    anm->mAnmCRegDataB = fn_800A6514(data, data->mCBOffset);
    anm->mAnmCRegDataA = fn_800A6514(data, data->mCAOffset);
    anm->mKRegDataCountR = data->mKRegDataCountR;
    anm->mKRegDataCountG = data->mKRegDataCountG;
    anm->mKRegDataCountB = data->mKRegDataCountB;
    anm->mKRegDataCountA = data->mKRegDataCountA;
    anm->mAnmKRegDataR = fn_800A6514(data, data->mKROffset);
    anm->mAnmKRegDataG = fn_800A6514(data, data->mKGOffset);
    anm->mAnmKRegDataB = fn_800A6514(data, data->mKBOffset);
    anm->mAnmKRegDataA = fn_800A6514(data, data->mKAOffset);
}

extern "C" void fn_800D0424(J3DAnmVtxColorKeyLoader* self, const J3DAnmVtxColorData* data) {
    fn_800D044C(self, self->mAnm, data);
}

extern "C" J3DAnmVisibilityFull* fn_800D05BC(J3DAnmVisibilityFull* self, s16 flag) {
    if (self != NULL) {
        self->base.vtable = lbl_8049AE4C;
        if (self != NULL) {
            self->base.vtable = lbl_8049AA08;
        }
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

/* J3DAnmVisibilityFull::getKind */
extern "C" s32 fn_800D0618(void) {
    return 6;
}

/* J3DAnmTransformKey::~J3DAnmTransformKey */
extern "C" J3DAnmTransformKey* fn_800D0620(J3DAnmTransformKey* self, s16 flag) {
    if (self != NULL) {
        self->base.base.vtable = lbl_8049AE5C;
        if (self != NULL) {
            self->base.base.vtable = lbl_8049A9F4;
            if (self != NULL) {
                self->base.base.vtable = lbl_8049AA08;
            }
        }
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern "C" s32 fn_800D068C(void) {
    return 8;
}

#pragma cplusplus on
extern "C" void fn_800D0694(const J3DAnmTransformKey* self, u16 idx, J3DTransformInfo* info) {
    fn_800C4C5C(self, self->base.base.mFrame, idx, info);
}

extern "C" J3DAnmKeyTableBase* fn_800D06B8(const void* base, u32 offset) {
    if (offset == 0) {
        return 0;
    }
    return (J3DAnmKeyTableBase*)((u8*)base + offset);
}

extern "C" J3DAnmClusterFullTable* fn_800D06D0(const void* base, u32 offset) {
    if (offset == 0) {
        return 0;
    }
    return (J3DAnmClusterFullTable*)((u8*)base + offset);
}

#pragma cplusplus reset
extern "C" u16 fn_800D06E8(const UnkStruct_800D06E8* self) {
    return self->unk_0x4;
}

#pragma cplusplus on
extern "C" void fn_800D06F0(u8 texGenNum, u8 colorChanNum, u8 tevStageNum, u8 indTexStageNum, s32 cullMode) {
    GDOverflowCheck(10);
    GDWriteBPCmd(0xFE07FC3F);
    GDWriteBPCmd(texGenNum | colorChanNum << 4 | (tevStageNum - 1) << 10 | lbl_80539DC8[cullMode] << 14 | indTexStageNum << 16);
}

#pragma cplusplus on
extern "C" void fn_800D0860(u8 texGenNum, u8 tevStageNum, u8 indTexStageNum) {
    GDOverflowCheck(10);
    GDWriteBPCmd(0xFE073C0F);
    GDWriteBPCmd(texGenNum | (tevStageNum - 1) << 10 | indTexStageNum << 16);
}

#pragma cplusplus on
extern "C" void fn_800D09BC(s32 light, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2) {
    u16 offset;

    offset = __GDLightID2Offset(light);
    GDWriteXFCmdHdr(offset + 0x604, 6);
    GDWrite_f32(a0);
    GDWrite_f32(a1);
    GDWrite_f32(a2);
    GDWrite_f32(k0);
    GDWrite_f32(k1);
    GDWrite_f32(k2);
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset
extern "C" void fn_800D0CD4(s32 light, GXColor color) {
    u16 offset;
    u32 reg;

    reg = color.r << 24 | color.g << 16 | color.b << 8 | color.a;
    offset = __GDLightID2Offset(light);
    GDWriteXFCmd(offset + 0x603, reg);
}

#pragma cplusplus on
extern "C" void fn_800D0DE4(s32 light, f32 x, f32 y, f32 z) {
    u16 offset;

    offset = __GDLightID2Offset(light);
    GDWriteXFCmdHdr(offset + 0x60A, 3);
    GDWrite_f32(x);
    GDWrite_f32(y);
    GDWrite_f32(z);
}

#pragma cplusplus on
extern "C" void fn_800D0FD0(s32 light, f32 x, f32 y, f32 z) {
    u16 offset;

    offset = __GDLightID2Offset(light);
    GDWriteXFCmdHdr(offset + 0x60D, 3);
    GDWrite_f32(x);
    GDWrite_f32(y);
    GDWrite_f32(z);
}
#pragma cplusplus reset

#pragma cplusplus reset
extern "C" void fn_800D1704(s32 type, s32 src) {
    u32 texGenType;
    u32 form = 0;
    u32 proj = 0;
    u32 row = 5;
    u32 embossRow = 5;
    u32 embossLit = 0;

    switch (src) {
    case 0: /* GX_TG_POS */
        row = 0;
        form = 1;
        break;
    case 1: /* GX_TG_NRM */
        row = 1;
        form = 1;
        break;
    case 2: /* GX_TG_BINRM */
        row = 3;
        form = 1;
        break;
    case 3: /* GX_TG_TANGENT */
        row = 4;
        form = 1;
        break;
    case 19: /* GX_TG_COLOR0 */
        row = 2;
        break;
    case 20: /* GX_TG_COLOR1 */
        row = 2;
        break;
    case 4: /* GX_TG_TEX0 */
        row = 5;
        break;
    case 5:
        row = 6;
        break;
    case 6:
        row = 7;
        break;
    case 7:
        row = 8;
        break;
    case 8:
        row = 9;
        break;
    case 9:
        row = 10;
        break;
    case 10:
        row = 11;
        break;
    case 11:
        row = 12;
        break;
    case 12: /* GX_TG_TEXCOORD0 */
        embossRow = 0;
        break;
    case 13:
        embossRow = 1;
        break;
    case 14:
        embossRow = 2;
        break;
    case 15:
        embossRow = 3;
        break;
    case 16:
        embossRow = 4;
        break;
    case 17:
        embossRow = 5;
        break;
    case 18:
        embossRow = 6;
        break;
    }

    switch (type) {
    case 1: /* GX_TG_MTX2x4 */
        texGenType = 0;
        break;
    case 0: /* GX_TG_MTX3x4 */
        texGenType = 0;
        proj = 1;
        break;
    case 2: /* GX_TG_BUMP0 to GX_TG_BUMP7 */
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        texGenType = 1;
        embossLit = type - 2;
        break;
    case 10: /* GX_TG_SRTG */
        if (src == 19) {
            texGenType = 2;
        } else {
            texGenType = 3;
        }
        break;
    }

    GDWrite_u32((proj << 1) | (form << 2) | (texGenType << 4) | (row << 7) | (embossRow << 12) | (embossLit << 15));
}

#pragma auto_inline off /* the tev blocks, a separate file, call it */
extern "C" void fn_800D18D4(u32 texCoord, u16 scaleS, u8 biasS, u8 wrapS, u16 scaleT, u8 biasT, u8 wrapT) {
    GDOverflowCheck(15);
    GDWriteBPCmd(0xFE03FFFF);
    GDWriteBPCmd((scaleS - 1) | biasS << 16 | wrapS << 17 | (texCoord * 2 + 0x30) << 24);
    GDWriteBPCmd((scaleT - 1) | biasT << 16 | wrapT << 17 | (texCoord * 2 + 0x31) << 24);
}
#pragma auto_inline reset

extern "C" void fn_800D1AD0(u32 texMap, u32 wrapS, u32 wrapT, u32 minFilter, s32 magFilter, f32 minLOD, f32 maxLOD,
                            f32 lodBias, u8 biasClamp, u8 doEdgeLOD, u32 maxAnisotropy) {
    GDWriteBPCmd(wrapS | wrapT << 2 | (u8)(magFilter == 1) << 4 | lbl_80539DF4[minFilter] << 5 | (u8)!doEdgeLOD << 8
                 | (u8)(32.0f * lodBias) << 9 | maxAnisotropy << 19 | biasClamp << 21 | lbl_80539DCC[texMap] << 24);
    GDWriteBPCmd((u8)(16.0f * minLOD) | (u8)(16.0f * maxLOD) << 8 | lbl_80539DD4[texMap] << 24);
}

extern "C" void fn_800D1C7C(u32 texMap, u16 width, u16 height, u32 format) {
    GDWriteBPCmd((width - 1) | (height - 1) << 10 | format << 20 | lbl_80539DDC[texMap] << 24);
}

#pragma cplusplus on
extern "C" void fn_800D1D24(u32 texMap, void* image) {
    GDWriteBPCmd(((u32)image - 0x80000000) >> 5 | lbl_80539DE4[texMap] << 24);
}

#pragma cplusplus on
extern "C" void fn_800D1DB4(u32 texMap, u32 imageRaw) {
    GDOverflowCheck(5);
    GDWriteBPCmd(imageRaw | lbl_80539DE4[texMap] << 24);
}

#pragma cplusplus on
extern "C" void fn_800D1E88(u32 texMap, u32 tmemAddr, u32 format) {
    GDWriteBPCmd((tmemAddr - 0x80000) >> 9 | format << 10 | lbl_80539DEC[texMap] << 24);
}

extern "C" void fn_800D1F20(void* tlut, u32 tmemAddr, u32 size) {
    GDWriteBPCmd(0xFEFFFF00);
    GDWriteBPCmd(0x0F000000);
    GDWriteBPCmd(((u32)tlut - 0x80000000) >> 5 | 0x64000000);
    GDWriteBPCmd((tmemAddr - 0x80000) >> 9 | size << 10 | 0x65000000);
    GDWriteBPCmd(0xFEFFFF00);
    GDWriteBPCmd(0x0F000000);
}

#pragma auto_inline off /* J3DIndBlockFull, a separate file, calls it */
extern "C" void fn_800D21E8(s32 mtxId, const f32 (*offsetMtx)[3], s8 scaleExp) {
    s32 m10, m11, m12;
    s32 m00, m01, m02;
    u32 id;
    s8 scale;
    u32 reg0, reg1, reg2;

    switch (mtxId) {
        case 1: /* GX_ITM_0 */
        case 2:
        case 3:
            id = mtxId - 1;
            break;
        case 5: /* GX_ITM_S0 */
        case 6:
        case 7:
            id = mtxId - 5;
            break;
        case 9: /* GX_ITM_T0 */
        case 10:
        case 11:
            id = mtxId - 9;
            break;
        case 4:
        case 8:
        default:
            id = 0;
            break;
    }

    m00 = (s32)(1024.0f * offsetMtx[0][0]) & 0x7FF;
    m10 = (s32)(1024.0f * offsetMtx[1][0]) & 0x7FF;
    m01 = (s32)(1024.0f * offsetMtx[0][1]) & 0x7FF;
    m11 = (s32)(1024.0f * offsetMtx[1][1]) & 0x7FF;
    m02 = (s32)(1024.0f * offsetMtx[0][2]) & 0x7FF;
    m12 = (s32)(1024.0f * offsetMtx[1][2]) & 0x7FF;

    GDOverflowCheck(15);
    scale = scaleExp + 17;
    reg0 = m00 | m10 << 11 | (scale & 0x03) << 22 | (id * 3 + 6) << 24;
    GDWriteBPCmd(reg0);
    reg1 = m01 | m11 << 11 | (scale & 0x0C) << 20 | (id * 3 + 7) << 24;
    GDWriteBPCmd(reg1);
    reg2 = m02 | m12 << 11 | (scale & 0x30) << 18 | (id * 3 + 8) << 24;
    GDWriteBPCmd(reg2);
}
#pragma auto_inline reset

#pragma auto_inline off /* J3DIndBlockFull, a separate file, calls it */
extern "C" void fn_800D24C0(s32 indStage, s32 scaleS0, s32 scaleT0, s32 scaleS1, s32 scaleT1) {
    GDOverflowCheck(5);
    GDWriteBPCmd(scaleS0 | scaleT0 << 4 | scaleS1 << 8 | scaleT1 << 12 | ((indStage >> 1) + 0x25) << 24);
}

extern "C" void fn_800D25B0(u32 indTexStageNum, s32 texCoord0, s32 texMap0, s32 texCoord1, s32 texMap1, s32 texCoord2,
                            s32 texMap2, s32 texCoord3, s32 texMap3) {
    u32 texMapMask;
    u32 i;

    GDOverflowCheck(10);
    GDWriteBPCmd((texMap0 & 7) | (texCoord0 & 7) << 3 | (texMap1 & 7) << 6 | (texCoord1 & 7) << 9 | (texMap2 & 7) << 12 |
                 (texCoord2 & 7) << 15 | (texMap3 & 7) << 18 | (texCoord3 & 7) << 21 | 0x27000000);

    texMapMask = 0;
    for (i = 0; i < indTexStageNum; i++) {
        switch (i) {
        case 0:
            texMapMask |= 1 << (texMap0 & 7);
            break;
        case 1:
            texMapMask |= 1 << (texMap1 & 7);
            break;
        case 2:
            texMapMask |= 1 << (texMap2 & 7);
            break;
        case 3:
            texMapMask |= 1 << (texMap3 & 7);
            break;
        }
    }
    GDWriteBPCmd(texMapMask | 0x0F000000);
}

#pragma auto_inline off /* the tev blocks, a separate file, call it */
#pragma use_lmw_stmw on
extern "C" void fn_800D27A8(s32 stage, s32 texCoord0, s32 texMap0, s32 color0, s32 texCoord1, s32 texMap1, s32 color1) {
    s32 coord1;
    s32 coord0;

    coord0 = texCoord0;
    if (texCoord0 >= 8) {
        coord0 = 0;
    }
    coord1 = texCoord1;
    if (texCoord1 >= 8) {
        coord1 = 0;
    }

    GDOverflowCheck(5);
    GDWriteBPCmd((texMap0 & 7) | coord0 << 3 | (u8)(texMap0 != 0xFF && !(texMap0 & 0x100)) << 6
                 | lbl_8049AF08[color0 & 0xF] << 7 | (texMap1 & 7) << 12 | coord1 << 15
                 | (u8)(texMap1 != 0xFF && !(texMap1 & 0x100)) << 18 | lbl_8049AF08[color1 & 0xF] << 19
                 | (stage / 2 + 0x28) << 24);
}
#pragma use_lmw_stmw reset
#pragma auto_inline reset

#pragma auto_inline reset

#pragma auto_inline off /* the tev blocks, a separate file, call it */
void fn_800D2930(s32 arg0, void *arg1) {
    s32 temp_r5;
    u8 *temp_r3;
    u8 *temp_r3_10;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r3_5;
    u8 *temp_r3_6;
    u8 *temp_r3_7;
    u8 *temp_r3_8;
    u8 *temp_r3_9;
    u8 temp_r30;
    u8 temp_r31;

    temp_r5 = arg0 * 2;
    temp_r31 = (M2C_FIELD(arg1, u8 *, 0) & ~0xFF000) | ((M2C_FIELD(arg1, u8 *, 3) << 0xC) & 0xFF000) | 0x800000 | ((temp_r5 + 0xE0) << 0x18);
    temp_r30 = (M2C_FIELD(arg1, u8 *, 2) & ~0xFF000) | ((M2C_FIELD(arg1, u8 *, 1) << 0xC) & 0xFF000) | 0x800000 | ((temp_r5 + 0xE1) << 0x18);
    if ((u32) (M2C_FIELD(lbl_8053A760, u8 **, 8) + 0xA) > (u32) M2C_FIELD(lbl_8053A760, u32 *, 0xC)) {
        fn_800711D4();
    }
    temp_r3 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r3 + 1);
    *temp_r3 = 0x61;
    temp_r3_2 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r3_2 + 1);
    *temp_r3_2 = (u8) (temp_r31 >> 0x18U);
    temp_r3_3 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r3_3 + 1);
    *temp_r3_3 = (u8) (temp_r31 >> 0x10U);
    temp_r3_4 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r3_4 + 1);
    *temp_r3_4 = (u8) (temp_r31 >> 8U);
    temp_r3_5 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r3_5 + 1);
    *temp_r3_5 = temp_r31;
    temp_r3_6 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r3_6 + 1);
    *temp_r3_6 = 0x61;
    temp_r3_7 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r3_7 + 1);
    *temp_r3_7 = (u8) (temp_r30 >> 0x18U);
    temp_r3_8 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r3_8 + 1);
    *temp_r3_8 = (u8) (temp_r30 >> 0x10U);
    temp_r3_9 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r3_9 + 1);
    *temp_r3_9 = (u8) (temp_r30 >> 8U);
    temp_r3_10 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r3_10 + 1);
    *temp_r3_10 = temp_r30;
}
#pragma auto_inline off /* the tev blocks, a separate file, call it */
void fn_800D2A98(s32 arg0, void *arg1) {
    s32 temp_r5;
    u32 temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r7;
    u8 *temp_r7_2;
    u8 *temp_r8;
    u8 *temp_r8_10;
    u8 *temp_r8_11;
    u8 *temp_r8_12;
    u8 *temp_r8_13;
    u8 *temp_r8_14;
    u8 *temp_r8_15;
    u8 *temp_r8_2;
    u8 *temp_r8_3;
    u8 *temp_r8_4;
    u8 *temp_r8_5;
    u8 *temp_r8_6;
    u8 *temp_r8_7;
    u8 *temp_r8_8;
    u8 *temp_r8_9;
    u8 temp_r30;
    u8 temp_r31;
    u8 temp_r4;
    u8 temp_r5_2;

    temp_r5 = arg0 * 2;
    temp_r31 = ((((M2C_FIELD(arg1, s16 *, 6) << 0xC) & 0x7FF000 & ~0x7FF) | (M2C_FIELD(arg1, s16 *, 0) & 0x7FF)) & ~0xFF000000) | ((temp_r5 + 0xE0) << 0x18);
    temp_r30 = ((((M2C_FIELD(arg1, s16 *, 2) << 0xC) & 0x7FF000 & ~0x7FF) | (M2C_FIELD(arg1, s16 *, 4) & 0x7FF)) & ~0xFF000000) | ((temp_r5 + 0xE1) << 0x18);
    if ((u32) (M2C_FIELD(lbl_8053A760, u8 **, 8) + 0x14) > (u32) M2C_FIELD(lbl_8053A760, u32 *, 0xC)) {
        fn_800711D4();
    }
    temp_r7 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    temp_r3 = temp_r30 >> 0x18U;
    temp_r4 = (u8) (temp_r30 >> 0x10U);
    temp_r5_2 = (u8) (temp_r30 >> 8U);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r7 + 1);
    *temp_r7 = 0x61;
    temp_r8 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r8 + 1);
    *temp_r8 = (u8) (temp_r31 >> 0x18U);
    temp_r8_2 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r8_2 + 1);
    *temp_r8_2 = (u8) (temp_r31 >> 0x10U);
    temp_r8_3 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r8_3 + 1);
    *temp_r8_3 = (u8) (temp_r31 >> 8U);
    temp_r8_4 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r8_4 + 1);
    *temp_r8_4 = temp_r31;
    temp_r8_5 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r8_5 + 1);
    *temp_r8_5 = 0x61;
    temp_r8_6 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r8_6 + 1);
    *temp_r8_6 = (u8) temp_r3;
    temp_r8_7 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r8_7 + 1);
    *temp_r8_7 = temp_r4;
    temp_r8_8 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r8_8 + 1);
    *temp_r8_8 = temp_r5_2;
    temp_r8_9 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r8_9 + 1);
    *temp_r8_9 = temp_r30;
    temp_r8_10 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r8_10 + 1);
    *temp_r8_10 = 0x61;
    temp_r8_11 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r8_11 + 1);
    *temp_r8_11 = (u8) temp_r3;
    temp_r8_12 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r8_12 + 1);
    *temp_r8_12 = temp_r4;
    temp_r8_13 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r8_13 + 1);
    *temp_r8_13 = temp_r5_2;
    temp_r8_14 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r8_14 + 1);
    *temp_r8_14 = temp_r30;
    temp_r8_15 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r8_15 + 1);
    *temp_r8_15 = 0x61;
    temp_r7_2 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r7_2 + 1);
    *temp_r7_2 = (u8) temp_r3;
    temp_r3_2 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r3_2 + 1);
    *temp_r3_2 = temp_r4;
    temp_r3_3 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r3_3 + 1);
    *temp_r3_3 = temp_r5_2;
    temp_r3_4 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r3_4 + 1);
    *temp_r3_4 = temp_r30;
}
#pragma auto_inline reset
void fn_800D2CCC(s32 arg0, void *arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    s32 fn_80067334(u8 *, void *, u8, u8, M2C_UNK, u8, f32);
    extern f32 lbl_8053BC94;
    extern f32 lbl_8053BC98;
    extern f64 lbl_8053BCA0;
    extern f32 lbl_8053BCA8;
    extern f64 lbl_8053BCB0;
    extern f32 lbl_8053BCB8;
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f5;
    f32 var_f3;
    f32 var_f4;
    s32 var_r31;
    u32 temp_r8_2;
    u8 *temp_r10;
    u8 *temp_r10_2;
    u8 *temp_r10_3;
    u8 *temp_r3;
    u8 *temp_r3_10;
    u8 *temp_r3_11;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r3_5;
    u8 *temp_r3_6;
    u8 *temp_r3_8;
    u8 *temp_r3_9;
    u8 *temp_r4_2;
    u8 *temp_r4_3;
    u8 *temp_r4_4;
    u8 *temp_r4_5;
    u8 *temp_r4_6;
    u8 *temp_r6_2;
    u8 *temp_r6_3;
    u8 *temp_r6_4;
    u8 *temp_r6_5;
    u8 *temp_r6_6;
    u8 *temp_r6_7;
    u8 *temp_r8_3;
    u8 temp_r27;
    u8 temp_r31;
    u8 temp_r3_7;
    u8 temp_r4;
    u8 temp_r5;
    u8 temp_r5_2;
    u8 temp_r6;
    u8 temp_r8;
    u8 temp_r9;

    if ((farg3 == farg2) || (farg1 == farg0)) {
        var_f3 = lbl_8053BC94;
        var_f4 = lbl_8053BC98;
        spC = var_f3;
    } else {
        temp_f0 = farg3 - farg2;
        temp_f5 = farg1 - farg0;
        var_f4 = farg3 / temp_f0;
        var_f3 = (farg3 * farg2) / (temp_f0 * temp_f5);
        spC = farg0 / temp_f5;
    }
    var_r31 = 1;
loop_6:
    if (var_f4 > (f32) lbl_8053BCA0) {
        var_f4 *= lbl_8053BC98;
        var_r31 += 1;
        goto loop_6;
    }
loop_9:
    if ((var_f4 > lbl_8053BC94) && (var_f4 < (f32) lbl_8053BCB0)) {
        var_f4 *= lbl_8053BCA8;
        var_r31 -= 1;
        goto loop_9;
    }
    temp_r3 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r3 + 1);
    *temp_r3 = 0x61;
    temp_r3_2 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r3_2 + 1);
    sp8 = var_f3 / (f32) (1 << var_r31);
    temp_r8 = (M2C_BITWISE(u32, sp8) >> 0xCU) | 0xEE000000;
    *temp_r3_2 = (u8) (temp_r8 >> 0x18U);
    temp_r6 = (u8) (temp_r8 >> 0x10U);
    temp_r5 = (u8) (temp_r8 >> 8U);
    temp_r3_3 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r3_3 + 1);
    *temp_r3_3 = temp_r6;
    temp_r3_4 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r3_4 + 1);
    *temp_r3_4 = temp_r5;
    temp_r3_5 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r3_5 + 1);
    *temp_r3_5 = temp_r8;
    temp_r3_6 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r3_6 + 1);
    *temp_r3_6 = 0x61;
    temp_r3_7 = fn_80067334(temp_r3_6, lbl_8053A760, temp_r5, temp_r6, 0x61, temp_r8, lbl_8053BCB8 * var_f4) | 0xEF000000;
    temp_r4 = var_r31 | 0xF0000000;
    temp_r6_2 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    temp_r8_2 = temp_r3_7 >> 0x18U;
    temp_r27 = (u8) (temp_r3_7 >> 0x10U);
    temp_r31 = (u8) (temp_r3_7 >> 8U);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r6_2 + 1);
    temp_r5_2 = ((arg0 << 0x15) & ~0xFFFFF) | (M2C_BITWISE(u32, spC) >> 0xCU) | 0xF1000000;
    *temp_r6_2 = (u8) temp_r8_2;
    temp_r10 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r10 + 1);
    *temp_r10 = temp_r27;
    temp_r10_2 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r10_2 + 1);
    *temp_r10_2 = temp_r31;
    temp_r10_3 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r10_3 + 1);
    *temp_r10_3 = temp_r3_7;
    temp_r6_3 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r6_3 + 1);
    *temp_r6_3 = 0x61;
    temp_r6_4 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r6_4 + 1);
    *temp_r6_4 = (u8) (temp_r4 >> 0x18U);
    temp_r6_5 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r6_5 + 1);
    *temp_r6_5 = (u8) (temp_r4 >> 0x10U);
    temp_r6_6 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r6_6 + 1);
    *temp_r6_6 = (u8) (temp_r4 >> 8U);
    temp_r6_7 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r6_7 + 1);
    *temp_r6_7 = temp_r4;
    temp_r4_2 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r4_2 + 1);
    *temp_r4_2 = 0x61;
    temp_r4_3 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r4_3 + 1);
    *temp_r4_3 = (u8) (temp_r5_2 >> 0x18U);
    temp_r4_4 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r4_4 + 1);
    *temp_r4_4 = (u8) (temp_r5_2 >> 0x10U);
    temp_r4_5 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r4_5 + 1);
    *temp_r4_5 = (u8) (temp_r5_2 >> 8U);
    temp_r8_3 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r8_3 + 1);
    *temp_r8_3 = temp_r5_2;
    temp_r9 = (((M2C_FIELD(arg1, u8 *, 2) & ~0xFF00) | ((M2C_FIELD(arg1, u8 *, 1) << 8) & 0xFF00)) & ~0xFF0000) | ((M2C_FIELD(arg1, u8 *, 0) << 0x10) & 0xFF0000) | 0xF2000000;
    temp_r4_6 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r4_6 + 1);
    *temp_r4_6 = 0x61;
    temp_r3_8 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r3_8 + 1);
    *temp_r3_8 = (u8) (temp_r9 >> 0x18U);
    temp_r3_9 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r3_9 + 1);
    *temp_r3_9 = (u8) (temp_r9 >> 0x10U);
    temp_r3_10 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r3_10 + 1);
    *temp_r3_10 = (u8) (temp_r9 >> 8U);
    temp_r3_11 = M2C_FIELD(lbl_8053A760, u8 **, 8);
    M2C_FIELD(lbl_8053A760, u8 **, 8) = (u8 *) (temp_r3_11 + 1);
    *temp_r3_11 = temp_r9;
}

void fn_800D302C(u8 enable, u16 center, const u16* table) {
    s32 i;
    u32 regval;

    if (enable) {
        for (i = 0; i < 5; i++) {
            regval = (i + 0xE9) << 24 | table[i * 2 + 1] << 12 | table[i * 2];
            GDWriteBPCmd(regval);
        }
    }
    regval = (center + 342) | 0xE8000000 | enable << 10;
    GDWriteBPCmd(regval);
}

extern "C" void fn_800D3168(f32 (*mtx)[4], u32 id) {
    J3DFifoWriteXFCmdHdr(id * 4, 12);
    GXWGFifo.u32 = *(u32*)&mtx[0][0];
    GXWGFifo.u32 = *(u32*)&mtx[0][1];
    GXWGFifo.u32 = *(u32*)&mtx[0][2];
    GXWGFifo.u32 = *(u32*)&mtx[0][3];
    GXWGFifo.u32 = *(u32*)&mtx[1][0];
    GXWGFifo.u32 = *(u32*)&mtx[1][1];
    GXWGFifo.u32 = *(u32*)&mtx[1][2];
    GXWGFifo.u32 = *(u32*)&mtx[1][3];
    GXWGFifo.u32 = *(u32*)&mtx[2][0];
    GXWGFifo.u32 = *(u32*)&mtx[2][1];
    GXWGFifo.u32 = *(u32*)&mtx[2][2];
    GXWGFifo.u32 = *(u32*)&mtx[2][3];
}

extern "C" void fn_800D31E8(f32 (*mtx)[4], u32 id) {
    J3DFifoWriteXFCmdHdr(id * 3 + 0x400, 9);
    GXWGFifo.u32 = *(u32*)&mtx[0][0];
    GXWGFifo.u32 = *(u32*)&mtx[0][1];
    GXWGFifo.u32 = *(u32*)&mtx[0][2];
    GXWGFifo.u32 = *(u32*)&mtx[1][0];
    GXWGFifo.u32 = *(u32*)&mtx[1][1];
    GXWGFifo.u32 = *(u32*)&mtx[1][2];
    GXWGFifo.u32 = *(u32*)&mtx[2][0];
    GXWGFifo.u32 = *(u32*)&mtx[2][1];
    GXWGFifo.u32 = *(u32*)&mtx[2][2];
}

extern "C" void fn_800D3254(f32 (*mtx)[3], u32 id) {
    J3DFifoWriteXFCmdHdr(id * 3 + 0x400, 9);
    GXWGFifo.u32 = *(u32*)&mtx[0][0];
    GXWGFifo.u32 = *(u32*)&mtx[0][1];
    GXWGFifo.u32 = *(u32*)&mtx[0][2];
    GXWGFifo.u32 = *(u32*)&mtx[1][0];
    GXWGFifo.u32 = *(u32*)&mtx[1][1];
    GXWGFifo.u32 = *(u32*)&mtx[1][2];
    GXWGFifo.u32 = *(u32*)&mtx[2][0];
    GXWGFifo.u32 = *(u32*)&mtx[2][1];
    GXWGFifo.u32 = *(u32*)&mtx[2][2];
}

extern "C" void fn_800D32C0(f32 (*mtx)[4], u32 id) {
    J3DFifoWriteXFCmdHdr(id * 4, 12);
    GXWGFifo.u32 = *(u32*)&mtx[0][0];
    GXWGFifo.u32 = *(u32*)&mtx[0][1];
    GXWGFifo.u32 = *(u32*)&mtx[0][2];
    J3DFifoWriteF32(0.0f);
    GXWGFifo.u32 = *(u32*)&mtx[1][0];
    GXWGFifo.u32 = *(u32*)&mtx[1][1];
    GXWGFifo.u32 = *(u32*)&mtx[1][2];
    J3DFifoWriteF32(0.0f);
    GXWGFifo.u32 = *(u32*)&mtx[2][0];
    GXWGFifo.u32 = *(u32*)&mtx[2][1];
    GXWGFifo.u32 = *(u32*)&mtx[2][2];
    J3DFifoWriteF32(0.0f);
}

extern "C" void fn_800D3358(f32 (*mtx)[3], u32 id) {
    J3DFifoWriteXFCmdHdr(id * 4, 12);
    GXWGFifo.u32 = *(u32*)&mtx[0][0];
    GXWGFifo.u32 = *(u32*)&mtx[0][1];
    GXWGFifo.u32 = *(u32*)&mtx[0][2];
    J3DFifoWriteF32(0.0f);
    GXWGFifo.u32 = *(u32*)&mtx[1][0];
    GXWGFifo.u32 = *(u32*)&mtx[1][1];
    GXWGFifo.u32 = *(u32*)&mtx[1][2];
    J3DFifoWriteF32(0.0f);
    GXWGFifo.u32 = *(u32*)&mtx[2][0];
    GXWGFifo.u32 = *(u32*)&mtx[2][1];
    GXWGFifo.u32 = *(u32*)&mtx[2][2];
    J3DFifoWriteF32(0.0f);
}

#pragma cplusplus on
extern "C" void fn_800D33F0(s32 texMap, u32 tmemEven, s32 sizeEven, u32 tmemOdd, s32 sizeOdd) {
    s32 size = sizeEven + 3;

    J3DFifoWriteBPCmd(tmemEven >> 5 | size << 15 | size << 18 | lbl_80539DFC[texMap] << 24);
    if (sizeOdd != 3 && tmemOdd < 0x100000) {
        size = sizeOdd + 3;
        J3DFifoWriteBPCmd(tmemOdd >> 5 | size << 15 | size << 18 | lbl_80539E04[texMap] << 24);
    }
}
#pragma cplusplus reset
extern "C" void fn_800D3470(J3DColorBlockLightOff* self) {
    s32 i;

    self->mColorChanNum = 0;
    for (i = 0; i < 2; i++) {
        self->mMatColor[i] = lbl_8053BBA8;
    }
    self->mMatColorOffset = 0;
    self->mColorChanOffset = 0;
}

#pragma cplusplus on
extern "C" void fn_800D34D8(J3DColorBlockAmbientOn* self) {
    s32 i;

    self->mColorChanNum = 0;
    for (i = 0; i < 2; i++) {
        self->mMatColor[i] = lbl_8053BBA8;
    }
    for (i = 0; i < 2; i++) {
        self->mAmbColor[i] = lbl_8053BBAC;
    }
    self->mMatColorOffset = 0;
    self->mColorChanOffset = 0;
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

/* J3DColorBlockLightOn::initialize */
#pragma cplusplus on
extern "C" void fn_800D358C(J3DColorBlockLightOn* self) {
    s32 i;

    self->mColorChanNum = 0;
    for (i = 0; i < 2; i++) {
        self->mMatColor[i] = lbl_8053BBA8;
    }
    for (i = 0; i < 2; i++) {
        self->mAmbColor[i] = lbl_8053BBAC;
    }
    for (i = 0; i < 8; i++) {
        self->mLight[i] = 0;
    }
    self->mMatColorOffset = 0;
    self->mColorChanOffset = 0;
}
#pragma cplusplus reset

/* J3DTexGenBlockPatched::initialize */
void fn_800D3660(J3DTexGenBlockBasic* self) {
    s32 i;

    self->mTexGenNum = 0;
    for (i = 0; i < 8; i++) {
        self->mTexMtx[i] = NULL;
    }
    self->unk_0x58 = 0;
}

/* J3DTexGenBlock4::initialize */
void fn_800D3690(J3DTexGenBlockBasic* self) {
    s32 i;

    self->mTexGenNum = 0;
    for (i = 0; i < 4; i++) {
        self->mTexMtx[i] = NULL;
    }
    self->unk_0x58 = 0;
}

void fn_800D36B0(J3DTexGenBlockBasic* self) {
    s32 i;

    self->mTexGenNum = 0;
    for (i = 0; i < 8; i++) {
        self->mTexMtx[i] = NULL;
    }
    self->unk_0x58 = 0;
}

/* J3DTevBlockNull::initialize */
void fn_800D36E0(J3DTevBlockNull* self) {
    self->mTexNoOffset = 0;
}

#pragma cplusplus on
extern "C" const GXColor lbl_8053BBC8; /* j3dDefaultTevKColor */
extern "C" void fn_800D36EC(J3DTevBlockPatched* self) {
    s32 i;

    for (i = 0; i < 8; i++) {
        self->mTexNo[i] = 0xFFFF;
    }
    for (i = 0; i < 8; i++) {
        J3DTevStage_setStageNo(&self->mTevStage[i], i);
    }
    for (i = 0; i < 3; i++) {
        self->mTevColor[i] = lbl_8053BBBC;
    }
    for (i = 0; i < 4; i++) {
        self->mTevKColor[i] = lbl_8053BBC8;
    }
    for (i = 0; i < 8; i++) {
        self->mTevKColorSel[i] = 0xC;
    }
    self->mTevStageNum = 1;
    self->mTexNoOffset = 0;
    self->mTevRegOffset = 0;
}
#pragma cplusplus reset

void fn_800D3898(J3DTevBlock1* self) {
    self->mTexNo[0] = 0xFFFF;
    J3DTevStage_setStageNo(&self->mTevStage[0], 0);
    self->mTexNoOffset = 0;
}

extern const GXColor lbl_8053BBC8; /* j3dDefaultTevKColor */
#pragma cplusplus on
extern "C" void fn_800D38C0(J3DTevBlock2* self) {
    s32 i;

    for (i = 0; i < 2; i++) {
        self->mTexNo[i] = 0xFFFF;
    }
    self->mTevStageNum = 1;
    for (i = 0; i < 2; i++) {
        J3DTevStage_setStageNo(&self->mTevStage[i], i);
    }
    for (i = 0; i < 2; i++) {
        self->mTevKColorSel[i] = 0xC;
    }
    for (i = 0; i < 2; i++) {
        self->mTevKAlphaSel[i] = 0x1C;
    }
    for (i = 0; i < 3; i++) {
        self->mTevColor[i] = lbl_8053BBBC;
    }
    for (i = 0; i < 4; i++) {
        self->mTevKColor[i] = lbl_8053BBC8;
    }
    self->mTexNoOffset = 0;
    self->mTevRegOffset = 0;
}

#pragma cplusplus on
extern "C" void fn_800D39E0(J3DTevBlock4* self) {
    s32 i;

    for (i = 0; i < 4; i++) {
        self->mTexNo[i] = 0xFFFF;
    }
    self->mTevStageNum = 1;
    for (i = 0; i < 4; i++) {
        J3DTevStage_setStageNo(&self->mTevStage[i], i);
    }
    for (i = 0; i < 4; i++) {
        self->mTevKColorSel[i] = 0xC;
    }
    for (i = 0; i < 4; i++) {
        self->mTevKAlphaSel[i] = 0x1C;
    }
    for (i = 0; i < 3; i++) {
        self->mTevColor[i] = lbl_8053BBBC;
    }
    for (i = 0; i < 4; i++) {
        self->mTevKColor[i] = lbl_8053BBC8;
    }
    self->mTexNoOffset = 0;
    self->mTevRegOffset = 0;
}

#pragma cplusplus on
extern "C" void fn_800D3B40(J3DTevBlock16* self) {
    int i;

    for (i = 0; i < 8; i++) {
        self->mTexNo[i] = 0xFFFF;
    }
    self->mTevStageNum = 1;
    for (i = 0; i < 3; i++) {
        self->mTevColor[i] = lbl_8053BBBC;
    }
    for (i = 0; i < 4; i++) {
        self->mTevKColor[i] = lbl_8053BBC8;
    }
    for (i = 0; i < 16; i++) {
        self->mTevKColorSel[i] = 0xC;
    }
    for (i = 0; i < 16; i++) {
        self->mTevKAlphaSel[i] = 0x1C;
    }
    for (i = 0; i < 16; i++) {
        J3DTevStage_setStageNo(&self->mTevStage[i], i);
    }
    self->mTexNoOffset = 0;
    self->mTevRegOffset = 0;
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

void fn_800D3DB4(void *arg0) {
    M2C_FIELD(arg0, s8 *, 4) = 0;
}

void fn_800D3DC0(J3DPEBlockFogOff* self) {
    self->mAlphaComp.mID = 0xFFFF;
    self->mZMode.mZModeID = 0xFFFF;
    self->mZCompLoc = 0xFF;
    self->mDither = 1;
}

void fn_800D3DE4(J3DPEBlockFull* self) {
    self->mAlphaComp.mID = 0xFFFF;
    self->mZMode.mZModeID = 0xFFFF;
    self->mZCompLoc = 0xFF;
    self->mDither = 1;
    self->mFogOffset = 0;
}

s32 fn_800D3E10(void) {
    return 0x22;
}

s32 fn_800D3E18(void) {
    return 0x2F;
}

s32 fn_800D3E20(void) {
    return 0x26F;
}

s32 fn_800D3E28(void) {
    return 0x1A8;
}

s32 fn_800D3E30(void) {
    return 0xFE;
}

s32 fn_800D3E38(void) {
    return 0x1F2;
}

s32 fn_800D3E40(void) {
    return 0x230;
}

s32 fn_800D3E48(void) {
    return 0x69;
}

s32 fn_800D3E50(void) {
    return 0x14F;
}

s32 fn_800D3E58(void) {
    return 0x244;
}

s32 fn_800D3E60(void) {
    return 1000;
}

s32 fn_800D3E68(void) {
    return 0x8C;
}

s32 fn_800D3E70(void) {
    return 0x1E;
}

s32 fn_800D3E78(void) {
    return 0x1E;
}

s32 fn_800D3E80(void) {
    return 0x1E;
}

s32 fn_800D3E88(void) {
    return 0x1E;
}

s32 fn_800D3E90(void) {
    return 0x55;
}

#pragma cplusplus on
/* J3DColorBlock::patch */
extern "C" void fn_800D5120(J3DColorBlock* self) {
    self->patchMatColor();
    self->patchLight();
}

extern "C" void fn_800D516C(J3DColorBlockLightOff* self) {
    GDSetCurrOffset(self->mMatColorOffset);
    u8* start = GDGetCurrPointer();
    GDOverflowCheck(lbl_80539E10);
    GDWriteXFCmdHdr(0x100C, 2);
    GDWrite_u32(*(u32*)&self->mMatColor[0]);
    GDWrite_u32(*(u32*)&self->mMatColor[1]);
    fn_80040F90(start, GDGetCurrPointer() - start);
}

extern "C" void fn_800D5318(J3DColorBlockLightOff* self) {
    GDSetCurrOffset(self->mColorChanOffset);
    u8* start = GDGetCurrPointer();
    GDOverflowCheck(lbl_80539E18);
    GDWriteXFCmdHdr(0x100E, 4);
    loadColorChan(&self->mColorChan[0]);
    loadColorChan(&self->mColorChan[2]);
    loadColorChan(&self->mColorChan[1]);
    loadColorChan(&self->mColorChan[3]);
    fn_80040F90(start, GDGetCurrPointer() - start);
}

extern "C" void fn_800D5750(J3DColorBlock* self) {
    self->patchMatColor();
    self->patchLight();
}

extern "C" void fn_800D579C(J3DColorBlockLightOn* self) {
    u8* start;

    GDSetCurrOffset(self->mMatColorOffset);
    start = GDGetCurrPointer();
    GDOverflowCheck(lbl_80539E10);
    GDWriteXFCmdHdr(0x100C, 2);
    GDWrite_u32(*(u32*)&self->mMatColor[0]);
    GDWrite_u32(*(u32*)&self->mMatColor[1]);
    fn_80040F90(start, GDGetCurrPointer() - start);
}

extern "C" void fn_800D5948(J3DColorBlockLightOn* self) {
    GDSetCurrOffset(self->mColorChanOffset);
    u8* start = GDGetCurrPointer();
    GDOverflowCheck(lbl_80539E18);
    GDWriteXFCmdHdr(0x100E, 4);
    GDWrite_u32(calcChanCtrl(self->mColorChan[0].getEnable(), (GXColorSrc)self->mColorChan[0].getAmbSrc(),
                             (GXColorSrc)self->mColorChan[0].getMatSrc(), self->mColorChan[0].getLightMask(),
                             (GXDiffuseFn)self->mColorChan[0].getDiffuseFn(), (GXAttnFn)self->mColorChan[0].getAttnFn()));
    GDWrite_u32(calcChanCtrl(self->mColorChan[2].getEnable(), (GXColorSrc)self->mColorChan[2].getAmbSrc(),
                             (GXColorSrc)self->mColorChan[2].getMatSrc(), self->mColorChan[2].getLightMask(),
                             (GXDiffuseFn)self->mColorChan[2].getDiffuseFn(), (GXAttnFn)self->mColorChan[2].getAttnFn()));
    GDWrite_u32(calcChanCtrl(self->mColorChan[1].getEnable(), (GXColorSrc)self->mColorChan[1].getAmbSrc(),
                             (GXColorSrc)self->mColorChan[1].getMatSrc(), self->mColorChan[1].getLightMask(),
                             (GXDiffuseFn)self->mColorChan[1].getDiffuseFn(), (GXAttnFn)self->mColorChan[1].getAttnFn()));
    GDWrite_u32(calcChanCtrl(self->mColorChan[3].getEnable(), (GXColorSrc)self->mColorChan[3].getAmbSrc(),
                             (GXColorSrc)self->mColorChan[3].getMatSrc(), self->mColorChan[3].getLightMask(),
                             (GXDiffuseFn)self->mColorChan[3].getDiffuseFn(), (GXAttnFn)self->mColorChan[3].getAttnFn()));
    for (u32 i = 0; i < 8; i++) {
        if (self->mLight[i] != 0) {
            fn_800BFF38(self->mLight[i], i);
        }
    }
    fn_80040F90(start, GDGetCurrPointer() - start);
}

/* J3DColorBlock::diff */
extern "C" void fn_800D5DAC(J3DColorBlock* self, u32 flags) {
    if (flags & 1) {
        self->diffMatColor();
    }
    if (flags & 2) {
        self->diffLight();
    }
}

extern "C" void fn_800D5E14(J3DColorBlockLightOff* self) {
    GDOverflowCheck(lbl_80539E10);
    GDWriteXFCmdHdr(0x100C, 2);
    GDWrite_u32(*(u32*)&self->mMatColor[0]);
    GDWrite_u32(*(u32*)&self->mMatColor[1]);
}

extern "C" void fn_800D5F90(J3DColorBlockLightOff* self) {
    GDOverflowCheck(lbl_80539E18);
    GDWriteXFCmdHdr(0x100E, 4);
    loadColorChan(&self->mColorChan[0]);
    loadColorChan(&self->mColorChan[2]);
    loadColorChan(&self->mColorChan[1]);
    loadColorChan(&self->mColorChan[3]);
}

/* J3DColorBlock::diff, also when any of the light flags is set */
extern "C" void fn_800D6394(J3DColorBlock* self, u32 flags) {
    if (flags & 1) {
        self->diffMatColor();
    }
    if ((flags & 2) || ((flags >> 4) & 0xF)) {
        self->diffLight();
    }
}

extern "C" void fn_800D6404(J3DColorBlockLightOff* self) {
    GDOverflowCheck(lbl_80539E10);
    GDWriteXFCmdHdr(0x100C, 2);
    GDWrite_u32(*(u32*)&self->mMatColor[0]);
    GDWrite_u32(*(u32*)&self->mMatColor[1]);
}

extern "C" void fn_800D6580(J3DColorBlockLightOn* self) {
    u32 i;

    GDOverflowCheck(lbl_80539E18);
    GDWriteXFCmdHdr(0x100E, 4);
    loadColorChan(&self->mColorChan[0]);
    loadColorChan(&self->mColorChan[2]);
    loadColorChan(&self->mColorChan[1]);
    loadColorChan(&self->mColorChan[3]);
    for (i = 0; i < 8; i++) {
        if (self->mLight[i] != 0) {
            fn_800BFF38(self->mLight[i], i);
        }
    }
}

extern "C" void fn_800D69B4(J3DTexGenBlockBasic* self) {
    u32 i;

    self->unk_0x58 = GDGetCurrOffset();
    for (i = 0; i < 4; i++) {
        if (self->mTexMtx[i] != 0 && self->mTexCoord[i].mTexGenMtx != 0x3C) {
            fn_800C051C(self->mTexMtx[i], i);
        }
    }
    if (self->mTexGenNum != 0) {
        fn_800BFFEC(self->mTexGenNum, self->mTexCoord);
    }
}

extern "C" void fn_800D6A5C(J3DTexGenBlockBasic* self) {
    u32 i;

    self->unk_0x58 = GDGetCurrOffset();
    for (i = 0; i < 8; i++) {
        if (self->mTexMtx[i] != 0 && self->mTexCoord[i].mTexGenMtx != 0x3C) {
            fn_800C051C(self->mTexMtx[i], i);
        }
    }
    if (self->mTexGenNum != 0) {
        fn_800BFFEC(self->mTexGenNum, self->mTexCoord);
    }
}

#pragma cplusplus reset

/* J3DTexGenBlockBasic::patch */
void fn_800D6B04(J3DTexGenBlockBasic* self) {
    u8* start;
    u32 i;

    GDSetCurrOffset(self->unk_0x58);
    start = GDGetCurrPointer();
    for (i = 0; i < 8; i++) {
        if (self->mTexMtx[i] != NULL) {
            fn_800C051C(self->mTexMtx[i], i);
        }
    }
    fn_80040F90(start, GDGetCurrPointer() - start);
}

void fn_800D6B94(J3DTexGenBlockBasic* self) {
    u8* start;
    u32 i;

    GDSetCurrOffset(self->unk_0x58);
    start = GDGetCurrPointer();
    for (i = 0; i < 4; i++) {
        if (self->mTexMtx[i] != NULL && self->mTexCoord[i].mTexGenMtx != 0x3C) {
            fn_800C051C(self->mTexMtx[i], i);
        }
    }
    fn_80040F90(start, GDGetCurrPointer() - start);
}

void fn_800D6C40(J3DTexGenBlockBasic* self) {
    u8* start;
    u32 i;

    GDSetCurrOffset(self->unk_0x58);
    start = GDGetCurrPointer();
    for (i = 0; i < 8; i++) {
        if (self->mTexMtx[i] != NULL && self->mTexCoord[i].mTexGenMtx != 0x3C) {
            fn_800C051C(self->mTexMtx[i], i);
        }
    }
    fn_80040F90(start, GDGetCurrPointer() - start);
}

#pragma cplusplus on
extern "C" void fn_800D6CEC(J3DTexGenBlock* self, u32 flags) {
    if ((flags >> 8) & 0xF) {
        self->diffTexMtx();
        if (flags & 0x1000) {
            self->diffTexGen();
        }
    }
}

extern "C" void fn_800D6D54(J3DTexGenBlockBasic* self) {
    u32 i;

    for (i = 0; i < 8; i++) {
        if (self->mTexMtx[i] != 0) {
            fn_800C051C(self->mTexMtx[i], i);
        }
    }
}

extern "C" void fn_800D6DAC(J3DTexGenBlockBasic* self) {
    if (self->mTexGenNum != 0) {
        fn_800BFFEC(self->mTexGenNum, self->mTexCoord);
    }
}

extern "C" void fn_800D6DE0(J3DTevBlock1* self) {
    self->mTexNoOffset = GDGetCurrOffset();
    GDOverflowCheck(0x69);
    if (self->mTexNo[0] != 0xFFFF) {
        fn_800C179C(0, &self->mTexNo[0]);
    }
    fn_800D27A8(0, self->mTevOrder[0].mTexCoord, self->mTevOrder[0].mTexMap, self->mTevOrder[0].mColorChan, 0xFF, 0xFF, 0xFF);
    loadTexCoordScale(self->mTevOrder[0].mTexCoord, &lbl_80536E3C[self->mTevOrder[0].mTexMap & 7]);
    GDWriteBPCmd(*(u32*)&self->mTevStage[0].unk_0x0);
    GDWriteBPCmd(*(u32*)&self->mTevStage[0].unk_0x4);
    GDWriteBPCmd(self->mIndTevStage[0].mInfo | 0x10 << 24);
}

#pragma cplusplus reset

void fn_800D7F78(J3DTevBlockPatched* self) {
    u8* start;
    u32 i;

    GDSetCurrOffset(self->mTexNoOffset);
    start = GDGetCurrPointer();
    for (i = 0; i < 8; i++) {
        if (self->mTexNo[i] != 0xFFFF) {
            fn_800C179C(i, &self->mTexNo[i]);
        }
    }
    fn_80040F90(start, GDGetCurrPointer() - start);
}

#pragma cplusplus on
extern "C" void fn_800D800C(J3DTevBlockPatched* self) {
    u8* start;
    u32 i;

    GDSetCurrOffset(self->mTevRegOffset);
    start = GDGetCurrPointer();
    for (i = 0; i < 3; i++) {
        fn_800D2A98(i + 1, self->mTevColor[i]);
    }
    for (i = 0; i < 4; i++) {
        fn_800D2930(i, self->mTevKColor[i]);
    }
    fn_80040F90(start, GDGetCurrPointer() - start);
}

extern "C" void fn_800D80DC(J3DTevBlockPatched* self) {
    u8* start;
    u8 stageNum;
    u32 i;

    GDSetCurrOffset(self->mTexNoOffset);
    start = GDGetCurrPointer();
    stageNum = self->mTevStageNum;
    for (i = 0; i < 8; i++) {
        if (self->mTexNo[i] != 0xFFFF) {
            fn_800C179C(i, &self->mTexNo[i]);
        }
    }
    for (i = 0; i < stageNum; i += 2) {
        u32 next = i + 1;
        fn_800D27A8(i, self->mTevOrder[i].mTexCoord, self->mTevOrder[i].mTexMap, self->mTevOrder[i].mColorChan, self->mTevOrder[next].mTexCoord, self->mTevOrder[next].mTexMap, self->mTevOrder[next].mColorChan);
        loadTexCoordScale(self->mTevOrder[i].mTexCoord & 7, &lbl_80536E3C[self->mTevOrder[i].mTexMap & 7]);
        loadTexCoordScale(self->mTevOrder[next].mTexCoord & 7, &lbl_80536E3C[self->mTevOrder[next].mTexMap & 7]);
    }
    fn_80040F90(start, GDGetCurrPointer() - start);
}

extern "C" void fn_800D8248(J3DTevBlock* self) {
    self->patchTexNo();
    self->patchTevReg();
}
#pragma cplusplus reset

void fn_800D8294(J3DTevBlock1* self) {
    u8* start;

    GDSetCurrOffset(self->mTexNoOffset);
    start = GDGetCurrPointer();
    if (self->mTexNo[0] != 0xFFFF) {
        fn_800C179C(0, &self->mTexNo[0]);
    }
    fn_80040F90(start, GDGetCurrPointer() - start);
}

void fn_800D8300(void) {

}

void fn_800D8304(J3DTevBlock1* self) {
    u8* start;
    J3DTexCoordScaleInfo* scale;

    GDSetCurrOffset(self->mTexNoOffset);
    start = GDGetCurrPointer();
    if (self->mTexNo[0] != 0xFFFF) {
        fn_800C179C(0, &self->mTexNo[0]);
    }
    fn_800D27A8(0, self->mTevOrder[0].mTexCoord, self->mTevOrder[0].mTexMap, self->mTevOrder[0].mColorChan, 0xFF, 0xFF, 0xFF);
    scale = &lbl_80536E3C[self->mTevOrder[0].mTexMap & 7];
    fn_800D18D4(self->mTevOrder[0].mTexCoord, scale->mScaleS, scale->mWrapS == 1, 0, scale->mScaleT, scale->mWrapT == 1, 0);
    fn_80040F90(start, GDGetCurrPointer() - start);
}

#pragma cplusplus on
extern "C" void fn_800D83E8(J3DTevBlock* self) {
    self->patchTexNo();
}
#pragma cplusplus reset

void fn_800D8414(J3DTevBlock2* self) {
    u8* start;
    u32 i;

    GDSetCurrOffset(self->mTexNoOffset);
    start = GDGetCurrPointer();
    for (i = 0; i < 2; i++) {
        if (self->mTexNo[i] != 0xFFFF) {
            fn_800C179C(i, &self->mTexNo[i]);
        }
    }
    fn_80040F90(start, GDGetCurrPointer() - start);
}

#pragma cplusplus on
extern "C" void fn_800D84A8(J3DTevBlock2* self) {
    u8* start;
    u32 i;

    GDSetCurrOffset(self->mTevRegOffset);
    start = GDGetCurrPointer();
    for (i = 0; i < 3; i++) {
        fn_800D2A98(i + 1, self->mTevColor[i]);
    }
    for (i = 0; i < 4; i++) {
        fn_800D2930(i, self->mTevKColor[i]);
    }
    fn_80040F90(start, GDGetCurrPointer() - start);
}

extern "C" void fn_800D8578(J3DTevBlock2* self) {
    u8* start;
    u32 i;

    GDSetCurrOffset(self->mTexNoOffset);
    start = GDGetCurrPointer();
    for (i = 0; i < 2; i++) {
        if (self->mTexNo[i] != 0xFFFF) {
            fn_800C179C(i, &self->mTexNo[i]);
        }
    }
    fn_800D27A8(0, self->mTevOrder[0].mTexCoord, self->mTevOrder[0].mTexMap, self->mTevOrder[0].mColorChan, self->mTevOrder[1].mTexCoord, self->mTevOrder[1].mTexMap, self->mTevOrder[1].mColorChan);
    loadTexCoordScale(self->mTevOrder[0].mTexCoord, &lbl_80536E3C[self->mTevOrder[0].mTexMap & 7]);
    loadTexCoordScale(self->mTevOrder[1].mTexCoord & 7, &lbl_80536E3C[self->mTevOrder[1].mTexMap & 7]);
    fn_80040F90(start, GDGetCurrPointer() - start);
}

extern "C" void fn_800D86D4(J3DTevBlock* self) {
    self->patchTexNo();
    self->patchTevReg();
}

#pragma cplusplus reset

void fn_800D8720(J3DTevBlock4* self) {
    u8* start;
    u32 i;

    GDSetCurrOffset(self->mTexNoOffset);
    start = GDGetCurrPointer();
    for (i = 0; i < 4; i++) {
        if (self->mTexNo[i] != 0xFFFF) {
            fn_800C179C(i, &self->mTexNo[i]);
        }
    }
    fn_80040F90(start, GDGetCurrPointer() - start);
}

#pragma cplusplus on
extern "C" void fn_800D87B4(J3DTevBlock4* self) {
    u8* start;
    u32 i;

    GDSetCurrOffset(self->mTevRegOffset);
    start = GDGetCurrPointer();
    for (i = 0; i < 3; i++) {
        fn_800D2A98(i + 1, self->mTevColor[i]);
    }
    for (i = 0; i < 4; i++) {
        fn_800D2930(i, self->mTevKColor[i]);
    }
    fn_80040F90(start, GDGetCurrPointer() - start);
}

extern "C" void fn_800D8884(J3DTevBlock4* self) {
    u8* start;
    u8 tevStageNum;
    u32 i;

    GDSetCurrOffset(self->mTexNoOffset);
    start = GDGetCurrPointer();
    tevStageNum = self->mTevStageNum;
    for (i = 0; i < 8; i++) {
        if (self->mTexNo[i] != 0xFFFF) {
            fn_800C179C(i, &self->mTexNo[i]);
        }
    }
    for (i = 0; i < tevStageNum; i += 2) {
        u32 next = i + 1;
        loadTevOrder(i, &self->mTevOrder[i], &self->mTevOrder[next]);
        loadTevOrderTexCoordScale(&self->mTevOrder[i]);
        loadTevOrderTexCoordScale(&self->mTevOrder[next]);
    }
    fn_80040F90(start, GDGetCurrPointer() - start);
}

#pragma cplusplus on
extern "C" void fn_800D89F0(J3DTevBlock* self) {
    self->patchTexNo();
    self->patchTevReg();
}
#pragma cplusplus reset

#pragma cplusplus reset

void fn_800D8A3C(J3DTevBlockPatched* self) {
    u8* start;
    u32 i;

    GDSetCurrOffset(self->mTexNoOffset);
    start = GDGetCurrPointer();
    for (i = 0; i < 8; i++) {
        if (self->mTexNo[i] != 0xFFFF) {
            fn_800C179C(i, &self->mTexNo[i]);
        }
    }
    fn_80040F90(start, GDGetCurrPointer() - start);
}

#pragma cplusplus on
extern "C" void fn_800D8AD0(J3DTevBlock16* self) {
    u8* start;
    u32 i;

    GDSetCurrOffset(self->mTevRegOffset);
    start = GDGetCurrPointer();
    for (i = 0; i < 3; i++) {
        fn_800D2A98(i + 1, self->mTevColor[i]);
    }
    for (i = 0; i < 4; i++) {
        fn_800D2930(i, self->mTevKColor[i]);
    }
    fn_80040F90(start, GDGetCurrPointer() - start);
}

extern "C" void fn_800D8BA0(J3DTevBlock16* self) {
    u8* start;
    u8 stageNum;
    u32 i;

    GDSetCurrOffset(self->mTexNoOffset);
    start = GDGetCurrPointer();
    stageNum = self->mTevStageNum;
    for (i = 0; i < 8; i++) {
        if (self->mTexNo[i] != 0xFFFF) {
            fn_800C179C(i, &self->mTexNo[i]);
        }
    }
    for (i = 0; i < stageNum; i += 2) {
        u32 next = i + 1;
        fn_800D27A8(i, self->mTevOrder[i].mTexCoord, self->mTevOrder[i].mTexMap, self->mTevOrder[i].mColorChan, self->mTevOrder[next].mTexCoord, self->mTevOrder[next].mTexMap, self->mTevOrder[next].mColorChan);
        loadTexCoordScale(self->mTevOrder[i].mTexCoord & 7, &lbl_80536E3C[self->mTevOrder[i].mTexMap & 7]);
        loadTexCoordScale(self->mTevOrder[next].mTexCoord & 7, &lbl_80536E3C[self->mTevOrder[next].mTexMap & 7]);
    }
    fn_80040F90(start, GDGetCurrPointer() - start);
}

#pragma cplusplus on
extern "C" void fn_800D8D0C(J3DTevBlock* self) {
    self->patchTexNo();
    self->patchTevReg();
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800D8D58(J3DTevBlock* self, u32 flags) {
    if ((flags >> 16) & 0xF) {
        self->diffTexNo();
    }
    if (flags & 0x04000000) {
        self->diffTevReg();
    }
    if ((flags >> 20) & 0xF) {
        self->diffTevStage();
        if (flags & 0x08000000) {
            self->diffTevStageIndirect();
        }
    }
    if (flags & 0x01000000) {
        self->diffTexCoordScale();
    }
}
#pragma cplusplus reset

void fn_800D8E14(J3DTevBlockPatched* self) {
    u32 i;

    for (i = 0; i < 8; i++) {
        if (self->mTexNo[i] != 0xFFFF) {
            fn_800C179C(i, &self->mTexNo[i]);
        }
    }
}

void fn_800D8E70(J3DTevBlockPatched* self) {
    u8 stageNum = self->mTevStageNum;
    u32 i;

    for (i = 0; i < stageNum; i++) {
        GDWriteBPCmd(*(u32*)&self->mTevStage[i].unk_0x0);
        GDWriteBPCmd(*(u32*)&self->mTevStage[i].unk_0x4);
    }
}

void fn_800D8F78(J3DTevBlockPatched* self) {
    u8 stageNum = self->mTevStageNum;
    u32 i;

    for (i = 0; i < stageNum; i++) {
        GDWriteBPCmd(self->mIndTevStage[i].mInfo | (i + 0x10) << 24);
    }
}

#pragma cplusplus on
extern "C" void fn_800D9020(J3DTevBlockPatched* self) {
    u32 i;

    for (i = 0; i < 3; i++) {
        fn_800D2A98(i + 1, self->mTevColor[i]);
    }
    for (i = 0; i < 4; i++) {
        fn_800D2930(i, self->mTevKColor[i]);
    }
}

#pragma cplusplus reset
void fn_800D90B8(J3DTevBlockPatched* self) {
    u8 stageNum = self->mTevStageNum;
    u32 i;

    for (i = 0; i < stageNum; i += 2) {
        u32 next;

        loadTexCoordScale(self->mTevOrder[i].mTexCoord & 7, &lbl_80536E3C[self->mTevOrder[i].mTexMap & 7]);
        next = i + 1;
        loadTexCoordScale(self->mTevOrder[next].mTexCoord & 7, &lbl_80536E3C[self->mTevOrder[next].mTexMap & 7]);
    }
}
void fn_800D91A4(J3DTevBlock1* self) {
    if (self->mTexNo[0] != 0xFFFF) {
        fn_800C179C(0, &self->mTexNo[0]);
    }
}

#pragma cplusplus reset

void fn_800D91D8(void) {

}

void fn_800D91DC(J3DTevBlock1* self) {
    GDWriteBPCmd(*(u32*)&self->mTevStage[0].unk_0x0);
    GDWriteBPCmd(*(u32*)&self->mTevStage[0].unk_0x4);
}

void fn_800D92CC(J3DTevBlock1* self) {
    GDWriteBPCmd(self->mIndTevStage[0].mInfo | 0x10 << 24);
}

void fn_800D934C(J3DTevBlock1* self) {
    loadTexCoordScale(self->mTevOrder[0].mTexCoord, &lbl_80536E3C[self->mTevOrder[0].mTexMap & 7]);
}

void fn_800D93B4(J3DTevBlock2* self) {
    u32 i;

    for (i = 0; i < 2; i++) {
        if (self->mTexNo[i] != 0xFFFF) {
            fn_800C179C(i, &self->mTexNo[i]);
        }
    }
}

#pragma cplusplus on
extern "C" void fn_800D9410(J3DTevBlock2* self) {
    u32 i;

    for (i = 0; i < 3; i++) {
        fn_800D2A98(i + 1, self->mTevColor[i]);
    }
    for (i = 0; i < 4; i++) {
        fn_800D2930(i, self->mTevKColor[i]);
    }
}

#pragma cplusplus reset
void fn_800D94A8(J3DTevBlock2* self) {
    u8 stageNum = self->mTevStageNum;
    u32 i;

    for (i = 0; i < stageNum; i++) {
        GDWriteBPCmd(*(u32*)&self->mTevStage[i].unk_0x0);
        GDWriteBPCmd(*(u32*)&self->mTevStage[i].unk_0x4);
    }
}

void fn_800D95B0(J3DTevBlock2* self) {
    u8 stageNum = self->mTevStageNum;
    u32 i;

    for (i = 0; i < stageNum; i++) {
        GDWriteBPCmd(self->mIndTevStage[i].mInfo | (i + 0x10) << 24);
    }
}

void fn_800D9658(J3DTevBlock2* self) {
    loadTexCoordScale(self->mTevOrder[0].mTexCoord, &lbl_80536E3C[self->mTevOrder[0].mTexMap & 7]);
    loadTexCoordScale(self->mTevOrder[1].mTexCoord & 7, &lbl_80536E3C[self->mTevOrder[1].mTexMap & 7]);
}

void fn_800D971C(J3DTevBlock4* self) {
    u32 i;

    for (i = 0; i < 4; i++) {
        if (self->mTexNo[i] != 0xFFFF) {
            fn_800C179C(i, &self->mTexNo[i]);
        }
    }
}

#pragma cplusplus on
extern "C" void fn_800D9778(J3DTevBlock4* self) {
    u32 i;

    for (i = 0; i < 3; i++) {
        fn_800D2A98(i + 1, self->mTevColor[i]);
    }
    for (i = 0; i < 4; i++) {
        fn_800D2930(i, self->mTevKColor[i]);
    }
}

#pragma cplusplus reset
void fn_800D9810(J3DTevBlock4* self) {
    u8 stageNum = self->mTevStageNum;
    u32 i;

    for (i = 0; i < stageNum; i++) {
        GDWriteBPCmd(*(u32*)&self->mTevStage[i].unk_0x0);
        GDWriteBPCmd(*(u32*)&self->mTevStage[i].unk_0x4);
    }
}

void fn_800D9918(J3DTevBlock4* self) {
    u8 stageNum = self->mTevStageNum;
    u32 i;

    for (i = 0; i < stageNum; i++) {
        GDWriteBPCmd(self->mIndTevStage[i].mInfo | (i + 0x10) << 24);
    }
}

void fn_800D99C0(J3DTevBlock4* self) {
    u8 stageNum = self->mTevStageNum;
    u32 i;

    for (i = 0; i < stageNum; i += 2) {
        u32 next;

        loadTexCoordScale(self->mTevOrder[i].mTexCoord & 7, &lbl_80536E3C[self->mTevOrder[i].mTexMap & 7]);
        next = i + 1;
        loadTexCoordScale(self->mTevOrder[next].mTexCoord & 7, &lbl_80536E3C[self->mTevOrder[next].mTexMap & 7]);
    }
}

void fn_800D9AAC(J3DTevBlockPatched* self) {
    u32 i;

    for (i = 0; i < 8; i++) {
        if (self->mTexNo[i] != 0xFFFF) {
            fn_800C179C(i, &self->mTexNo[i]);
        }
    }
}

#pragma cplusplus on
extern "C" void fn_800D9B08(J3DTevBlock16* self) {
    u32 i;

    for (i = 0; i < 3; i++) {
        fn_800D2A98(i + 1, self->mTevColor[i]);
    }
    for (i = 0; i < 4; i++) {
        fn_800D2930(i, self->mTevKColor[i]);
    }
}

#pragma cplusplus reset
void fn_800D9BA0(J3DTevBlock16* self) {
    u8 stageNum = self->mTevStageNum;
    u32 i;

    for (i = 0; i < stageNum; i++) {
        GDWriteBPCmd(*(u32*)&self->mTevStage[i].unk_0x0);
        GDWriteBPCmd(*(u32*)&self->mTevStage[i].unk_0x4);
    }
}

#pragma cplusplus reset

void fn_800D9CA8(J3DTevBlock16* self) {
    u8 stageNum = self->mTevStageNum;
    u32 i;

    for (i = 0; i < stageNum; i++) {
        GDWriteBPCmd(self->mIndTevStage[i].mInfo | (i + 0x10) << 24);
    }
}

void fn_800D9D50(J3DTevBlock16* self) {
    u8 stageNum = self->mTevStageNum;
    u32 i;

    for (i = 0; i < stageNum; i += 2) {
        u32 next;

        loadTexCoordScale(self->mTevOrder[i].mTexCoord & 7, &lbl_80536E3C[self->mTevOrder[i].mTexMap & 7]);
        next = i + 1;
        loadTexCoordScale(self->mTevOrder[next].mTexCoord & 7, &lbl_80536E3C[self->mTevOrder[next].mTexMap & 7]);
    }
}

void fn_800D9E3C(J3DTevBlock16* self) {
    u8* start;
    u32 offset;
    u32 i;

    GDSetCurrOffset(self->mTexNoOffset);
    start = GDGetCurrPointer();
    offset = 0;
    for (i = 0; i < 8; i++) {
        if (self->mTexNo[i] != 0xFFFF) {
            GDSetCurrOffset(self->mTexNoOffset + offset);
            fn_800C1954(i, &self->mTexNo[i]);
            offset += 0x14;
            if (lbl_80536C50.mTexture->mpRes[self->mTexNo[i]].indexTexture == 1) {
                offset += 0x23;
            }
        }
    }
    fn_80040F90(start, GDGetCurrPointer() - start);
}

void fn_800D9F10(J3DTevBlock16* self) {
    u8* start;
    u32 offset;
    u32 i;

    GDSetCurrOffset(self->mTexNoOffset);
    start = GDGetCurrPointer();
    offset = 0;
    for (i = 0; i < 8; i++) {
        if (self->mTexNo[i] != 0xFFFF) {
            GDSetCurrOffset(self->mTexNoOffset + offset);
            fn_800C1954(i, &self->mTexNo[i]);
            offset += 0x14;
            if (lbl_80536C50.mTexture->mpRes[self->mTexNo[i]].indexTexture == 1) {
                offset += 0x23;
            }
        }
    }
    fn_80040F90(start, GDGetCurrPointer() - start);
}

void fn_800D9FE4(J3DTevBlock16* self, u32 texNoOffset) {
    u8* start;
    u8* reg;
    u32 i = 0;
    u16 texNo;

    GDSetCurrOffset(texNoOffset);
    start = lbl_8053A760->ptr;
    while (TRUE) {
        reg = lbl_8053A760->ptr;
        if (!fn_800C176C(reg)) {
            break;
        }
        texNo = fn_800C1790(reg);
        fn_800C179C(i, &texNo);
        i++;
    }
    fn_80040F90(start, lbl_8053A760->ptr - start);
}

/* J3DGDSetIndTexMtx */
void fn_800D21E8(s32 mtxId, const f32 (*offsetMtx)[3], s8 scaleExp);
/* J3DGDSetIndTexOrder */
void fn_800D25B0(u32 indStageNum, s32 texCoord0, s32 texMap0, s32 texCoord1, s32 texMap1, s32 texCoord2, s32 texMap2,
                 s32 texCoord3, s32 texMap3);

/* J3DIndBlockFull::diff */
void fn_800DA080(J3DIndBlockFull* self) {
    u8 stageNum = self->mIndTexStageNum;
    u32 i;

    for (i = 0; i < stageNum; i++) {
        fn_800D21E8(i + 1, self->mIndTexMtx[i].mOffsetMtx, self->mIndTexMtx[i].mScaleExp);
    }
    for (i = 0; i < stageNum; i += 2) {
        fn_800D24C0(i, self->mIndTexCoordScale[i].mScaleS, self->mIndTexCoordScale[i].mScaleT,
                    self->mIndTexCoordScale[i + 1].mScaleS, self->mIndTexCoordScale[i + 1].mScaleT);
    }
    loadTexCoordScale(self->mIndTexOrder[0].mCoord, &lbl_80536E3C[self->mIndTexOrder[0].mMap & 7]);
    loadTexCoordScale(self->mIndTexOrder[1].mCoord, &lbl_80536E3C[self->mIndTexOrder[1].mMap & 7]);
    loadTexCoordScale(self->mIndTexOrder[2].mCoord, &lbl_80536E3C[self->mIndTexOrder[2].mMap & 7]);
    loadTexCoordScale(self->mIndTexOrder[3].mCoord, &lbl_80536E3C[self->mIndTexOrder[3].mMap & 7]);
    fn_800D25B0(stageNum, self->mIndTexOrder[0].mCoord, self->mIndTexOrder[0].mMap, self->mIndTexOrder[1].mCoord,
                self->mIndTexOrder[1].mMap, self->mIndTexOrder[2].mCoord, self->mIndTexOrder[2].mMap,
                self->mIndTexOrder[3].mCoord, self->mIndTexOrder[3].mMap);
}

void fn_800DA280(J3DIndBlockFull* self, u32 flags) {
    if (flags & 0x08000000) {
        u8 stageNum = self->mIndTexStageNum;

        fn_800D21E8(1, self->mIndTexMtx[0].mOffsetMtx, self->mIndTexMtx[0].mScaleExp);
        fn_800D24C0(0, self->mIndTexCoordScale[0].mScaleS, self->mIndTexCoordScale[0].mScaleT,
                    self->mIndTexCoordScale[1].mScaleS, self->mIndTexCoordScale[1].mScaleT);
        loadTexCoordScale(self->mIndTexOrder[0].mCoord, &lbl_80536E3C[self->mIndTexOrder[0].mMap & 7]);
        fn_800D25B0(stageNum, self->mIndTexOrder[0].mCoord, self->mIndTexOrder[0].mMap, self->mIndTexOrder[1].mCoord,
                    self->mIndTexOrder[1].mMap, self->mIndTexOrder[2].mCoord, self->mIndTexOrder[2].mMap,
                    self->mIndTexOrder[3].mCoord, self->mIndTexOrder[3].mMap);
    }
}

void fn_800DA35C(void) {
    GDOverflowCheck(30);
    GDWriteBPCmd(0xF33F0000); /* alpha compare: always, always */
    GDWriteBPCmd(0xFE00FFE3);
    GDWriteBPCmd(0x41003100); /* blend mode: none, one, zero, copy */
    GDWriteBPCmd(0x40000017); /* Z mode: enabled, less or equal, update */
    GDWriteBPCmd(0xFE000040);
    GDWriteBPCmd(0x43000040); /* Z compare before texturing */
}

void fn_800DA624(void) {
    GDOverflowCheck(30);
    GDWriteBPCmd(0xF31EFF80); /* alpha compare: >= 0x80 and <= 0xFF */
    GDWriteBPCmd(0xFE00FFE3);
    GDWriteBPCmd(0x41003100); /* blend mode: none, one, zero, copy */
    GDWriteBPCmd(0x40000017); /* Z mode: enabled, less or equal, update */
    GDWriteBPCmd(0xFE000040);
    GDWriteBPCmd(0x43000000); /* Z compare after texturing */
}

void fn_800DA8F8(void) {
    GDOverflowCheck(30);
    GDWriteBPCmd(0xF33F0000); /* alpha compare: always, always */
    GDWriteBPCmd(0xFE00FFE3);
    GDWriteBPCmd(0x410034A1); /* blend mode: blend, source alpha, inverse source alpha, copy */
    GDWriteBPCmd(0x40000007); /* Z mode: enabled, less or equal, no update */
    GDWriteBPCmd(0xFE000040);
    GDWriteBPCmd(0x43000040); /* Z compare before texturing */
}

#pragma cplusplus on
extern "C" void fn_800DB068(J3DPEBlockFogOff* self) {
    GDOverflowCheck(0xF);
    loadBlend(&self->mBlend, self->mDither);
    loadZMode(&self->mZMode);
}
#pragma cplusplus reset
void fn_800DB844(J3DPEBlockFull* self) {
    u8* start;

    GDSetCurrOffset(self->mFogOffset);
    GDOverflowCheck(0x37);
    start = GDGetCurrPointer();
    fn_800D2CCC(self->mFog.mType, self->mFog.mStartZ, self->mFog.mEndZ, self->mFog.mNearZ, self->mFog.mFarZ, self->mFog.mColor);
    fn_800D302C(self->mFog.mAdjEnable, self->mFog.mCenter, self->mFog.mFogAdjTable);
    fn_80040F90(start, GDGetCurrPointer() - start);
}

void fn_800DB8F4(J3DPEBlockFull* self) {
    GDOverflowCheck(0x37);
    fn_800D2CCC(self->mFog.mType, self->mFog.mStartZ, self->mFog.mEndZ, self->mFog.mNearZ, self->mFog.mFarZ, self->mFog.mColor);
    fn_800D302C(self->mFog.mAdjEnable, self->mFog.mCenter, self->mFog.mFogAdjTable);
}

#pragma cplusplus on
/* J3DPEBlockFull::diffBlend */
extern "C" void fn_800DB96C(J3DPEBlockFull* self) {
    GDOverflowCheck(0xF);
    loadBlend(&self->mBlend, self->mDither);
    J3DGDSetZMode(self->mZMode.getCompareEnable(), self->mZMode.getFunc(), self->mZMode.getUpdateEnable());
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800DBC64(J3DPEBlock* self, u32 flags) {
    if (flags & 0x10000000) {
        self->diffFog();
    }
    if (flags & 0x20000000) {
        self->diffBlend();
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800DBCCC(J3DColorBlockLightOff* self, J3DColorBlock* block) {
    u32 i;

    self->mColorChanNum = block->getColorChanNum();
    for (i = 0; i < 2; i++) {
        self->mMatColor[i] = *block->getMatColor(i);
    }
    for (i = 0; i < 4; i++) {
        self->mColorChan[i] = *block->getColorChan(i);
    }
}

#pragma cplusplus on
extern "C" void fn_800DBDB0(J3DColorBlockAmbientOn* self, J3DColorBlock* block) {
    u32 i;

    self->mColorChanNum = block->getColorChanNum();
    for (i = 0; i < 2; i++) {
        self->mMatColor[i] = *block->getMatColor(i);
    }
    for (i = 0; i < 4; i++) {
        self->mColorChan[i] = *block->getColorChan(i);
    }
    for (i = 0; i < 2; i++) {
        if (block->getAmbColor(i) != NULL) {
            self->mAmbColor[i] = *block->getAmbColor(i);
        }
    }
}

#pragma cplusplus on
extern "C" void fn_800DBF04(J3DColorBlockLightOn* self, J3DColorBlock* block) {
    u32 i;

    self->mColorChanNum = block->getColorChanNum();
    for (i = 0; i < 2; i++) {
        self->mMatColor[i] = *block->getMatColor(i);
    }
    for (i = 0; i < 4; i++) {
        self->mColorChan[i] = *block->getColorChan(i);
    }
    for (i = 0; i < 2; i++) {
        if (block->getAmbColor(i) != NULL) {
            self->mAmbColor[i] = *block->getAmbColor(i);
        }
    }
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800DC058(J3DTexGenBlockBasic* self, J3DTexGenBlock* block) {
    u32 i;

    self->mTexGenNum = block->getTexGenNum();
    for (i = 0; i < 8; i++) {
        *(u32*)&self->mTexCoord[i] = *(const u32*)block->getTexCoord(i);
    }
    for (i = 0; i < 8; i++) {
        if (block->getTexMtx(i) != NULL && self->mTexMtx[i] != NULL) {
            memcpy(self->mTexMtx[i], block->getTexMtx(i), sizeof(J3DTexMtx));
            fn_80040F90(self->mTexMtx[i], sizeof(J3DTexMtx));
        }
    }
}

#pragma cplusplus on
extern "C" void fn_800DC164(J3DTexGenBlockBasic* self, J3DTexGenBlock* block) {
    u32 i;

    self->mTexGenNum = block->getTexGenNum();
    for (i = 0; i < 4; i++) {
        *(u32*)&self->mTexCoord[i] = *(const u32*)block->getTexCoord(i);
    }
    for (i = 0; i < 4; i++) {
        if (block->getTexMtx(i) != NULL && self->mTexMtx[i] != NULL) {
            memcpy(self->mTexMtx[i], block->getTexMtx(i), sizeof(J3DTexMtx));
            fn_80040F90(self->mTexMtx[i], sizeof(J3DTexMtx));
        }
    }
    fn_800E49BC(&self->mNBTScale, block->getNBTScale());
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800DC290(J3DTexGenBlockBasic* self, J3DTexGenBlock* block) {
    u32 i;

    self->mTexGenNum = block->getTexGenNum();
    for (i = 0; i < 8; i++) {
        *(u32*)&self->mTexCoord[i] = *(const u32*)block->getTexCoord(i);
    }
    for (i = 0; i < 8; i++) {
        if (block->getTexMtx(i) != NULL && self->mTexMtx[i] != NULL) {
            memcpy(self->mTexMtx[i], block->getTexMtx(i), sizeof(J3DTexMtx));
            fn_80040F90(self->mTexMtx[i], sizeof(J3DTexMtx));
        }
    }
    fn_800E49BC(&self->mNBTScale, block->getNBTScale());
}

#pragma cplusplus on
extern "C" void fn_800DC3BC(J3DTevBlockPatched* self, J3DTevBlock* block) {
    self->mTevStageNum = block->getTevStageNum();
    for (u32 i = 0; i < 8; i++) {
        self->mTexNo[i] = block->getTexNo(i);
    }
    for (u32 i = 0; i < 4; i++) {
        self->mTevColor[i] = *block->getTevColor(i);
    }
    for (u32 i = 0; i < 4; i++) {
        self->mTevKColor[i] = *block->getTevKColor(i);
    }
    for (u32 i = 0; i < 8; i++) {
        J3DTevStage_copy(&self->mTevStage[i], block->getTevStage(i));
        self->mIndTevStage[i] = *block->getIndTevStage(i);
    }
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
extern "C" u32 fn_800469C4(const Mtx src, Mtx inv);                /* PSMTXInverse */
extern "C" void fn_800C1414(J3DTexMtx* self, const f32 mtx[3][4]); /* J3DTexMtx::calc */
extern "C" const f32 lbl_80463414[3][4];                           /* j3dDefaultMtx */

/* J3DTevBlock1::reset */
extern "C" void fn_800DC574(J3DTevBlock1* self, J3DTevBlock* block) {
    self->mTexNo[0] = block->getTexNo(0);
    *(u32*)&self->mTevOrder[0] = *(const u32*)block->getTevOrder(0);
    J3DTevStage_copy(&self->mTevStage[0], block->getTevStage(0));
    self->mIndTevStage[0] = *block->getIndTevStage(0);
}

#pragma cplusplus on
extern "C" void fn_800DC64C(J3DTevBlock2* self, J3DTevBlock* block) {
    self->mTevStageNum = block->getTevStageNum();
    self->mTexNo[0] = block->getTexNo(0);
    self->mTexNo[1] = block->getTexNo(1);
    J3DTevStage_copy(&self->mTevStage[0], block->getTevStage(0));
    J3DTevStage_copy(&self->mTevStage[1], block->getTevStage(1));
    self->mIndTevStage[0] = *block->getIndTevStage(0);
    self->mIndTevStage[1] = *block->getIndTevStage(1);
    *(u32*)&self->mTevOrder[0] = *(const u32*)block->getTevOrder(0);
    *(u32*)&self->mTevOrder[1] = *(const u32*)block->getTevOrder(1);
    self->mTevKColorSel[0] = block->getTevKColorSel(0);
    self->mTevKColorSel[1] = block->getTevKColorSel(1);
    self->mTevKAlphaSel[0] = block->getTevKAlphaSel(0);
    self->mTevKAlphaSel[1] = block->getTevKAlphaSel(1);
    for (u32 i = 0; i < 4; i++) {
        self->mTevColor[i] = *block->getTevColor(i);
    }
    for (u32 i = 0; i < 4; i++) {
        self->mTevKColor[i] = *block->getTevKColor(i);
    }
    for (u32 i = 0; i < 4; i++) {
        self->mTevSwapModeTable[i] = *block->getTevSwapModeTable(i);
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800DCDD4(J3DTevBlock16* self, J3DTevBlock* block) {
    self->mTevStageNum = block->getTevStageNum();
    for (u32 i = 0; i < 8; i++) {
        self->mTexNo[i] = block->getTexNo(i);
    }
    for (u32 i = 0; i < 16; i++) {
        *(u32*)&self->mTevOrder[i] = *(const u32*)block->getTevOrder(i);
    }
    for (u32 i = 0; i < 16; i++) {
        J3DTevStage_copy(&self->mTevStage[i], block->getTevStage(i));
        self->mIndTevStage[i] = *block->getIndTevStage(i);
    }
    for (u32 i = 0; i < 4; i++) {
        self->mTevColor[i] = *block->getTevColor(i);
    }
    for (u32 i = 0; i < 4; i++) {
        self->mTevKColor[i] = *block->getTevKColor(i);
    }
    for (u32 i = 0; i < 16; i++) {
        self->mTevKColorSel[i] = block->getTevKColorSel(i);
    }
    for (u32 i = 0; i < 16; i++) {
        self->mTevKAlphaSel[i] = block->getTevKAlphaSel(i);
    }
    for (u32 i = 0; i < 4; i++) {
        self->mTevSwapModeTable[i] = *block->getTevSwapModeTable(i);
    }
}
#pragma cplusplus reset

/* J3DIndBlockFull::reset */
extern "C" void fn_800DD040(J3DIndBlockFull* self, J3DIndBlock* block) {
    u32 i;

    self->mIndTexStageNum = block->getIndTexStageNum();
    for (i = 0; i < 4; i++) {
        *(u32*)&self->mIndTexOrder[i] = *(const u32*)block->getIndTexOrder(i);
    }
    for (i = 0; i < 3; i++) {
        fn_800E48EC(&self->mIndTexMtx[i], block->getIndTexMtx(i));
    }
    for (i = 0; i < 4; i++) {
        *(u32*)&self->mIndTexCoordScale[i] = *(const u32*)block->getIndTexCoordScale(i);
    }
}

/* J3DPEBlockFogOff::reset */
extern "C" void fn_800DD148(J3DPEBlockFogOff* self, J3DPEBlock* block) {
    switch (block->getType()) {
    case 'PEFG':
    case 'PEFL':
        self->mAlphaComp = *block->getAlphaComp();
        *(u32*)&self->mBlend = *(const u32*)block->getBlend();
        self->mZMode = *block->getZMode();
        self->mZCompLoc = block->getZCompLoc();
        break;
    }
}

extern "C" void fn_800DD230(J3DPEBlockFull* self, J3DPEBlock* block) {
    if (block->getFog() != NULL) {
        fn_800E4910(&self->mFog, block->getFog());
    }
    switch (block->getType()) {
    case 'PEFG':
    case 'PEFL':
        self->mAlphaComp = *block->getAlphaComp();
        *(u32*)&self->mBlend = *(const u32*)block->getBlend();
        self->mZMode = *block->getZMode();
        self->mZCompLoc = block->getZCompLoc();
        break;
    }
}

#pragma cplusplus on
extern "C" void fn_800DD354(J3DTexGenBlockBasic* self, const Mtx modelMtx) {
    Mtx mtx;

    for (s32 i = 0; i < 8; i++) {
        if (self->mTexMtx[i] != NULL) {
            u32 mode = ((J3DTexMtx*)self->mTexMtx[i])->mInfo & 0x3F;
            self->mTexCoord[i].mTexMtxReg = self->mTexCoord[i].mTexGenMtx;
            switch (mode) {
            case 1:
            case 6:
            case 7:
                if (!(lbl_80536C50.mFlags & 8)) {
                    fn_800468F8(lbl_80536C50.mViewMtx, modelMtx, mtx);
                } else {
                    fn_800468C4(lbl_80536C50.mViewMtx, mtx);
                }
                mtx[0][3] = 0.0f;
                mtx[1][3] = 0.0f;
                mtx[2][3] = 0.0f;
                fn_800C1108((J3DTexMtx*)self->mTexMtx[i], mtx);
                break;
            case 2:
            case 8:
                if (!(lbl_80536C50.mFlags & 4)) {
                    fn_800C1108((J3DTexMtx*)self->mTexMtx[i], modelMtx);
                } else {
                    fn_800C1108((J3DTexMtx*)self->mTexMtx[i], lbl_80463414);
                }
                break;
            case 3:
            case 9:
                if (!(lbl_80536C50.mFlags & 4)) {
                    fn_800468F8(lbl_80536C50.mViewMtx, modelMtx, mtx);
                    fn_800C1108((J3DTexMtx*)self->mTexMtx[i], mtx);
                } else {
                    fn_800C1108((J3DTexMtx*)self->mTexMtx[i], lbl_80536C50.mViewMtx);
                }
                break;
            case 5:
            case 10:
            case 11:
                if (!(lbl_80536C50.mFlags & 8)) {
                    fn_800468C4(modelMtx, mtx);
                    mtx[0][3] = 0.0f;
                    mtx[1][3] = 0.0f;
                    mtx[2][3] = 0.0f;
                    fn_800C1108((J3DTexMtx*)self->mTexMtx[i], mtx);
                } else {
                    fn_800C1108((J3DTexMtx*)self->mTexMtx[i], lbl_80463414);
                }
                break;
            default:
                fn_800C1108((J3DTexMtx*)self->mTexMtx[i], lbl_80463414);
                break;
            }
        }
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800DD504(J3DTexGenBlockBasic* self, const Mtx modelMtx) {
    Mtx mtx;

    for (s32 i = 0; i < 8; i++) {
        if (self->mTexMtx[i] != NULL) {
            u32 mode = ((J3DTexMtx*)self->mTexMtx[i])->mInfo & 0x3F;
            self->mTexCoord[i].mTexMtxReg = self->mTexCoord[i].mTexGenMtx;
            switch (mode) {
            case 1:
            case 6:
            case 7:
                fn_800C1108((J3DTexMtx*)self->mTexMtx[i], lbl_80463414);
                break;
            case 2:
            case 8:
                if (!(lbl_80536C50.mFlags & 4)) {
                    fn_800C1108((J3DTexMtx*)self->mTexMtx[i], modelMtx);
                } else {
                    fn_800C1108((J3DTexMtx*)self->mTexMtx[i], lbl_80463414);
                }
                break;
            case 3:
            case 9:
                fn_800C1108((J3DTexMtx*)self->mTexMtx[i], lbl_80463414);
                break;
            case 5:
            case 10:
            case 11:
                if (!(lbl_80536C50.mFlags & 8)) {
                    fn_800468C4(modelMtx, mtx);
                    mtx[0][3] = 0.0f;
                    mtx[1][3] = 0.0f;
                    mtx[2][3] = 0.0f;
                    fn_800C1108((J3DTexMtx*)self->mTexMtx[i], mtx);
                } else {
                    fn_800C1108((J3DTexMtx*)self->mTexMtx[i], lbl_80463414);
                }
                break;
            default:
                fn_800C1108((J3DTexMtx*)self->mTexMtx[i], lbl_80463414);
                break;
            }
        }
    }
}

#pragma cplusplus on
extern "C" void fn_800DD644(J3DTexGenBlockBasic* self) {
    for (s32 i = 0; i < 8; i++) {
        if (self->mTexMtx[i] != NULL) {
            u32 mode = ((J3DTexMtx*)self->mTexMtx[i])->mInfo & 0x3F;
            self->mTexCoord[i].mTexMtxReg = self->mTexCoord[i].mTexGenMtx;
            switch (mode) {
            case 1:
            case 6:
            case 7:
                self->mTexCoord[i].mTexMtxReg = 0x1E; /* GX_TEXMTX0 */
                fn_800C1414((J3DTexMtx*)self->mTexMtx[i], lbl_80463414);
                break;
            case 2:
            case 8: {
                Mtx invViewMtx;
                fn_800469C4(lbl_80536C50.mViewMtx, invViewMtx);
                self->mTexCoord[i].mTexMtxReg = 0; /* GX_PNMTX0 */
                fn_800C1414((J3DTexMtx*)self->mTexMtx[i], invViewMtx);
                break;
            }
            case 3:
            case 9:
                self->mTexCoord[i].mTexMtxReg = 0; /* GX_PNMTX0 */
                fn_800C1414((J3DTexMtx*)self->mTexMtx[i], lbl_80463414);
                break;
            case 5:
            case 10:
            case 11: {
                Mtx invViewMtx;
                fn_800469C4(lbl_80536C50.mViewMtx, invViewMtx);
                invViewMtx[0][3] = 0.0f;
                invViewMtx[1][3] = 0.0f;
                invViewMtx[2][3] = 0.0f;
                self->mTexCoord[i].mTexMtxReg = 0x1E; /* GX_TEXMTX0 */
                fn_800C1414((J3DTexMtx*)self->mTexMtx[i], invViewMtx);
                break;
            }
            default:
                self->mTexCoord[i].mTexMtxReg = 0x3C; /* GX_IDENTITY */
                fn_800C1414((J3DTexMtx*)self->mTexMtx[i], lbl_80463414);
                break;
            }
        }
    }
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800DD784(J3DTexGenBlockBasic* self) {
    for (s32 i = 0; i < 8; i++) {
        if (self->mTexMtx[i] != NULL) {
            u32 mode = ((J3DTexMtx*)self->mTexMtx[i])->mInfo & 0x3F;
            self->mTexCoord[i].mTexMtxReg = self->mTexCoord[i].mTexGenMtx;
            switch (mode) {
            case 1:
            case 6:
            case 7:
                self->mTexCoord[i].mTexMtxReg = 0x1E; /* GX_TEXMTX0 */
                fn_800C1414((J3DTexMtx*)self->mTexMtx[i], lbl_80463414);
                break;
            case 2:
            case 8:
                self->mTexCoord[i].mTexMtxReg = 0; /* GX_PNMTX0 */
                fn_800C1414((J3DTexMtx*)self->mTexMtx[i], lbl_80463414);
                break;
            case 3:
            case 9:
                self->mTexCoord[i].mTexMtxReg = 0; /* GX_PNMTX0 */
                fn_800C1414((J3DTexMtx*)self->mTexMtx[i], lbl_80463414);
                break;
            case 5:
            case 10:
            case 11:
                self->mTexCoord[i].mTexMtxReg = 0x1E; /* GX_TEXMTX0 */
                fn_800C1414((J3DTexMtx*)self->mTexMtx[i], lbl_80463414);
                break;
            default:
                self->mTexCoord[i].mTexMtxReg = 0x3C; /* GX_IDENTITY */
                fn_800C1414((J3DTexMtx*)self->mTexMtx[i], lbl_80463414);
                break;
            }
        }
    }
}
#pragma cplusplus reset

#pragma cplusplus reset

u32 fn_800DD89C(void) {
    return 'PEFL';
}

void fn_800DD8A8(J3DPEBlockFull* block, const J3DFog* fog) {
    fn_800E4910(&block->mFog, fog);
}

void fn_800DD8CC(J3DPEBlockFull* block, const J3DFog* fog) {
    fn_800E4910(&block->mFog, fog);
}

s32 fn_800DD8F0(s32 arg0) {
    return arg0 + 4;
}

#pragma cplusplus on
extern "C" void fn_800DD8F8(J3DPEBlockFull* __restrict block, const J3DAlphaComp* __restrict alphaComp) {
    block->mAlphaComp.mID = alphaComp->mID;
    block->mAlphaComp.mRef0 = alphaComp->mRef0;
    block->mAlphaComp.mRef1 = alphaComp->mRef1;
}

extern "C" void fn_800DD914(J3DPEBlockFull* __restrict block, const J3DAlphaComp* __restrict alphaComp) {
    block->mAlphaComp.mID = alphaComp->mID;
    block->mAlphaComp.mRef0 = alphaComp->mRef0;
    block->mAlphaComp.mRef1 = alphaComp->mRef1;
}

#pragma cplusplus reset

J3DAlphaComp* fn_800DD930(J3DPEBlockFull* block) {
    return &block->mAlphaComp;
}

void fn_800DD938(J3DPEBlockFull* block, const J3DBlendInfo* blend) {
    *(u32*)&block->mBlend = *(const u32*)blend;
}

void fn_800DD944(void *arg0, s32 *arg1) {
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) *arg1;
}

J3DBlendInfo* fn_800DD950(J3DPEBlockFull* block) {
    return &block->mBlend;
}

void fn_800DD958(J3DPEBlockFull* block, const J3DZMode* zMode) {
    block->mZMode = *zMode;
}

void fn_800DD964(void *arg0, u16 *arg1) {
    M2C_FIELD(arg0, u16 *, 0x38) = (u16) *arg1;
}

s32 fn_800DD970(s32 arg0) {
    return arg0 + 0x38;
}

void fn_800DD978(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0x3A) = arg1;
}

void fn_800DD980(J3DPEBlockFull* block, const u8* zCompLoc) {
    block->mZCompLoc = *zCompLoc;
}

u8 fn_800DD98C(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x3A);
}

void fn_800DD994(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0x3B) = arg1;
}

void fn_800DD99C(J3DPEBlockFull* block, const u8* dither) {
    block->mDither = *dither;
}

u8 fn_800DD9A8(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x3B);
}

s32 fn_800DD9B0(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x3C);
}

void fn_800DD9B8(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x3C) = arg1;
}

extern u8 lbl_8049AFD8[];
HandlerTable* fn_800DD9C0(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049AFD8;
        if (self != NULL) {
            self->vtable = lbl_8049A4D0;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus on
extern "C" void fn_800DDA1C(J3DPEBlock* self, u32 flags) {
    if (flags & 0x20000000) {
        self->diffBlend();
    }
}
#pragma cplusplus reset

u32 fn_800DDA50(void) {
    return 'PEFG';
}

#pragma cplusplus on
extern "C" void fn_800DDA5C(J3DPEBlockFogOff* __restrict block, const J3DAlphaComp* __restrict alphaComp) {
    block->mAlphaComp.mID = alphaComp->mID;
    block->mAlphaComp.mRef0 = alphaComp->mRef0;
    block->mAlphaComp.mRef1 = alphaComp->mRef1;
}

extern "C" void fn_800DDA78(J3DPEBlockFogOff* __restrict block, const J3DAlphaComp* __restrict alphaComp) {
    block->mAlphaComp.mID = alphaComp->mID;
    block->mAlphaComp.mRef0 = alphaComp->mRef0;
    block->mAlphaComp.mRef1 = alphaComp->mRef1;
}

extern "C" J3DAlphaComp* fn_800DDA94(J3DPEBlockFogOff* block) {
    return &block->mAlphaComp;
}

#pragma cplusplus reset

void fn_800DDA9C(J3DPEBlockFogOff* block, const J3DBlendInfo* blend) {
    *(u32*)&block->mBlend = *(const u32*)blend;
}

void fn_800DDAA8(void *arg0, s32 *arg1) {
    M2C_FIELD(arg0, s32 *, 8) = (s32) *arg1;
}

J3DBlendInfo* fn_800DDAB4(J3DPEBlockFogOff* block) {
    return &block->mBlend;
}

void fn_800DDABC(J3DPEBlockFogOff* block, const J3DZMode* zMode) {
    block->mZMode = *zMode;
}

void fn_800DDAC8(void *arg0, u16 *arg1) {
    M2C_FIELD(arg0, u16 *, 0xC) = (u16) *arg1;
}

J3DZMode* fn_800DDAD4(J3DPEBlockFogOff* block) {
    return &block->mZMode;
}

void fn_800DDADC(J3DPEBlockFogOff* block, u8 zCompLoc) {
    block->mZCompLoc = zCompLoc;
}

void fn_800DDAE4(J3DPEBlockFogOff* block, const u8* zCompLoc) {
    block->mZCompLoc = *zCompLoc;
}

u8 fn_800DDAF0(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0xE);
}

void fn_800DDAF8(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0xF) = arg1;
}

void fn_800DDB00(J3DPEBlockFogOff* block, const u8* dither) {
    block->mDither = *dither;
}

u8 fn_800DDB0C(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0xF);
}

extern u8 lbl_8049B054[];
HandlerTable* fn_800DDB14(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049B054;
        if (self != NULL) {
            self->vtable = lbl_8049A4D0;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_800DDB70(J3DTevBlock16* self) {
    u32 i = 0;
    u8* start;
    u8* reg;
    u16 texNo;

    GDSetCurrOffset(self->mTexNoOffset);
    start = lbl_8053A760->ptr;
    while (TRUE) {
        reg = lbl_8053A760->ptr;
        if (!fn_800C176C(reg)) {
            break;
        }
        texNo = fn_800C1790(reg);
        fn_800C179C(i, &texNo);
        i++;
    }
    fn_80040F90(start, lbl_8053A760->ptr - start);
}

s32 fn_800DDC10(void) {
    return 0x54563136;
}

void fn_800DDC1C(J3DTevBlock16* block, u32 idx, u16 texNo) {
    block->mTexNo[idx] = texNo;
}

void fn_800DDC2C(J3DTevBlock16* block, u32 idx, const u16* texNo) {
    block->mTexNo[idx] = *texNo;
}

u16 fn_800DDC40(J3DTevBlock16* block, u32 idx) {
    return block->mTexNo[idx];
}

void fn_800DDC50(J3DTevBlock16* block, u32 idx, const J3DTevOrder* order) {
    *(u32*)&block->mTevOrder[idx] = *(const u32*)order;
}

void fn_800DDC64(J3DTevBlock16* block, u32 idx, const J3DTevOrder* order) {
    *(u32*)&block->mTevOrder[idx] = *(const u32*)order;
}

J3DTevOrder* fn_800DDC78(J3DTevBlock16* block, u32 idx) {
    return &block->mTevOrder[idx];
}

#pragma cplusplus on
extern "C" void fn_800DDC8C(J3DTevBlock16* __restrict block, u32 idx, const J3DGXColorS10* __restrict color) {
    block->mTevColor[idx] = *color;
}

extern "C" void fn_800DDCB8(J3DTevBlock16* __restrict block, u32 idx, const J3DGXColorS10* __restrict color) {
    block->mTevColor[idx] = *color;
}

#pragma cplusplus reset
struct J3DGXColorS10* fn_800DDCE4(J3DTevBlock16* block, u32 idx) {
    return &block->mTevColor[idx];
}

#pragma cplusplus on
extern "C" void fn_800DDCF8(J3DTevBlock16* __restrict block, u32 idx, const J3DGXColor* __restrict color) {
    block->mTevKColor[idx] = *color;
}

extern "C" void fn_800DDD24(J3DTevBlock16* __restrict block, u32 idx, const J3DGXColor* __restrict color) {
    block->mTevKColor[idx] = *color;
}

extern "C" J3DGXColor* fn_800DDD50(J3DTevBlock16* block, u32 idx) {
    return &block->mTevKColor[idx];
}

extern "C" void fn_800DDD64(J3DTevBlock16* block, u32 idx, u8 sel) {
    block->mTevKColorSel[idx] = sel;
}

extern "C" void fn_800DDD70(J3DTevBlock16* block, u32 idx, const u8* sel) {
    block->mTevKColorSel[idx] = *sel;
}

extern "C" u8 fn_800DDD80(J3DTevBlock16* block, u32 idx) {
    return block->mTevKColorSel[idx];
}

extern "C" void fn_800DDD8C(J3DTevBlock16* block, u32 idx, u8 sel) {
    block->mTevKAlphaSel[idx] = sel;
}

extern "C" void fn_800DDD98(J3DTevBlock16* block, u32 idx, const u8* sel) {
    block->mTevKAlphaSel[idx] = *sel;
}

extern "C" u8 fn_800DDDA8(J3DTevBlock16* block, u32 idx) {
    return block->mTevKAlphaSel[idx];
}

#pragma cplusplus reset

void fn_800DDDB4(J3DTevBlock16* block, u8 stageNum) {
    block->mTevStageNum = stageNum;
}

void fn_800DDDBC(J3DTevBlock16* block, const u8* stageNum) {
    block->mTevStageNum = *stageNum;
}

u8 fn_800DDDC8(J3DTevBlock16* block) {
    return block->mTevStageNum;
}

void fn_800DDDD0(J3DTevBlock16* __restrict block, u32 idx, const J3DTevStage* __restrict stage) {
    block->mTevStage[idx].mTevColorOp = stage->mTevColorOp;
    block->mTevStage[idx].mTevColorAB = stage->mTevColorAB;
    block->mTevStage[idx].mTevColorCD = stage->mTevColorCD;
    block->mTevStage[idx].mTevAlphaOp = stage->mTevAlphaOp;
    block->mTevStage[idx].mTevAlphaAB = stage->mTevAlphaAB;
    block->mTevStage[idx].mTevSwapModeInfo = stage->mTevSwapModeInfo;
}

void fn_800DDE0C(J3DTevBlock16* __restrict block, u32 idx, const J3DTevStage* __restrict stage) {
    block->mTevStage[idx].mTevColorOp = stage->mTevColorOp;
    block->mTevStage[idx].mTevColorAB = stage->mTevColorAB;
    block->mTevStage[idx].mTevColorCD = stage->mTevColorCD;
    block->mTevStage[idx].mTevAlphaOp = stage->mTevAlphaOp;
    block->mTevStage[idx].mTevAlphaAB = stage->mTevAlphaAB;
    block->mTevStage[idx].mTevSwapModeInfo = stage->mTevSwapModeInfo;
}

J3DTevStage* fn_800DDE48(J3DTevBlock16* block, u32 idx) {
    return &block->mTevStage[idx];
}

void fn_800DDE5C(J3DTevBlock16* __restrict block, u32 idx, const J3DTevSwapModeInfo* __restrict info) {
    block->mTevStage[idx].mTevSwapModeInfo = (block->mTevStage[idx].mTevSwapModeInfo & ~0xC) | (info->mTexSel << 2);
    block->mTevStage[idx].mTevSwapModeInfo = (block->mTevStage[idx].mTevSwapModeInfo & ~3) | info->mRasSel;
}

void fn_800DDE94(J3DTevBlock16* __restrict block, u32 idx, const J3DTevSwapModeInfo* __restrict info) {
    block->mTevStage[idx].mTevSwapModeInfo = (block->mTevStage[idx].mTevSwapModeInfo & ~0xC) | (info->mTexSel << 2);
    block->mTevStage[idx].mTevSwapModeInfo = (block->mTevStage[idx].mTevSwapModeInfo & ~3) | info->mRasSel;
}

void fn_800DDECC(J3DTevBlock16* block, u32 idx, const J3DTevSwapModeTable* table) {
    block->mTevSwapModeTable[idx].mIdx = table->mIdx;
}

void fn_800DDEDC(J3DTevBlock16* block, u32 idx, const J3DTevSwapModeTable* table) {
    block->mTevSwapModeTable[idx].mIdx = table->mIdx;
}

J3DTevSwapModeTable* fn_800DDEEC(J3DTevBlock16* block, u32 idx) {
    return &block->mTevSwapModeTable[idx];
}

#pragma cplusplus on
extern "C" void fn_800DDEFC(J3DTevBlock16* __restrict block, u32 idx, const J3DIndTevStage* __restrict stage) {
    block->mIndTevStage[idx].mInfo = stage->mInfo;
}

extern "C" void fn_800DDF10(J3DTevBlock16* __restrict block, u32 idx, const J3DIndTevStage* __restrict stage) {
    block->mIndTevStage[idx].mInfo = stage->mInfo;
}

#pragma cplusplus reset

s32* fn_800DDF24(UnkStruct_800DDF24* arg0, s32 arg1) {
    return &arg0->unk_0x130[arg1];
}

s32 fn_800DDF38(UnkStruct_800DDF24* arg0) {
    return arg0->unk_0x4;
}

s32 fn_800DDF40(UnkStruct_800DDF24* arg0) {
    return arg0->unk_0x170;
}

void fn_800DDF48(UnkStruct_800DDF24* arg0, s32 arg1) {
    arg0->unk_0x170 = arg1;
}

extern u8 lbl_8049B0D0[];
HandlerTable* fn_800DDF50(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049B0D0;
        if (self != NULL) {
            self->vtable = lbl_8049B930;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_800DDFAC(void) {

}

void fn_800DDFB0(J3DTevBlock16* self) {
    u32 i = 0;
    u8* start;
    u8* reg;
    u16 texNo;

    GDSetCurrOffset(self->mTexNoOffset);
    start = lbl_8053A760->ptr;
    while (TRUE) {
        reg = lbl_8053A760->ptr;
        if (!fn_800C176C(reg)) {
            break;
        }
        texNo = fn_800C1790(reg);
        fn_800C179C(i, &texNo);
        i++;
    }
    fn_80040F90(start, lbl_8053A760->ptr - start);
}

s32 fn_800DE050(void) {
    return 0x54564234;
}

void fn_800DE05C(J3DTevBlock16* block, u32 idx, u16 texNo) {
    block->mTexNo[idx] = texNo;
}

void fn_800DE06C(J3DTevBlock16* block, u32 idx, const u16* texNo) {
    block->mTexNo[idx] = *texNo;
}

u16 fn_800DE080(J3DTevBlock16* block, u32 idx) {
    return block->mTexNo[idx];
}

void fn_800DE090(J3DTevBlock4* block, u32 idx, const J3DTevOrder* order) {
    *(u32*)&block->mTevOrder[idx] = *(const u32*)order;
}

void fn_800DE0A4(J3DTevBlock4* block, u32 idx, const J3DTevOrder* order) {
    *(u32*)&block->mTevOrder[idx] = *(const u32*)order;
}

J3DTevOrder* fn_800DE0B8(J3DTevBlock4* block, u32 idx) {
    return &block->mTevOrder[idx];
}

#pragma cplusplus on
extern "C" void fn_800DE0CC(J3DTevBlock4* __restrict block, u32 idx, const J3DGXColorS10* __restrict color) {
    block->mTevColor[idx] = *color;
}

extern "C" void fn_800DE0F8(J3DTevBlock4* __restrict block, u32 idx, const J3DGXColorS10* __restrict color) {
    block->mTevColor[idx] = *color;
}

#pragma cplusplus reset

struct J3DGXColorS10* fn_800DE124(J3DTevBlock4* block, u32 idx) {
    return &block->mTevColor[idx];
}

#pragma cplusplus on
extern "C" void fn_800DE138(J3DTevBlock4* __restrict block, u32 idx, const J3DGXColor* __restrict color) {
    block->mTevKColor[idx] = *color;
}

extern "C" void fn_800DE164(J3DTevBlock4* __restrict block, u32 idx, const J3DGXColor* __restrict color) {
    block->mTevKColor[idx] = *color;
}

#pragma cplusplus reset

struct J3DGXColor* fn_800DE190(J3DTevBlock4* block, u32 idx) {
    return &block->mTevKColor[idx];
}

void fn_800DE1A4(J3DTevBlock4* block, u32 idx, u8 sel) {
    block->mTevKColorSel[idx] = sel;
}

void fn_800DE1B0(J3DTevBlock4* block, u32 idx, const u8* sel) {
    block->mTevKColorSel[idx] = *sel;
}

u8 fn_800DE1C0(J3DTevBlock4* block, u32 idx) {
    return block->mTevKColorSel[idx];
}

void fn_800DE1CC(J3DTevBlock4* block, u32 idx, u8 sel) {
    block->mTevKAlphaSel[idx] = sel;
}

void fn_800DE1D8(J3DTevBlock4* block, u32 idx, const u8* sel) {
    block->mTevKAlphaSel[idx] = *sel;
}

u8 fn_800DE1E8(J3DTevBlock4* block, u32 idx) {
    return block->mTevKAlphaSel[idx];
}

void fn_800DE1F4(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0x20) = arg1;
}

void fn_800DE1FC(void *arg0, u8 *arg1) {
    M2C_FIELD(arg0, u8 *, 0x20) = (u8) *arg1;
}

u8 fn_800DE208(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x20);
}

#pragma cplusplus on
extern "C" void fn_800DE210(J3DTevBlock4* __restrict block, u32 idx, const J3DTevStage* __restrict stage) {
    block->mTevStage[idx].mTevColorOp = stage->mTevColorOp;
    block->mTevStage[idx].mTevColorAB = stage->mTevColorAB;
    block->mTevStage[idx].mTevColorCD = stage->mTevColorCD;
    block->mTevStage[idx].mTevAlphaOp = stage->mTevAlphaOp;
    block->mTevStage[idx].mTevAlphaAB = stage->mTevAlphaAB;
    block->mTevStage[idx].mTevSwapModeInfo = stage->mTevSwapModeInfo;
}

extern "C" void fn_800DE24C(J3DTevBlock4* __restrict block, u32 idx, const J3DTevStage* __restrict stage) {
    block->mTevStage[idx].mTevColorOp = stage->mTevColorOp;
    block->mTevStage[idx].mTevColorAB = stage->mTevColorAB;
    block->mTevStage[idx].mTevColorCD = stage->mTevColorCD;
    block->mTevStage[idx].mTevAlphaOp = stage->mTevAlphaOp;
    block->mTevStage[idx].mTevAlphaAB = stage->mTevAlphaAB;
    block->mTevStage[idx].mTevSwapModeInfo = stage->mTevSwapModeInfo;
}

#pragma cplusplus reset

J3DTevStage* fn_800DE288(J3DTevBlock4* block, u32 idx) {
    return &block->mTevStage[idx];
}

void fn_800DE29C(J3DTevBlock4* __restrict block, u32 idx, const J3DTevSwapModeInfo* __restrict info) {
    block->mTevStage[idx].mTevSwapModeInfo = (block->mTevStage[idx].mTevSwapModeInfo & ~0x0C) | (info->mTexSel << 2);
    block->mTevStage[idx].mTevSwapModeInfo = (block->mTevStage[idx].mTevSwapModeInfo & ~0x03) | info->mRasSel;
}

void fn_800DE2D4(J3DTevBlock4* __restrict block, u32 idx, const J3DTevSwapModeInfo* __restrict info) {
    block->mTevStage[idx].mTevSwapModeInfo = (block->mTevStage[idx].mTevSwapModeInfo & ~0x0C) | (info->mTexSel << 2);
    block->mTevStage[idx].mTevSwapModeInfo = (block->mTevStage[idx].mTevSwapModeInfo & ~0x03) | info->mRasSel;
}

void fn_800DE30C(J3DTevBlock4* block, u32 idx, const J3DTevSwapModeTable* table) {
    block->mTevSwapModeTable[idx] = *table;
}

void fn_800DE31C(J3DTevBlock4* block, u32 idx, const J3DTevSwapModeTable* table) {
    block->mTevSwapModeTable[idx] = *table;
}

J3DTevSwapModeTable* fn_800DE32C(J3DTevBlock4* block, u32 idx) {
    return &block->mTevSwapModeTable[idx];
}

#pragma cplusplus on
extern "C" void fn_800DE33C(J3DTevBlock4* __restrict block, u32 idx, const J3DIndTevStage* __restrict stage) {
    block->mIndTevStage[idx].mInfo = stage->mInfo;
}

extern "C" void fn_800DE350(J3DTevBlock4* __restrict block, u32 idx, const J3DIndTevStage* __restrict stage) {
    block->mIndTevStage[idx].mInfo = stage->mInfo;
}

#pragma cplusplus reset
J3DIndTevStage* fn_800DE364(J3DTevBlock4* block, u32 idx) {
    return &block->mIndTevStage[idx];
}

s32 fn_800DE378(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 4);
}

s32 fn_800DE380(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x90);
}

void fn_800DE388(J3DTevBlock4* block, u32 offset) {
    block->mTevRegOffset = offset;
}

extern u8 lbl_8049B1AC[];
HandlerTable* fn_800DE390(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049B1AC;
        if (self != NULL) {
            self->vtable = lbl_8049B930;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_800DE3EC(void) {

}

void fn_800DE3F0(J3DTevBlock16* self) {
    u32 i = 0;
    u8* start;
    u8* reg;
    u16 texNo;

    GDSetCurrOffset(self->mTexNoOffset);
    start = lbl_8053A760->ptr;
    while (TRUE) {
        reg = lbl_8053A760->ptr;
        if (!fn_800C176C(reg)) {
            break;
        }
        texNo = fn_800C1790(reg);
        fn_800C179C(i, &texNo);
        i++;
    }
    fn_80040F90(start, lbl_8053A760->ptr - start);
}

s32 fn_800DE490(void) {
    return 0x54564232;
}

void fn_800DE49C(J3DTevBlock2* block, u32 idx, u16 texNo) {
    block->mTexNo[idx] = texNo;
}

void fn_800DE4AC(J3DTevBlock16* block, u32 idx, const u16* texNo) {
    block->mTexNo[idx] = *texNo;
}

u16 fn_800DE4C0(J3DTevBlock16* block, u32 idx) {
    return block->mTexNo[idx];
}

void fn_800DE4D0(J3DTevBlock2* block, u32 idx, const J3DTevOrder* order) {
    *(u32*)&block->mTevOrder[idx] = *(const u32*)order;
}

void fn_800DE4E4(J3DTevBlock2* block, u32 idx, const J3DTevOrder* order) {
    *(u32*)&block->mTevOrder[idx] = *(const u32*)order;
}

J3DTevOrder* fn_800DE4F8(J3DTevBlock2* block, u32 idx) {
    return &block->mTevOrder[idx];
}

#pragma cplusplus on
extern "C" void fn_800DE50C(J3DTevBlock2* __restrict block, u32 idx, const J3DGXColorS10* __restrict color) {
    block->mTevColor[idx] = *color;
}

extern "C" void fn_800DE538(J3DTevBlock2* __restrict block, u32 idx, const J3DGXColorS10* __restrict color) {
    block->mTevColor[idx] = *color;
}

#pragma cplusplus reset

struct J3DGXColorS10* fn_800DE564(J3DTevBlock2* block, u32 idx) {
    return &block->mTevColor[idx];
}

#pragma cplusplus on
extern "C" void fn_800DE578(J3DTevBlock2* __restrict block, u32 idx, const J3DGXColor* __restrict color) {
    block->mTevKColor[idx] = *color;
}

extern "C" void fn_800DE5A4(J3DTevBlock2* __restrict block, u32 idx, const J3DGXColor* __restrict color) {
    block->mTevKColor[idx] = *color;
}

extern "C" J3DGXColor* fn_800DE5D0(J3DTevBlock2* block, u32 idx) {
    return &block->mTevKColor[idx];
}

extern "C" void fn_800DE5E4(J3DTevBlock2* block, u32 idx, u8 sel) {
    block->mTevKColorSel[idx] = sel;
}

extern "C" void fn_800DE5F0(J3DTevBlock2* block, u32 idx, const u8* sel) {
    block->mTevKColorSel[idx] = *sel;
}

extern "C" u8 fn_800DE600(J3DTevBlock2* block, u32 idx) {
    return block->mTevKColorSel[idx];
}

extern "C" void fn_800DE60C(J3DTevBlock2* block, u32 idx, u8 sel) {
    block->mTevKAlphaSel[idx] = sel;
}

extern "C" void fn_800DE618(J3DTevBlock2* block, u32 idx, const u8* sel) {
    block->mTevKAlphaSel[idx] = *sel;
}

extern "C" u8 fn_800DE628(J3DTevBlock2* block, u32 idx) {
    return block->mTevKAlphaSel[idx];
}

#pragma cplusplus reset

void fn_800DE634(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0x34) = arg1;
}

void fn_800DE63C(J3DTevBlock2* block, const u8* num) {
    block->mTevStageNum = *num;
}

u8 fn_800DE648(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x34);
}

void fn_800DE650(J3DTevBlock2* __restrict block, u32 idx, const J3DTevStage* __restrict stage) {
    block->mTevStage[idx].mTevColorOp = stage->mTevColorOp;
    block->mTevStage[idx].mTevColorAB = stage->mTevColorAB;
    block->mTevStage[idx].mTevColorCD = stage->mTevColorCD;
    block->mTevStage[idx].mTevAlphaOp = stage->mTevAlphaOp;
    block->mTevStage[idx].mTevAlphaAB = stage->mTevAlphaAB;
    block->mTevStage[idx].mTevSwapModeInfo = stage->mTevSwapModeInfo;
}

void fn_800DE68C(J3DTevBlock2* __restrict block, u32 idx, const J3DTevStage* __restrict stage) {
    block->mTevStage[idx].mTevColorOp = stage->mTevColorOp;
    block->mTevStage[idx].mTevColorAB = stage->mTevColorAB;
    block->mTevStage[idx].mTevColorCD = stage->mTevColorCD;
    block->mTevStage[idx].mTevAlphaOp = stage->mTevAlphaOp;
    block->mTevStage[idx].mTevAlphaAB = stage->mTevAlphaAB;
    block->mTevStage[idx].mTevSwapModeInfo = stage->mTevSwapModeInfo;
}

J3DTevStage* fn_800DE6C8(J3DTevBlock2* block, u32 idx) {
    return &block->mTevStage[idx];
}

void fn_800DE6DC(J3DTevBlock2* __restrict block, u32 idx, const J3DTevSwapModeInfo* __restrict info) {
    block->mTevStage[idx].mTevSwapModeInfo = (block->mTevStage[idx].mTevSwapModeInfo & ~0xC) | (info->mTexSel << 2);
    block->mTevStage[idx].mTevSwapModeInfo = (block->mTevStage[idx].mTevSwapModeInfo & ~3) | info->mRasSel;
}

void fn_800DE714(J3DTevBlock2* __restrict block, u32 idx, const J3DTevSwapModeInfo* __restrict info) {
    block->mTevStage[idx].mTevSwapModeInfo = (block->mTevStage[idx].mTevSwapModeInfo & ~0xC) | (info->mTexSel << 2);
    block->mTevStage[idx].mTevSwapModeInfo = (block->mTevStage[idx].mTevSwapModeInfo & ~3) | info->mRasSel;
}

void fn_800DE74C(J3DTevBlock2* block, u32 idx, const J3DTevSwapModeTable* table) {
    block->mTevSwapModeTable[idx].mIdx = table->mIdx;
}

void fn_800DE75C(J3DTevBlock2* block, u32 idx, const J3DTevSwapModeTable* table) {
    block->mTevSwapModeTable[idx].mIdx = table->mIdx;
}

J3DTevSwapModeTable* fn_800DE76C(J3DTevBlock2* block, u32 idx) {
    return &block->mTevSwapModeTable[idx];
}

void fn_800DE77C(J3DTevBlock2* __restrict block, u32 idx, const J3DIndTevStage* __restrict stage) {
    block->mIndTevStage[idx].mInfo = stage->mInfo;
}

void fn_800DE790(J3DTevBlock2* __restrict block, u32 idx, const J3DIndTevStage* __restrict stage) {
    block->mIndTevStage[idx].mInfo = stage->mInfo;
}

J3DIndTevStage* fn_800DE7A4(J3DTevBlock2* block, u32 idx) {
    return &block->mIndTevStage[idx];
}

s32 fn_800DE7B8(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 4);
}

s32 fn_800DE7C0(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x68);
}

void fn_800DE7C8(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x68) = arg1;
}

extern u8 lbl_8049B288[];
HandlerTable* fn_800DE7D0(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049B288;
        if (self != NULL) {
            self->vtable = lbl_8049B930;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_800DE82C(void) {

}

void fn_800DE830(J3DTevBlock16* self) {
    u32 i = 0;
    u8* start;
    u8* reg;
    u16 texNo;

    GDSetCurrOffset(self->mTexNoOffset);
    start = lbl_8053A760->ptr;
    while (TRUE) {
        reg = lbl_8053A760->ptr;
        if (!fn_800C176C(reg)) {
            break;
        }
        texNo = fn_800C1790(reg);
        fn_800C179C(i, &texNo);
        i++;
    }
    fn_80040F90(start, lbl_8053A760->ptr - start);
}

s32 fn_800DE8D0(void) {
    return 0x54564231;
}

void fn_800DE8DC(J3DTevBlock16* block, u32 idx, u16 texNo) {
    block->mTexNo[idx] = texNo;
}

void fn_800DE8EC(J3DTevBlock16* block, u32 idx, const u16* texNo) {
    block->mTexNo[idx] = *texNo;
}

u16 fn_800DE900(J3DTevBlock16* block, u32 idx) {
    return block->mTexNo[idx];
}

void fn_800DE910(J3DTevBlock1* block, u32 idx, const J3DTevOrder* order) {
    *(u32*)&block->mTevOrder[idx] = *(const u32*)order;
}

void fn_800DE924(J3DTevBlock1* block, u32 idx, const J3DTevOrder* order) {
    *(u32*)&block->mTevOrder[idx] = *(const u32*)order;
}

J3DTevOrder* fn_800DE938(J3DTevBlock1* block, u32 idx) {
    return &block->mTevOrder[idx];
}

void fn_800DE94C(void) {

}

void fn_800DE950(void) {

}

s32 fn_800DE954(void) {
    return 1;
}

void fn_800DE95C(J3DTevBlock1* __restrict block, u32 idx, const J3DTevStage* __restrict stage) {
    block->mTevStage[idx].mTevColorOp = stage->mTevColorOp;
    block->mTevStage[idx].mTevColorAB = stage->mTevColorAB;
    block->mTevStage[idx].mTevColorCD = stage->mTevColorCD;
    block->mTevStage[idx].mTevAlphaOp = stage->mTevAlphaOp;
    block->mTevStage[idx].mTevAlphaAB = stage->mTevAlphaAB;
    block->mTevStage[idx].mTevSwapModeInfo = stage->mTevSwapModeInfo;
}

void fn_800DE998(J3DTevBlock1* __restrict block, u32 idx, const J3DTevStage* __restrict stage) {
    block->mTevStage[idx].mTevColorOp = stage->mTevColorOp;
    block->mTevStage[idx].mTevColorAB = stage->mTevColorAB;
    block->mTevStage[idx].mTevColorCD = stage->mTevColorCD;
    block->mTevStage[idx].mTevAlphaOp = stage->mTevAlphaOp;
    block->mTevStage[idx].mTevAlphaAB = stage->mTevAlphaAB;
    block->mTevStage[idx].mTevSwapModeInfo = stage->mTevSwapModeInfo;
}

J3DTevStage* fn_800DE9D4(J3DTevBlock1* block, u32 idx) {
    return &block->mTevStage[idx];
}

void fn_800DE9E8(J3DTevBlock1* block, u32 idx, const J3DIndTevStage* stage) {
    block->mIndTevStage[idx].mInfo = stage->mInfo;
}

void fn_800DE9FC(J3DTevBlock1* block, u32 idx, const J3DIndTevStage* stage) {
    block->mIndTevStage[idx].mInfo = stage->mInfo;
}

J3DTevOrder* fn_800DEA10(J3DTevBlock16* block, u32 idx) {
    return &block->mTevOrder[idx];
}

s32 fn_800DEA24(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 4);
}

extern u8 lbl_8049B364[];
HandlerTable* fn_800DEA2C(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049B364;
        if (self != NULL) {
            self->vtable = lbl_8049B930;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_800DEA88(void) {

}

void fn_800DEA8C(J3DTevBlock16* self) {
    u32 i = 0;
    u8* start;
    u8* reg;
    u16 texNo;

    GDSetCurrOffset(self->mTexNoOffset);
    start = lbl_8053A760->ptr;
    while (TRUE) {
        reg = lbl_8053A760->ptr;
        if (!fn_800C176C(reg)) {
            break;
        }
        texNo = fn_800C1790(reg);
        fn_800C179C(i, &texNo);
        i++;
    }
    fn_80040F90(start, lbl_8053A760->ptr - start);
}

u32 fn_800DEB2C(void) {
    return 'TVPT';
}

void fn_800DEB38(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0xD0) = arg1;
}

void fn_800DEB40(J3DTevBlockPatched* block, const u8* stageNum) {
    block->mTevStageNum = *stageNum;
}

u8 fn_800DEB4C(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0xD0);
}

void fn_800DEB54(J3DTevBlock16* block, u32 idx, u16 texNo) {
    block->mTexNo[idx] = texNo;
}

void fn_800DEB64(J3DTevBlock16* block, u32 idx, const u16* texNo) {
    block->mTexNo[idx] = *texNo;
}

u16 fn_800DEB78(J3DTevBlock16* block, u32 idx) {
    return block->mTexNo[idx];
}

void fn_800DEB88(J3DTevBlock16* block, u32 idx, const J3DTevOrder* order) {
    *(u32*)&block->mTevOrder[idx] = *(const u32*)order;
}

void fn_800DEB9C(J3DTevBlock16* block, u32 idx, const J3DTevOrder* order) {
    *(u32*)&block->mTevOrder[idx] = *(const u32*)order;
}

J3DTevOrder* fn_800DEBB0(J3DTevBlock16* block, u32 idx) {
    return &block->mTevOrder[idx];
}

void fn_800DEBC4(J3DTevBlockPatched* __restrict block, u32 idx, const J3DTevStage* __restrict stage) {
    block->mTevStage[idx].mTevColorOp = stage->mTevColorOp;
    block->mTevStage[idx].mTevColorAB = stage->mTevColorAB;
    block->mTevStage[idx].mTevColorCD = stage->mTevColorCD;
    block->mTevStage[idx].mTevAlphaOp = stage->mTevAlphaOp;
    block->mTevStage[idx].mTevAlphaAB = stage->mTevAlphaAB;
    block->mTevStage[idx].mTevSwapModeInfo = stage->mTevSwapModeInfo;
}

void fn_800DEC00(J3DTevBlockPatched* __restrict block, u32 idx, const J3DTevStage* __restrict stage) {
    block->mTevStage[idx].mTevColorOp = stage->mTevColorOp;
    block->mTevStage[idx].mTevColorAB = stage->mTevColorAB;
    block->mTevStage[idx].mTevColorCD = stage->mTevColorCD;
    block->mTevStage[idx].mTevAlphaOp = stage->mTevAlphaOp;
    block->mTevStage[idx].mTevAlphaAB = stage->mTevAlphaAB;
    block->mTevStage[idx].mTevSwapModeInfo = stage->mTevSwapModeInfo;
}

J3DTevStage* fn_800DEC3C(J3DTevBlockPatched* block, u32 idx) {
    return &block->mTevStage[idx];
}

#pragma cplusplus on
extern "C" void fn_800DEC50(J3DTevBlockPatched* __restrict block, u32 idx, const J3DIndTevStage* __restrict stage) {
    block->mIndTevStage[idx].mInfo = stage->mInfo;
}

extern "C" void fn_800DEC64(J3DTevBlockPatched* __restrict block, u32 idx, const J3DIndTevStage* __restrict stage) {
    block->mIndTevStage[idx].mInfo = stage->mInfo;
}

#pragma cplusplus reset

J3DIndTevStage* fn_800DEC78(J3DTevBlockPatched* block, u32 idx) {
    return &block->mIndTevStage[idx];
}

#pragma cplusplus on
extern "C" void fn_800DEC8C(J3DTevBlockPatched* __restrict block, u32 idx, const J3DGXColorS10* __restrict color) {
    block->mTevColor[idx] = *color;
}

extern "C" void fn_800DECB8(J3DTevBlockPatched* __restrict block, u32 idx, const J3DGXColorS10* __restrict color) {
    block->mTevColor[idx] = *color;
}

#pragma cplusplus reset

struct J3DGXColorS10* fn_800DECE4(J3DTevBlockPatched* block, u32 idx) {
    return &block->mTevColor[idx];
}

#pragma cplusplus on
extern "C" void fn_800DECF8(J3DTevBlockPatched* __restrict block, u32 idx, const J3DGXColor* __restrict color) {
    block->mTevKColor[idx] = *color;
}

extern "C" void fn_800DED24(J3DTevBlockPatched* __restrict block, u32 idx, const J3DGXColor* __restrict color) {
    block->mTevKColor[idx] = *color;
}

#pragma cplusplus reset

struct J3DGXColor* fn_800DED50(J3DTevBlockPatched* block, u32 idx) {
    return &block->mTevKColor[idx];
}

void fn_800DED64(J3DTevBlockPatched* block, u32 idx, u8 sel) {
    block->mTevKColorSel[idx] = sel;
}

void fn_800DED70(J3DTevBlockPatched* block, u32 idx, const u8* sel) {
    block->mTevKColorSel[idx] = *sel;
}

u8 fn_800DED80(J3DTevBlockPatched* block, u32 idx) {
    return block->mTevKColorSel[idx];
}

s32 fn_800DED8C(UnkStruct_800DDF24* arg0) {
    return arg0->unk_0x4;
}

u32 fn_800DED94(J3DTevBlockPatched* block) {
    return block->mTevRegOffset;
}

void fn_800DED9C(J3DTevBlockPatched* block, u32 offset) {
    block->mTevRegOffset = offset;
}

extern u8 lbl_8049B440[];
HandlerTable* fn_800DEDA4(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049B440;
        if (self != NULL) {
            self->vtable = lbl_8049B930;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

u32 fn_800DEE00(void) {
    return 'TGBC';
}

#pragma cplusplus on
extern "C" void fn_800DEE0C(J3DTexGenBlockBasic* block, const J3DNBTScale* scale) {
    fn_800E49BC(&block->mNBTScale, scale);
}

extern "C" void fn_800DEE30(J3DTexGenBlockBasic* block, const J3DNBTScale* scale) {
    fn_800E49BC(&block->mNBTScale, scale);
}
#pragma cplusplus reset

J3DNBTScale* fn_800DEE54(J3DTexGenBlockBasic* block) {
    return &block->mNBTScale;
}

extern u8 lbl_8049B51C[]; /* JSURandomInputStream's vtable */
extern u8 lbl_8049B5F4[]; /* JSUInputStream's vtable */
JSUIosBase* fn_800DEE5C(JSUIosBase* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtbl = lbl_8049B51C;
        if (self != NULL) {
            self->vtbl = lbl_8049B5F4;
            if (self != NULL) {
                self->vtbl = lbl_8049A5E4;
            }
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_800DEEC8(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 4) = arg1;
}

void fn_800DEED0(J3DTexGenBlockBasic* block, const u32* texGenNum) {
    block->mTexGenNum = *texGenNum;
}

s32 fn_800DEEDC(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 4);
}

void fn_800DEEE4(J3DTexGenBlockBasic* block, u32 idx, const J3DTexCoord* texCoord) {
    *(u32*)&block->mTexCoord[idx] = *(const u32*)texCoord;
}

J3DTexCoord* fn_800DEEF8(J3DTexGenBlockBasic* block, u32 idx) {
    return &block->mTexCoord[idx];
}

void fn_800DEF0C(J3DTexGenBlockBasic* block, u32 idx, void* texMtx) {
    block->mTexMtx[idx] = texMtx;
}

void* fn_800DEF1C(J3DTexGenBlockBasic* block, u32 idx) {
    return block->mTexMtx[idx];
}

s32 fn_800DEF2C(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x58);
}

void fn_800DEF34(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x58) = arg1;
}

s32 fn_800DEF3C(void) {
    return 0x54474234;
}

#pragma cplusplus on
extern "C" void fn_800DEF48(J3DTexGenBlockBasic* block, const J3DNBTScale* scale) {
    fn_800E49BC(&block->mNBTScale, scale);
}

extern "C" void fn_800DEF6C(J3DTexGenBlockBasic* block, const J3DNBTScale* scale) {
    fn_800E49BC(&block->mNBTScale, scale);
}
#pragma cplusplus reset

s32 fn_800DEF90(s32 arg0) {
    return arg0 + 0x5C;
}

extern u8 lbl_8049B588[]; /* JSURandomInputStream's vtable */
extern u8 lbl_8049B5F4[]; /* JSUInputStream's vtable */
JSUIosBase* fn_800DEF98(JSUIosBase* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtbl = lbl_8049B588;
        if (self != NULL) {
            self->vtbl = lbl_8049B5F4;
            if (self != NULL) {
                self->vtbl = lbl_8049A5E4;
            }
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_800DF004(void) {

}

u32 fn_800DF008(void) {
    return 'TGPT';
}

u32 fn_800DF014(void) {
    return 'CLON';
}

#pragma cplusplus on
extern "C" void fn_800DF020(J3DColorBlockLightOn* __restrict block, u32 idx, const J3DGXColor* __restrict color) {
    block->mMatColor[idx] = *color;
}

extern "C" void fn_800DF04C(J3DColorBlockLightOn* __restrict block, u32 idx, const J3DGXColor* __restrict color) {
    block->mMatColor[idx] = *color;
}

extern "C" GXColor* fn_800DF078(J3DColorBlockLightOn* block, u32 idx) {
    return &block->mMatColor[idx];
}

extern "C" void fn_800DF08C(J3DColorBlockLightOn* __restrict block, u32 idx, const J3DGXColor* __restrict color) {
    block->mAmbColor[idx] = *color;
}

extern "C" void fn_800DF0B8(J3DColorBlockLightOn* __restrict block, u32 idx, const J3DGXColor* __restrict color) {
    block->mAmbColor[idx] = *color;
}

extern "C" J3DGXColor* fn_800DF0E4(J3DColorBlockLightOn* block, u32 idx) {
    return &block->mAmbColor[idx];
}

#pragma cplusplus reset

void fn_800DF0F8(J3DColorBlockLightOn* block, const u8* colorChanNum) {
    block->mColorChanNum = *colorChanNum;
}

void fn_800DF104(J3DColorBlockLightOn* block, u8 colorChanNum) {
    block->mColorChanNum = colorChanNum;
}

u8 fn_800DF10C(J3DColorBlockLightOn* block) {
    return block->mColorChanNum;
}

void fn_800DF114(J3DColorBlockLightOn* block, u32 idx, const J3DColorChan* colorChan) {
    block->mColorChan[idx].mColorChanID = colorChan->mColorChanID;
}

void fn_800DF128(J3DColorBlockLightOn* block, u32 idx, const J3DColorChan* colorChan) {
    block->mColorChan[idx].mColorChanID = colorChan->mColorChanID;
}

J3DColorChan* fn_800DF13C(J3DColorBlockLightOn* block, u32 idx) {
    return &block->mColorChan[idx];
}

void fn_800DF150(J3DColorBlockLightOn* block, u32 idx, struct J3DLightObj* light) {
    block->mLight[idx] = light;
}

struct J3DLightObj* fn_800DF160(J3DColorBlockLightOn* block, u32 idx) {
    return block->mLight[idx];
}

void fn_800DF170(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0x40) = arg1;
}

void fn_800DF178(J3DColorBlockLightOn* block, const u8* cullMode) {
    block->mCullMode = *cullMode;
}

u8 fn_800DF184(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x40);
}

s32 fn_800DF18C(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x44);
}

s32 fn_800DF194(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x48);
}

void fn_800DF19C(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x44) = arg1;
}

void fn_800DF1A4(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x48) = arg1;
}

extern u8 lbl_8049B660[];
HandlerTable* fn_800DF1AC(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049B660;
        if (self != NULL) {
            self->vtable = lbl_8049A650;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

u32 fn_800DF208(void) {
    return 'CLAB';
}

#pragma cplusplus on
extern "C" void fn_800DF214(J3DColorBlockAmbientOn* __restrict block, u32 idx, const J3DGXColor* __restrict color) {
    block->mAmbColor[idx] = *color;
}

extern "C" void fn_800DF240(J3DColorBlockAmbientOn* __restrict block, u32 idx, const J3DGXColor* __restrict color) {
    block->mAmbColor[idx] = *color;
}

#pragma cplusplus reset

struct J3DGXColor* fn_800DF26C(J3DColorBlockAmbientOn* block, u32 idx) {
    return &block->mAmbColor[idx];
}

extern u8 lbl_8049B6E8[]; /* JSURandomInputStream's vtable */
extern u8 lbl_8049BA0C[]; /* JSUInputStream's vtable */
JSUIosBase* fn_800DF280(JSUIosBase* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtbl = lbl_8049B6E8;
        if (self != NULL) {
            self->vtbl = lbl_8049BA0C;
            if (self != NULL) {
                self->vtbl = lbl_8049A650;
            }
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus on
extern "C" void fn_800DF2EC(J3DColorBlockLightOff* __restrict block, u32 idx, const J3DGXColor* __restrict color) {
    block->mMatColor[idx] = *color;
}

extern "C" void fn_800DF318(J3DColorBlockLightOff* __restrict block, u32 idx, const J3DGXColor* __restrict color) {
    block->mMatColor[idx] = *color;
}
#pragma cplusplus reset

struct J3DGXColor* fn_800DF344(J3DColorBlockLightOff* block, u32 idx) {
    return &block->mMatColor[idx];
}

void fn_800DF358(J3DColorBlockLightOff* block, const u8* num) {
    block->mColorChanNum = *num;
}

void fn_800DF364(J3DColorBlockLightOff* block, u8 num) {
    block->mColorChanNum = num;
}

u8 fn_800DF36C(J3DColorBlockLightOff* block) {
    return block->mColorChanNum;
}

void fn_800DF374(J3DColorBlockLightOff* block, u32 idx, const J3DColorChan* chan) {
    block->mColorChan[idx].mColorChanID = chan->mColorChanID;
}

void fn_800DF388(J3DColorBlockLightOff* block, u32 idx, const J3DColorChan* chan) {
    block->mColorChan[idx].mColorChanID = chan->mColorChanID;
}

J3DColorChan* fn_800DF39C(J3DColorBlockLightOff* block, u32 idx) {
    return &block->mColorChan[idx];
}

void fn_800DF3B0(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0x16) = arg1;
}

void fn_800DF3B8(void *arg0, u8 *arg1) {
    M2C_FIELD(arg0, u8 *, 0x16) = (u8) *arg1;
}

u8 fn_800DF3C4(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x16);
}

u32 fn_800DF3CC(J3DColorBlockLightOff* block) {
    return block->mMatColorOffset;
}

u32 fn_800DF3D4(J3DColorBlockLightOff* block) {
    return block->mColorChanOffset;
}

void fn_800DF3DC(J3DColorBlockLightOff* block, u32 offset) {
    block->mMatColorOffset = offset;
}

void fn_800DF3E4(J3DColorBlockLightOff* block, u32 offset) {
    block->mColorChanOffset = offset;
}

s32 fn_800DF3EC(void) {
    return 0x5045584C;
}

extern u8 lbl_8049B770[];
HandlerTable* fn_800DF3F8(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049B770;
        if (self != NULL) {
            self->vtable = lbl_8049A4D0;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

s32 fn_800DF454(void) {
    return 0x50454544;
}

extern u8 lbl_8049B7EC[];
HandlerTable* fn_800DF460(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049B7EC;
        if (self != NULL) {
            self->vtable = lbl_8049A4D0;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

u32 fn_800DF4BC(void) {
    return 'PEOP';
}

extern u8 lbl_8049B868[];
HandlerTable* fn_800DF4C8(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049B868;
        if (self != NULL) {
            self->vtable = lbl_8049A4D0;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

s32 fn_800DF524(void) {
    return 0x49424C46;
}

void fn_800DF530(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 4) = arg1;
}

u8 fn_800DF538(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 4);
}

void fn_800DF540(J3DIndBlockFull* block, u32 idx, const J3DIndTexOrder* order) {
    *(u32*)&block->mIndTexOrder[idx] = *(const u32*)order;
}

void fn_800DF554(J3DIndBlockFull* block, u32 idx, const J3DIndTexOrder* order) {
    *(u32*)&block->mIndTexOrder[idx] = *(const u32*)order;
}

J3DIndTexOrder* fn_800DF568(J3DIndBlockFull* block, u32 idx) {
    return &block->mIndTexOrder[idx];
}

#pragma cplusplus on
extern "C" void fn_800DF57C(J3DIndBlockFull* block, u32 idx, const J3DIndTexMtx* mtx) {
    fn_800E48EC(&block->mIndTexMtx[idx], mtx);
}

extern "C" void fn_800DF5B0(J3DIndBlockFull* block, u32 idx, const J3DIndTexMtx* mtx) {
    fn_800E48EC(&block->mIndTexMtx[idx], mtx);
}

#pragma cplusplus reset

J3DIndTexMtx* fn_800DF5E4(J3DIndBlockFull* block, u32 idx) {
    return &block->mIndTexMtx[idx];
}

extern void* lbl_8049B8E4[]; /* J3DIndBlockFull vtable */
extern void* lbl_8049A598[]; /* J3DIndBlock vtable */
void fn_800BE76C(void);                                            /* J3DIndTexCoordScale::~J3DIndTexCoordScale */
void fn_800BE7B4(void);                                            /* J3DIndTexMtx::~J3DIndTexMtx */
void fn_800DF5F8(J3DIndBlockFull* block, u32 idx, const J3DIndTexCoordScale* scale) {
    *(u32*)&block->mIndTexCoordScale[idx] = *(const u32*)scale;
}

void fn_800DF60C(J3DIndBlockFull* block, u32 idx, const J3DIndTexCoordScale* scale) {
    *(u32*)&block->mIndTexCoordScale[idx] = *(const u32*)scale;
}

J3DIndTexCoordScale* fn_800DF620(J3DIndBlockFull* block, u32 idx) {
    return &block->mIndTexCoordScale[idx];
}

J3DIndBlockFull* fn_800DF634(J3DIndBlockFull* self, s16 flag) {
    if (self != NULL) {
        self->vtable = lbl_8049B8E4;
        fn_80066F84(self->mIndTexCoordScale, fn_800BE76C, sizeof(J3DIndTexCoordScale), 4);
        fn_80066F84(self->mIndTexMtx, fn_800BE7B4, sizeof(J3DIndTexMtx), 3);
        if (self != NULL) {
            self->vtable = lbl_8049A598;
        }
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

s32 fn_800DF6D0(void) {
    return 0x434C4F46;
}

