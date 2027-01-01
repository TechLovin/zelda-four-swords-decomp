/* Functions from 0x80097064 to 0x800A6898, found by decomp-toolkit. */
#include "common.h"
#include "stdarg.h"
typedef struct Handler {
    /* 0x00 */ void* vtable;
} Handler;
typedef struct HandlerTable {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 unk_0x04;
    /* 0x008 */ Handler* handlers[240];
} HandlerTable;


#pragma use_lmw_stmw on

/* J3D key frame animations and the resource blocks they are loaded from */
typedef struct J3DAnmTransformKey {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 mAttribute;
    /* 0x06 */ s16 mFrameMax;
    /* 0x08 */ f32 mFrame;
    /* 0x0C */ s32 unk_0x0C;
    /* 0x10 */ f32* mScaleData;
    /* 0x14 */ s16* mRotData;
    /* 0x18 */ f32* mTransData;
    /* 0x1C */ u8 unk_0x1C[0x6];
    /* 0x22 */ u16 mTrackNum;
    /* 0x24 */ s32 mDecShift;
    /* 0x28 */ void* mAnmTable;
} J3DAnmTransformKey;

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

typedef struct J3DAnmColorKey {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 mAttribute;
    /* 0x06 */ s16 mFrameMax;
    /* 0x08 */ f32 mFrame;
    /* 0x0C */ s32 unk_0x0C;
    /* 0x10 */ u16 unk_0x10;
    /* 0x12 */ u16 unk_0x12;
    /* 0x14 */ u16 unk_0x14;
    /* 0x16 */ u16 unk_0x16;
    /* 0x18 */ u16 mUpdateMaterialNum;
    /* 0x1C */ u16* mUpdateMaterialID;
    /* 0x20 */ u8 mUpdateMaterialName[0x10]; // JUTNameTab
    /* 0x30 */ s16* mColorR;
    /* 0x34 */ s16* mColorG;
    /* 0x38 */ s16* mColorB;
    /* 0x3C */ s16* mColorA;
    /* 0x40 */ void* mAnmTable;
} J3DAnmColorKey;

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

typedef struct JUTNameTab {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[0xC];
} JUTNameTab; // size 0x10

typedef struct J3DAnmColor {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[0x1C];
    /* 0x20 */ JUTNameTab mUpdateMaterialName;
} J3DAnmColor;

typedef struct J3DAnmVtxColorIndexData {
    /* 0x0 */ u16 mNum;
    /* 0x4 */ u32 mOffset;
} J3DAnmVtxColorIndexData; // size 0x8

typedef struct J3DAnmVtxColorKey {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 mAttribute;
    /* 0x06 */ s16 mFrameMax;
    /* 0x08 */ f32 mFrame;
    /* 0x0C */ s32 unk_0x0C;
    /* 0x10 */ u16 mAnmTableNum[2];
    /* 0x14 */ J3DAnmVtxColorIndexData* mVtxColorIndexData[2];
    /* 0x1C */ u16* mVtxColorIndexPointer[2];
    /* 0x24 */ void* mAnmTable[2];
    /* 0x2C */ s16* mColorR;
    /* 0x30 */ s16* mColorG;
    /* 0x34 */ s16* mColorB;
    /* 0x38 */ s16* mColorA;
} J3DAnmVtxColorKey;

typedef struct J3DAnmVtxColorKeyData {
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
} J3DAnmVtxColorKeyData;

typedef struct J3DAnmVtxColorFull {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 mAttribute;
    /* 0x06 */ s16 mFrameMax;
    /* 0x08 */ f32 mFrame;
    /* 0x0C */ s32 unk_0x0C;
    /* 0x10 */ u16 mAnmTableNum[2];
    /* 0x14 */ J3DAnmVtxColorIndexData* mVtxColorIndexData[2];
    /* 0x1C */ u16* mVtxColorIndexPointer[2];
    /* 0x24 */ void* mAnmTable[2];
    /* 0x2C */ u8* mColorR;
    /* 0x30 */ u8* mColorG;
    /* 0x34 */ u8* mColorB;
    /* 0x38 */ u8* mColorA;
} J3DAnmVtxColorFull;

typedef struct J3DAnmVtxColorFullData {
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
} J3DAnmVtxColorFullData;

typedef struct J3DAnmVisibilityFull {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 mAttribute;
    /* 0x06 */ s16 mFrameMax;
    /* 0x08 */ f32 mFrame;
    /* 0x0C */ s32 unk_0x0C;
    /* 0x10 */ u16 unk_0x10;
    /* 0x12 */ u16 unk_0x12;
    /* 0x14 */ void* mAnmTable;
    /* 0x18 */ void* mValues;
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

typedef struct J3DAnmTransformFull {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 mAttribute;
    /* 0x06 */ s16 mFrameMax;
    /* 0x08 */ f32 mFrame;
    /* 0x0C */ s32 unk_0x0C;
    /* 0x10 */ f32* mScaleData;
    /* 0x14 */ s16* mRotData;
    /* 0x18 */ f32* mTransData;
    /* 0x1C */ u8 unk_0x1C[0x6];
    /* 0x22 */ u16 mTrackNum;
    /* 0x24 */ void* mAnmTable;
} J3DAnmTransformFull;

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

typedef struct J3DAnmColorFull {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 mAttribute;
    /* 0x06 */ s16 mFrameMax;
    /* 0x08 */ f32 mFrame;
    /* 0x0C */ u8 unk_0x0C[0xC];
    /* 0x18 */ u16 mUpdateMaterialNum;
    /* 0x1C */ u16* mUpdateMaterialID;
    /* 0x20 */ JUTNameTab mUpdateMaterialName;
    /* 0x30 */ u8* mColorR;
    /* 0x34 */ u8* mColorG;
    /* 0x38 */ u8* mColorB;
    /* 0x3C */ u8* mColorA;
    /* 0x40 */ void* mAnmTable;
} J3DAnmColorFull;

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

typedef struct J3DAnmTexPattern {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 mAttribute;
    /* 0x06 */ s16 mFrameMax;
    /* 0x08 */ f32 mFrame;
    /* 0x0C */ s32 unk_0x0C;
    /* 0x10 */ u16* mTextureIndex;
    /* 0x14 */ void* mAnmTable;
    /* 0x18 */ u16 mUpdateMaterialNum;
    /* 0x1A */ u16 unk_0x1A;
    /* 0x1C */ u16* mUpdateMaterialID;
    /* 0x20 */ JUTNameTab mUpdateMaterialName;
} J3DAnmTexPattern;

typedef struct J3DAnmTexPatternFullData {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ u8 mAttribute;
    /* 0x0A */ s16 mFrameMax;
    /* 0x0C */ u16 unk_0x0C;
    /* 0x0E */ u16 mUpdateMaterialNum;
    /* 0x10 */ u32 mTableOffset;
    /* 0x14 */ u32 mTextureIndexOffset;
    /* 0x18 */ u32 mUpdateMaterialIDOffset;
    /* 0x1C */ u32 mNameTabOffset;
} J3DAnmTexPatternFullData;

typedef struct J3DAnmTevRegKey {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 mAttribute;
    /* 0x06 */ s16 mFrameMax;
    /* 0x08 */ f32 mFrame;
    /* 0x0C */ s32 unk_0x0C;
    /* 0x10 */ u16 mCRegUpdateMaterialNum;
    /* 0x12 */ u16 mKRegUpdateMaterialNum;
    /* 0x14 */ u16 mCRegDataCountR;
    /* 0x16 */ u16 mCRegDataCountG;
    /* 0x18 */ u16 mCRegDataCountB;
    /* 0x1A */ u16 mCRegDataCountA;
    /* 0x1C */ u16 mKRegDataCountR;
    /* 0x1E */ u16 mKRegDataCountG;
    /* 0x20 */ u16 mKRegDataCountB;
    /* 0x22 */ u16 mKRegDataCountA;
    /* 0x24 */ u16* mCRegUpdateMaterialID;
    /* 0x28 */ JUTNameTab mCRegUpdateMaterialName;
    /* 0x38 */ u16* mKRegUpdateMaterialID;
    /* 0x3C */ JUTNameTab mKRegUpdateMaterialName;
    /* 0x4C */ void* mAnmCRegKeyTable;
    /* 0x50 */ void* mAnmKRegKeyTable;
    /* 0x54 */ s16* mAnmCRegDataR;
    /* 0x58 */ s16* mAnmCRegDataG;
    /* 0x5C */ s16* mAnmCRegDataB;
    /* 0x60 */ s16* mAnmCRegDataA;
    /* 0x64 */ s16* mAnmKRegDataR;
    /* 0x68 */ s16* mAnmKRegDataG;
    /* 0x6C */ s16* mAnmKRegDataB;
    /* 0x70 */ s16* mAnmKRegDataA;
} J3DAnmTevRegKey; // size 0x74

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
} J3DAnmTevRegKeyData; // size 0x58

typedef struct J3DAnmTextureSRTKey {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 mAttribute;
    /* 0x06 */ s16 mFrameMax;
    /* 0x08 */ f32 mFrame;
    /* 0x0C */ s32 unk_0x0C;
    /* 0x10 */ s32 mDecShift;
    /* 0x14 */ u16 mTrackNum;
    /* 0x18 */ void* mAnmTable;
    /* 0x1C */ u16 mScaleNum;
    /* 0x1E */ u16 mRotNum;
    /* 0x20 */ u16 mTransNum;
    /* 0x24 */ f32* mScaleData;
    /* 0x28 */ s16* mRotData;
    /* 0x2C */ f32* mTransData;
    /* 0x30 */ u8* mUpdateTexMtxID;
    /* 0x34 */ u16* mUpdateMaterialID;
    /* 0x38 */ JUTNameTab mUpdateMaterialName;
    /* 0x48 */ void* mSRTCenter;
    /* 0x4C */ u16 mPostScaleNum;
    /* 0x4E */ u16 mPostRotNum;
    /* 0x50 */ u16 mPostTransNum;
    /* 0x54 */ f32* mPostScaleData;
    /* 0x58 */ s16* mPostRotData;
    /* 0x5C */ f32* mPostTransData;
    /* 0x60 */ u16 mPostTrackNum;
    /* 0x64 */ void* mPostAnmTable;
    /* 0x68 */ u8* mPostUpdateTexMtxID;
    /* 0x6C */ u16* mPostUpdateMaterialID;
    /* 0x70 */ JUTNameTab mPostUpdateMaterialName;
    /* 0x80 */ void* mPostSRTCenter;
    /* 0x84 */ s32 mTexMtxCalcType;
} J3DAnmTextureSRTKey; // size 0x88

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
} J3DAnmTextureSRTKeyData; // size 0x60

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

/* One TEV stage preset: the color or alpha inputs */
typedef struct J2DTevStageArgs {
    /* 0x0 */ u8 a;
    /* 0x1 */ u8 b;
    /* 0x2 */ u8 c;
    /* 0x3 */ u8 d;
} J2DTevStageArgs; // size 0x4

/* One TEV stage preset: the color or alpha operation */
typedef struct J2DTevStageOp {
    /* 0x0 */ u8 op;
    /* 0x1 */ u8 bias;
    /* 0x2 */ u8 scale;
    /* 0x3 */ u8 clamp;
    /* 0x4 */ u8 reg;
} J2DTevStageOp; // size 0x5

/* J2DDataManage: a list of named resources */
typedef struct J2DDataManageNode {
    /* 0x0 */ void* mData;
    /* 0x4 */ char* mName;
    /* 0x8 */ struct J2DDataManageNode* mNext;
} J2DDataManageNode;

typedef struct J2DDataManage {
    /* 0x0 */ J2DDataManageNode* mList;
} J2DDataManage;

typedef struct J3DAnmKeyLoader {
    /* 0x00 */ void* vtable;
    /* 0x04 */ J3DAnmTransformKey* mAnm;
} J3DAnmKeyLoader;

/* Every block of a J3D/J2D data file starts with this */
typedef struct JUTDataBlockHeader {
    /* 0x0 */ s32 mType;
    /* 0x4 */ u32 mSize;
} JUTDataBlockHeader; // size 0x8

typedef struct JUTDataFileHeader {
    /* 0x00 */ u32 mMagic;
    /* 0x04 */ u32 mType;
    /* 0x08 */ u32 mFileSize;
    /* 0x0C */ u32 mBlockNum;
    /* 0x10 */ u8 unk_0x10[0x10];
    /* 0x20 */ JUTDataBlockHeader mFirstBlock;
} JUTDataFileHeader;

/* JSUTree<J2DPane>: the list of child panes, then this pane's link in its parent's list */
typedef struct J2DPaneTree {
    /* 0x00 */ void* mHead;
    /* 0x04 */ void* mTail;
    /* 0x08 */ u32 mLength;
    /* 0x0C */ void* mObject; // the J2DPane that owns the tree
    /* 0x10 */ struct J2DPaneTree* mParent;
    /* 0x14 */ void* mPrev;
    /* 0x18 */ void* mNext;
} J2DPaneTree; // size 0x1C

/* J2DTextBox ('TBX1'), a J2DPane; member names follow JSystem where the use is clear */
typedef struct J2DTextBox {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0xB5 - 0x004]; // J2DPane up to 0x100
    /* 0x0B5 */ u8 mConnected;
    /* 0x0B6 */ u8 unk_0x0B6[0xDC - 0x0B6];
    /* 0x0DC */ J2DPaneTree mPaneTree;
    /* 0x0F8 */ u8 unk_0x0F8[0x100 - 0x0F8];
    /* 0x100 */ void* mFont;
    /* 0x104 */ u32 mCharColor;     // JUtility::TColor
    /* 0x108 */ u32 mGradientColor; // JUtility::TColor
    /* 0x10C */ f32 unk_0x10C[2];
    /* 0x114 */ f32 mCharSpacing;
    /* 0x118 */ f32 mLineSpacing;
    /* 0x11C */ f32 mFontSizeX;
    /* 0x120 */ f32 mFontSizeY;
    /* 0x124 */ char* mStringPtr;
    /* 0x128 */ u32 mWhite; // JUtility::TColor
    /* 0x12C */ u32 mBlack; // JUtility::TColor
    /* 0x130 */ u8 mBinding;
    /* 0x131 */ u8 mFontOwned;
    /* 0x132 */ s16 mStringLength;
} J2DTextBox; // size 0x134

#pragma cplusplus on
/* JGeometry::TVec2<f32> */
struct TVec2 {
    TVec2() {}
    TVec2(f32 x_, f32 y_) { set(x_, y_); }
    TVec2(const TVec2& other) {
        x = other.x;
        y = other.y;
    }

    void set(f32 x_, f32 y_) {
        x = x_;
        y = y_;
    }

    void set(const TVec2& other) {
        x = other.x;
        y = other.y;
    }

    void set(const f32* other) {
        x = other[0];
        y = other[1];
    }

    void add(f32 x_, f32 y_) {
        x += x_;
        y += y_;
    }

    bool isAbove(const TVec2& other) const { return (x >= other.x) && (y >= other.y) ? true : false; }

    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
};

/* JGeometry::TVec2<s16> */
struct TVec2S16 {
    TVec2S16() {}

    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
};

/* JGeometry::TBox<T> */
template <typename T>
struct TBox {
    TBox() {}
    TBox(const TBox& other) : i(other.i), f(other.f) {}

    /* 0x00 */ T i;
    /* 0x08 */ T f;
};

/* JGeometry::TBox2<f32> */
struct TBox2 : public TBox<TVec2> {
    TBox2() {}
    TBox2(f32 x0, f32 y0, f32 x1, f32 y1) {
        i.set(x0, y0);
        f.set(x1, y1);
    }
    TBox2(const TVec2& pos, f32 x1, f32 y1) { set(pos, x1, y1); }
    TBox2(const TBox2& other) : TBox<TVec2>(other) {}

    void set(const TVec2& pos, f32 x1, f32 y1) {
        i.set((const f32*)&pos);
        f.set(x1, y1);
    }

    void set(f32 x0, f32 y0, f32 x1, f32 y1) {
        i.set(x0, y0);
        f.set(x1, y1);
    }

    void addPos(f32 x, f32 y) {
        i.add(x, y);
        f.add(x, y);
    }

    f32 getWidth() const { return f.x - i.x; }
    f32 getHeight() const { return f.y - i.y; }

    bool isValid() const { return f.isAbove(i); }
};

typedef f32 Mtx[3][4];

typedef enum {
    GX_CULL_NONE,
    GX_CULL_FRONT,
    GX_CULL_BACK,
    GX_CULL_ALL
} GXCullMode;

class J2DPane {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual u16 getTypeID() const;
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void resize(f32 width, f32 height);
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void setCullBack(GXCullMode cullMode);
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual bool setConnectParent(bool connected);
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void drawSelf(f32 x, f32 y);
    /* 0x38 */ virtual void drawSelf(f32 x, f32 y, Mtx* mtx);
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void makeMatrix(f32 x, f32 y);
    /* 0x48 */ virtual void makeMatrix(f32 x, f32 y, f32 offsetX, f32 offsetY);

    /* 0x04 */ u16 unk_0x04;
    /* 0x06 */ u8 unk_0x06[0x08 - 0x06];
    /* 0x08 */ u32 mKind; // the pane's four-character code, 'PIC1' for a picture
    /* 0x0C */ u8 unk_0x0C[0x20 - 0x0C];
    /* 0x20 */ TBox2 mBounds;
    /* 0x30 */ TBox2 mGlobalBounds;
    /* 0x40 */ u8 unk_0x40[0x50 - 0x40];
    /* 0x50 */ Mtx mPositionMtx;
    /* 0x80 */ Mtx mGlobalMtx;
    /* 0xB0 */ u8 unk_0xB0;
    /* 0xB1 */ u8 mCullMode;
    /* 0xB2 */ u8 mAlpha;
    /* 0xB3 */ u8 mColorAlpha;
    /* 0xB4 */ u8 mInfluencedAlpha;
    /* 0xB5 */ u8 unk_0xB5[0xD4 - 0xB5];
    /* 0xD4 */ f32 mTranslateX;
    /* 0xD8 */ f32 mTranslateY;
};

struct JSUPtrLink {
    /* 0x00 */ void* mObject;
    /* 0x04 */ void* mList;
    /* 0x08 */ JSUPtrLink* mPrev;
    /* 0x0C */ JSUPtrLink* mNext;
}; // size 0x10

struct JSUPtrList {
    /* 0x00 */ JSUPtrLink* mHead;
    /* 0x04 */ JSUPtrLink* mTail;
    /* 0x08 */ u32 mLength;
}; // size 0xC

/* JSUTree<J2DPane> with its inline accessors; the C code of this file uses the plain J2DPaneTree */
struct JSUPaneTree : public JSUPtrList, public JSUPtrLink {
    J2DPane* getObject() const { return (J2DPane*)mObject; }
    JSUPaneTree* getFirstChild() const { return static_cast<JSUPaneTree*>(mHead); }
    JSUPaneTree* getEndChild() const { return 0; }
    JSUPaneTree* getNextChild() const { return static_cast<JSUPaneTree*>(mNext); }
}; // size 0x1C

/* JSUTreeIterator<J2DPane> */
class JSUPaneTreeIterator {
public:
    JSUPaneTreeIterator(JSUPaneTree* tree) : mTree(tree) {}

    bool operator!=(const JSUPaneTree* other) const { return mTree != other; }
    JSUPaneTreeIterator& operator++() {
        mTree = mTree->getNextChild();
        return *this;
    }
    J2DPane* operator->() const { return mTree->getObject(); }
    J2DPane* getObject() const { return mTree->getObject(); }

private:
    /* 0x00 */ JSUPaneTree* mTree;
};

class J2DAnmTransform;

/* The panes that are drawn into a box; rewriteAlpha, animationTransform and draw are the only slots known. */
class J2DDrawPane : public J2DPane {
public:
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual void unkVirtual_0x50();
    /* 0x54 */ virtual void unkVirtual_0x54();
    /* 0x58 */ virtual void rewriteAlpha();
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
    /* 0x90 */ virtual const J2DAnmTransform* animationTransform(const J2DAnmTransform* transform);
    /* 0x94 */ virtual void draw(const TBox2& box);
};

struct ResTIMG {
    /* 0x00 */ u8 format;
    /* 0x01 */ u8 alphaEnabled;
    /* 0x02 */ u16 width;
    /* 0x04 */ u16 height;
    /* 0x06 */ u8 wrapS;
    /* 0x07 */ u8 wrapT;
    /* 0x08 */ u8 indexTexture;
    /* 0x09 */ u8 colorFormat;
    /* 0x0A */ u16 numColors;
};

/* JUtility::TColor */
struct GXColor {
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ u8 a;
};

struct JUTColor : public GXColor {
    JUTColor() { set(0xFFFFFFFF); }
    JUTColor(u32 color) { set(color); }
    JUTColor(u8 r, u8 g, u8 b, u8 a) { set(r, g, b, a); }

    operator u32() const { return toUInt32(); }
    u32 toUInt32() const { return *(u32*)&r; }
    void set(u32 color) { *(u32*)&r = color; }
    void set(u8 cR, u8 cG, u8 cB, u8 cA) { set((cR << 24) | (cG << 16) | (cB << 8) | cA); }
};

class JUTPalette;

extern "C" void* fn_80084370(u32 size); /* operator new */

class JUTTexture;
struct ResTLUT;

extern "C" void fn_800923D8(JUTTexture* self, const ResTIMG* img, u8 tlutID); /* JUTTexture::storeTIMG */
extern "C" void fn_800926F0(JUTTexture* self, JUTPalette* palette);           /* JUTTexture::attachPalette */
extern "C" void fn_8008EB34(JUTPalette* self, s32 tlutName, const ResTLUT* tlut); /* JUTPalette::storeTLUT */

class JUTPalette {
public:
    JUTPalette(s32 tlutName, const ResTLUT* tlut) { fn_8008EB34(this, tlutName, tlut); }

    void* operator new(u32 size) { return fn_80084370(size); }

    /* 0x00 */ u8 unk_0x00[0x18];
}; // size 0x18

class JUTTexture {
public:
    JUTTexture() {
        mFlags &= 2;
        mEmbPalette = 0;
        mTexInfo = 0;
    }
    JUTTexture(const ResTIMG* img, u8 tlutID) {
        mEmbPalette = 0;
        fn_800923D8(this, img, tlutID);
        mFlags &= 2;
    }

    void* operator new(u32 size) { return fn_80084370(size); }

    s32 getWidth() const { return mTexInfo->width; }
    s32 getHeight() const { return mTexInfo->height; }
    s32 getFormat() const { return mTexInfo->format; }
    s32 getTransparency() const { return mTexInfo->alphaEnabled; }
    const ResTIMG* getTexInfo() const { return mTexInfo; }

    /* The original compares mMinLOD twice and never mMaxLOD */
    bool operator==(const JUTTexture& other) const {
        return mTexInfo == other.mTexInfo && mPalette == other.mPalette && mWrapS == other.mWrapS &&
               mWrapT == other.mWrapT && mMinFilter == other.mMinFilter && mMagFilter == other.mMagFilter &&
               mMinLOD == other.mMinLOD && mMinLOD == other.mMinLOD && mLODBias == other.mLODBias;
    }
    bool operator!=(const JUTTexture& other) const { return !(other == *this); }

    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ const ResTIMG* mTexInfo;
    /* 0x24 */ void* mTexData;
    /* 0x28 */ JUTPalette* mEmbPalette;
    /* 0x2C */ JUTPalette* mPalette;
    /* 0x30 */ u8 mWrapS;
    /* 0x31 */ u8 mWrapT;
    /* 0x32 */ u8 mMinFilter;
    /* 0x33 */ u8 mMagFilter;
    /* 0x34 */ u16 mMinLOD;
    /* 0x36 */ u16 mMaxLOD;
    /* 0x38 */ s16 mLODBias;
    /* 0x3A */ u8 mTlutName;
    /* 0x3B */ u8 mFlags;
    /* 0x3C */ u8 unk_0x3C[0x4];
}; // size 0x40

struct ResFONT;

/* Slot names follow JSystem where the use is clear */
class JUTFont {
public:
    /* 0x08 */ virtual ~JUTFont();
    /* 0x0C */ virtual void setGX();
    /* 0x10 */ virtual void setGX(JUTColor color1, JUTColor color2);
    /* 0x14 */ virtual f32 drawChar_scale(f32 x, f32 y, f32 width, f32 height, int chr, bool flag);
    /* 0x18 */ virtual s32 getLeading() const;
    /* 0x1C */ virtual s32 getAscent() const;
    /* 0x20 */ virtual s32 getDescent() const;
    /* 0x24 */ virtual s32 getHeight() const;
    /* 0x28 */ virtual s32 getWidth() const;
    /* 0x2C */ virtual void getWidthEntry(int chr, struct JUTFontWidth* width) const;
    /* 0x30 */ virtual s32 getCellWidth() const;
    /* 0x34 */ virtual s32 getCellHeight() const;
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual ResFONT* getResFont();
};

/* Slot and member names follow JSystem where the use is clear */
class J2DPicture : public J2DDrawPane {
public:
    /* 0x98 */ virtual void unkVirtual_0x98();
    /* 0x9C */ virtual bool append(const ResTIMG* img, f32 blend);
    /* 0xA0 */ virtual bool append(const ResTIMG* img, JUTPalette* palette, f32 blend);
    /* 0xA4 */ virtual void unkVirtual_0xA4();
    /* 0xA8 */ virtual void unkVirtual_0xA8();
    /* 0xAC */ virtual void unkVirtual_0xAC();
    /* 0xB0 */ virtual void unkVirtual_0xB0();
    /* 0xB4 */ virtual void unkVirtual_0xB4();
    /* 0xB8 */ virtual void unkVirtual_0xB8();
    /* 0xBC */ virtual void unkVirtual_0xBC();
    /* 0xC0 */ virtual void unkVirtual_0xC0();
    /* 0xC4 */ virtual bool insert(const ResTIMG* img, u8 index, f32 blend);
    /* 0xC8 */ virtual bool insert(const ResTIMG* img, JUTPalette* palette, u8 index, f32 blend);
    /* 0xCC */ virtual bool insert(const char* name, u8 index, f32 blend);
    /* 0xD0 */ virtual bool insert(const char* name, JUTPalette* palette, u8 index, f32 blend);
    /* 0xD4 */ virtual bool insert(JUTTexture* texture, u8 index, f32 blend);
    /* 0xD8 */ virtual bool remove(u8 index);
    /* 0xDC */ virtual void unkVirtual_0xDC();
    /* 0xE0 */ virtual void unkVirtual_0xE0();
    /* 0xE4 */ virtual void unkVirtual_0xE4();
    /* 0xE8 */ virtual void draw(f32 x, f32 y, u8 index, bool mirrorX, bool mirrorY, bool rotate90);
    /* 0xEC */ virtual void draw(f32 x, f32 y, f32 width, f32 height, bool mirrorX, bool mirrorY, bool rotate90);
    /* 0xF0 */ virtual void unkVirtual_0xF0();
    /* 0xF4 */ virtual void unkVirtual_0xF4();
    /* 0xF8 */ virtual void drawOut(const TBox2& box, const TBox2& texBox);
    /* 0xFC */ virtual void load(s32 texMapID, u8 index);
    /* 0x100 */ virtual void load(u8 index);
    /* 0x104 */ virtual void setBlendRatio(f32 ratio0, f32 ratio1, f32 ratio2, f32 ratio3, f32 ratio4, f32 ratio5,
                                             f32 ratio6, f32 ratio7);
    /* 0x108 */ virtual void setBlendColorRatio(f32 ratio0, f32 ratio1, f32 ratio2, f32 ratio3, f32 ratio4, f32 ratio5,
                                                f32 ratio6, f32 ratio7);
    /* 0x10C */ virtual void setBlendAlphaRatio(f32 ratio0, f32 ratio1, f32 ratio2, f32 ratio3, f32 ratio4, f32 ratio5,
                                                f32 ratio6, f32 ratio7);
    /* 0x110 */ virtual const ResTIMG* changeTexture(const ResTIMG* img, u8 index);
    /* 0x114 */ virtual const ResTIMG* changeTexture(const char* name, u8 index);
    /* 0x118 */ virtual const ResTIMG* changeTexture(const ResTIMG* img, u8 index, JUTPalette* palette);
    /* 0x11C */ virtual const ResTIMG* changeTexture(const char* name, u8 index, JUTPalette* palette);
    /* 0x120 */ virtual JUTTexture* getTexture(u8 index) const;
    /* 0x124 */ virtual void unkVirtual_0x124();
    /* 0x128 */ virtual void unkVirtual_0x128();
    /* 0x12C */ virtual void unkVirtual_0x12C();
    /* 0x130 */ virtual void unkVirtual_0x130();
    /* 0x134 */ virtual void unkVirtual_0x134();
    /* 0x138 */ virtual void unkVirtual_0x138();
    /* 0x13C */ virtual void unkVirtual_0x13C();
    /* 0x140 */ virtual void drawFullSet(f32 x, f32 y, f32 width, f32 height, Mtx* mtx);
    /* 0x144 */ virtual void drawTexCoord(f32 x, f32 y, s16 s0, s16 t0, s16 s1, s16 t1, s16 s2, s16 t2, s16 s3, s16 t3,
                                          Mtx* mtx);
    /* 0x148 */ virtual u8 getUsableTlut(u8 index);

    void setCornerColor(JUTColor color0, JUTColor color1, JUTColor color2, JUTColor color3) {
        mCornerColor[0] = color0;
        mCornerColor[1] = color1;
        mCornerColor[2] = color2;
        mCornerColor[3] = color3;
    }

    /* 0x0DC */ u8 unk_0x0DC[0x100 - 0x0DC];
    /* 0x100 */ JUTTexture* mTexture[4];
    /* 0x110 */ u8 mTextureNum;
    /* 0x111 */ u8 unk_0x111; // bit per texture allocated by the picture itself
    /* 0x112 */ TVec2S16 mTexCoord[4];
    /* 0x122 */ u8 unk_0x122[0x124 - 0x122];
    /* 0x124 */ f32 mBlendColorRatio[4];
    /* 0x134 */ f32 mBlendAlphaRatio[4];
    /* 0x144 */ JUTPalette* mPalette;
    /* 0x148 */ JUTColor mWhite;
    /* 0x14C */ JUTColor mBlack;
    /* 0x150 */ JUTColor mCornerColor[4];
    /* 0x160 */ JUTColor mBlendKonstColor;
    /* 0x164 */ JUTColor mBlendKonstAlpha;
}; // size 0x168

extern "C" void fn_80092984(JUTTexture* self, s32 texMapID); /* JUTTexture::load */

typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
    s16 s16;
    f32 f32;
} PPCWGPipe;

volatile PPCWGPipe GXWGFifo : 0xCC008000;

static inline void GXPosition3f32(const f32 x, const f32 y, const f32 z) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

static inline void GXColor1u32(const u32 color) {
    GXWGFifo.u32 = color;
}

static inline void GXTexCoord2u16(const u16 s, const u16 t) {
    GXWGFifo.u16 = s;
    GXWGFifo.u16 = t;
}

static inline void GXTexCoord2f32(const f32 s, const f32 t) {
    GXWGFifo.f32 = s;
    GXWGFifo.f32 = t;
}

static inline void GXTexCoord2s16(const s16 s, const s16 t) {
    GXWGFifo.s16 = s;
    GXWGFifo.s16 = t;
}

extern "C" {
void fn_8005ADB4(s32 fmt, s32 attr, s32 count, s32 type, u8 frac); /* GXSetVtxAttrFmt */
void fn_8005C24C(s32 type, s32 fmt, u16 count);                    /* GXBegin */
void fn_8005F48C(s32 type, s32 srcFactor, s32 dstFactor, s32 op);  /* GXSetBlendMode */
}

extern "C" const f32 lbl_8053B9D8; /* 1.0f */

struct GXColorS10 {
    /* 0x00 */ s16 r, g, b, a;
};

struct J2DGXColorS10 : public GXColorS10 {
    J2DGXColorS10() {}
    J2DGXColorS10(u8 cR, u8 cG, u8 cB, u8 cA) {
        r = cR;
        g = cG;
        b = cB;
        a = cA;
    }
    J2DGXColorS10(const J2DGXColorS10& other) {
        r = other.r;
        g = other.g;
        b = other.b;
        a = other.a;
    }
};

struct J2DTevOrderInfo {
    /* 0x0 */ u8 mTexCoordID;
    /* 0x1 */ u8 mTexMapID;
    /* 0x2 */ u8 mColorChannelID;
};

struct J2DTevOrder : public J2DTevOrderInfo {
    /* 0x3 */ u8 field_0x3;
};

/* Slot and member names follow JSystem where the use is clear */
class J2DTevBlock {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual u8 getMaxStage();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void setTevOrder(u32 index, J2DTevOrder order);
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void setTevColor(u32 index, J2DGXColorS10 color);
    /* 0x38 */ virtual J2DGXColorS10* getTevColor(u32 index);
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual void unkVirtual_0x50();
    /* 0x54 */ virtual void setTevStageNum(u8 num);
    /* 0x58 */ virtual u8 getTevStageNum();
    /* 0x5C */ virtual void unkVirtual_0x5C();
    /* 0x60 */ virtual J3DTevStage* getTevStage(u32 index);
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
    /* 0x98 */ virtual void unkVirtual_0x98();
    /* 0x9C */ virtual void unkVirtual_0x9C();
    /* 0xA0 */ virtual void* getTexture(u32 index);
    /* 0xA4 */ virtual void unkVirtual_0xA4();
    /* 0xA8 */ virtual class JUTFont* getFont();
    /* 0xAC */ virtual void unkVirtual_0xAC();
    /* 0xB0 */ virtual void unkVirtual_0xB0();
    /* 0xB4 */ virtual void setFontUndeleteFlag();
};

class J2DColorBlock {
public:
    JUTColor* getMatColor(u32 index) { return &mMatColor[index]; }
    u32 getMatSrc(u32 index) const { return mColorChan[index] & 1; }

    void setCullMode(u8 cullMode) { mCullMode = cullMode; }

    /* 0x00 */ JUTColor mMatColor[2];
    /* 0x08 */ u8 unk_0x08[0x0A - 0x08];
    /* 0x0A */ u16 mColorChan[4];
    /* 0x12 */ u8 mCullMode;
    /* 0x13 */ u8 unk_0x13;
}; // size 0x14

class J2DMaterial {
public:
    /* 0x08 */ virtual ~J2DMaterial();

    J2DColorBlock* getColorBlock() { return &mColorBlock; }
    J2DTevBlock* getTevBlock() { return mTevBlock; }
    s32 getMaterialAlphaCalc() const { return mMaterialAlphaCalc; }

    /* 0x04 */ J2DPane* mPane; // the pane drawn with the material
    /* 0x08 */ u8 unk_0x08[0x0E - 0x08];
    /* 0x0E */ u8 mVisible;
    /* 0x0F */ u8 mMaterialAlphaCalc;
    /* 0x10 */ J2DColorBlock mColorBlock;
    /* 0x24 */ u8 unk_0x24[0x70 - 0x24];
    /* 0x70 */ J2DTevBlock* mTevBlock;
    /* 0x74 */ u8 unk_0x74[0x88 - 0x74];
}; // size 0x88

/* Member names follow JSystem where the use is clear */
class J2DWindow : public J2DDrawPane {
public:
    /* 0x98 */ virtual void draw_private(const TBox2& box, const TBox2& contentsBox);
    /* 0x9C */ virtual void unkVirtual_0x9C();
    /* 0xA0 */ virtual void unkVirtual_0xA0();
    /* 0xA4 */ virtual void unkVirtual_0xA4();
    /* 0xA8 */ virtual bool setBlackWhite(JUTColor black, JUTColor white);
    /* 0xAC */ virtual void unkVirtual_0xAC();
    /* 0xB0 */ virtual void unkVirtual_0xB0();
    /* 0xB4 */ virtual void unkVirtual_0xB4();
    /* 0xB8 */ virtual void* getFrameTexture(u8 frame, u8 index);
    /* 0xBC */ virtual void* getContentsTexture(u8 index);
    /* 0xC0 */ virtual J2DMaterial* getFrameMaterial(u8 frame);
    /* 0xC4 */ virtual J2DMaterial* getContentsMaterial();

    void getContentsColor(JUTColor& color0, JUTColor& color1, JUTColor& color2, JUTColor& color3) const {
        color0 = mContentsColor[0];
        color1 = mContentsColor[1];
        color2 = mContentsColor[2];
        color3 = mContentsColor[3];
    }

    /* 0x0DC */ JSUPaneTree mPaneTree;
    /* 0x0F8 */ u8 unk_0x0F8[0x100 - 0x0F8];
    /* 0x100 */ JUTTexture* mFrameTexture[4];
    /* 0x110 */ JUTTexture* mContentsTexture;
    /* 0x114 */ TBox2 mContentsBounds;
    /* 0x124 */ JUTPalette* mPalette;
    /* 0x128 */ JUTColor mContentsColor[4];
    /* 0x138 */ JUTColor mWhite;
    /* 0x13C */ JUTColor mBlack;
    /* 0x140 */ s16 mMinWidth;
    /* 0x142 */ s16 mMinHeight;
    /* 0x144 */ u8 unk_0x144;
    /* 0x145 */ u8 unk_0x145[0x148 - 0x145];
};

/* The vertex color animation as C++ sees it; the loader fills it as J3DAnmVtxColorKey / J3DAnmVtxColorFull */
struct J2DAnmVtxColor {
    /* 0x08 */ virtual ~J2DAnmVtxColor();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void getColor(u8 tableNo, u16 index, GXColor* color) const;

    u16 getAnmTableNum(u8 index) const { return mAnmTableNum[index]; }

    /* 0x04 */ u8 unk_0x04[0x10 - 0x4];
    /* 0x10 */ u16 mAnmTableNum[2];
    /* 0x14 */ J3DAnmVtxColorIndexData* mVtxColorIndexData[2];
    /* 0x1C */ u16* mVtxColorIndexPointer[2];
};

struct J2DAnmVisibilityFull;

class J2DWindowEx : public J2DWindow {
public:
    const J2DAnmVtxColor* getAnmVtxColor() const { return (const J2DAnmVtxColor*)mAnmVtxColor; }

    u16& frameMaterialIndex(s32 frame) { return mFrameMaterialIndex[frame]; }
    J2DMaterial*& frameMaterial(s32 frame) { return mFrameMaterial[frame]; }
    u16& vtxColorIndex(int corner) { return mVtxColorIndex[corner]; }

    /* The preset a TEV stage is set to */
    enum stage_enum {
        STAGE_TEXTURE,
        STAGE_INTENSITY,
        STAGE_MODULATE,
        STAGE_BLACK_WHITE_TEXTURE,
        STAGE_BLACK_WHITE_INTENSITY
    };

    static void setMaterialAlpha(J2DMaterial* material, u8 alpha) {
        if (material != NULL) {
            J2DColorBlock* colorBlock = material->getColorBlock();
            if (colorBlock != NULL) {
                colorBlock->getMatColor(0)->a = alpha;
            }
        }
    }

    /* 0x148 */ J2DMaterial* mFrameMaterial[4];
    /* 0x158 */ u16 mFrameMaterialIndex[4];
    /* 0x160 */ J2DMaterial* mContentsMaterial;
    /* 0x164 */ u16 mContentsMaterialIndex;
    /* 0x166 */ u16 mAnmVisibilityIndex;
    /* 0x168 */ u16 mVtxColorIndex[4];
    /* 0x170 */ u8 unk_0x170; // bit per material allocated by the window itself, 0x10 for the contents
    /* 0x171 */ u8 unk_0x171[0x3];
    /* 0x174 */ void* unk_0x174;
    /* 0x178 */ const J3DAnmVtxColorKey* mAnmVtxColor;
    /* 0x17C */ u8 mAnmVtxColorFlag;
};

struct J2DWindowExMaterial {
    /* 0x00 */ J2DMaterial* mFrameMaterial[4];
    /* 0x10 */ J2DMaterial* mContentsMaterial;
};

class JSURandomInputStream;
class JKRArchive;
struct J2DScrnBlockHeader {
    /* 0x0 */ u32 mTag;
    /* 0x4 */ s32 mSize;
}; // size 0x8

/* A 'WIN2' block after its pane */
struct J2DWindowExInfo {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ u16 mFrameMaterialIndex[4];
    /* 0x18 */ u8 unk_0x18;
    /* 0x1A */ u16 mContentsX;
    /* 0x1C */ u16 mContentsY;
    /* 0x1E */ u16 mContentsWidth;
    /* 0x20 */ u16 mContentsHeight;
    /* 0x22 */ u16 mAnmVisibilityIndex;
    /* 0x24 */ u16 mContentsMaterialIndex;
    /* 0x26 */ u8 unk_0x26[0x2];
    /* 0x28 */ u16 mVtxColorIndex[4];
    /* 0x30 */ u32 mContentsColor[4];
}; // size 0x40

/* A 'TBX2' block after its pane; the string follows */
struct J2DTextBoxExInfo {
    /* 0x00 */ u16 unk_0x00;
    /* 0x02 */ u16 mAnmVisibilityIndex;
    /* 0x04 */ u16 mMaterialIndex;
    /* 0x06 */ s16 mCharSpacing;
    /* 0x08 */ s16 mLineSpacing;
    /* 0x0A */ u16 mFontSizeX;
    /* 0x0C */ u16 mFontSizeY;
    /* 0x0E */ u8 mHBinding;
    /* 0x0F */ u8 mVBinding;
    /* 0x10 */ u32 mCharColor;
    /* 0x14 */ u32 mGradientColor;
    /* 0x18 */ u8 mConnectParent;
    /* 0x19 */ u8 unk_0x19[0x1C - 0x19];
    /* 0x1C */ u16 mBufferSize; // 0xFFFF: just enough for the string
    /* 0x1E */ u16 mStringLength;
}; // size 0x20
struct J2DResReference;
class J2DAnmTransform;
class J2DAnmColor;

extern "C" {
void fn_80099E0C(J2DPicture* self);                                    /* J2DPicture::setBlendKonstColor */
void fn_8009990C(J2DPicture* self);                                    /* J2DPicture::setTevMode */
void fn_8009A0AC(J2DPicture* self, JUTColor* color);                   /* J2DPicture::getNewColor */
void fn_8005AD7C(void);                                                /* GXClearVtxDesc */
void fn_8009A250(J2DPicture* self, TVec2S16* texCoord, const JUTTexture* texture, s32 binding, s32 mirror,
                 bool rotate90);                                       /* J2DPicture::setTexCoord */
void fn_8009A214(J2DPicture* self, const JUTTexture* texture, s32 binding, s32 mirror,
                 bool rotate90);                                       /* J2DPicture::setTexCoord */
void fn_80095BCC(J2DPane* self, const TBox2& bounds);                  /* J2DPane::place */
void fn_800AFC6C(J2DMaterial* self);                                   /* J2DMaterial::animation */
void fn_800AF174(J2DMaterial* self);                                   /* J2DMaterial::setGX */
J2DPane* fn_80096668(J2DPane* self);                                   /* J2DPane::getParentPane */
void fn_8005D2D8(s32 chan, GXColor color);                             /* GXSetChanMatColor */
void fn_80046898(Mtx mtx);                                             /* PSMTXIdentity */
s32 fn_80086AF8(JSURandomInputStream* self, void* buffer, s32 length); /* JSUInputStream::read */
s32 fn_80086CC0(JSURandomInputStream* self, void* buffer, s32 length); /* JSURandomInputStream::peek */
s32 fn_80086D7C(JSURandomInputStream* self, s32 offset, s32 whence);   /* JSURandomInputStream::seek */
void fn_80096684(J2DPane* self, J2DPane* parent, JSURandomInputStream* stream); /* J2DPane::makePaneExStream */
void* fn_80084478(u32 size);                                           /* operator new[] */
void* fn_800844C4(u32 size, s32 alignment);                            /* operator new[] */
void fn_80095EAC(J2DPane* self, f32 width, f32 height);                /* J2DPane::resize */
J2DPane* fn_800961C8(J2DPane* self, u64 tag);                          /* J2DPane::search */
bool fn_80096328(J2DPane* self, const ResTIMG* img);                   /* J2DPane::isUsed */
void fn_80096578(J2DPane* self, s32 cullMode);                         /* J2DPane::setCullMode */
bool fn_800A3D2C(const J2DWindowEx* self, JUTColor* black, JUTColor* white); /* J2DWindowEx::getBlackWhite */
void fn_800A3670(J2DWindowEx* self, J3DTevStage* stage, J2DWindowEx::stage_enum type); /* J2DWindowEx::setStage */
bool fn_800A4580(const J2DWindowEx* self, u8 index);                   /* the frame material is set and not shared with an earlier one */
void fn_800AF5F4(J2DMaterial* self, J2DAnmColor* anm);                 /* J2DMaterial::setAnimation */
void fn_800468F8(const Mtx a, const Mtx b, Mtx ab);                    /* PSMTXConcat */
void fn_8005FDF4(const Mtx mtx, u32 id);                               /* GXLoadPosMtxImm */
void fn_8005FE94(u32 id);                                              /* GXSetCurrentMtx */
void fn_8005EE30(s32 table, s32 red, s32 green, s32 blue, s32 alpha);  /* GXSetTevSwapModeTable */
void fn_8005E8B8(u8 numIndStages);                                     /* GXSetNumIndStages */
void fn_8005E8DC(s32 tevStage);                                        /* GXSetTevDirect */
extern const f32 lbl_8053BA98;                                         /* 0.0f */
void fn_8009614C(J2DPane* self, const TBox2& bounds);                  /* J2DPane::clip */
void dtor_80092364(JUTTexture* self, s16 flag);                        /* JUTTexture::~JUTTexture */
void* fn_800953D4(J2DPane* self, s16 flag);                            /* J2DPane::~J2DPane */
void* fn_80094AA4(J2DPane* self, J2DPane* parent, bool visible, u64 tag, const TBox2& bounds); /* J2DPane::J2DPane */
extern void* lbl_804997E8[]; /* J2DScreen vtable */
J2DWindow* fn_800A0420(J2DWindow* self, s16 flag);                     /* J2DWindow::~J2DWindow */
void fn_800A1938(J2DWindow* self, JUTTexture* texture, JUTColor black, JUTColor white); /* J2DWindow::setTevMode */
void fn_800A15D8(J2DWindow* self, f32 x, f32 y, f32 width, f32 height); /* J2DWindow::drawContentsTexture */
void fn_800A21B4(J2DWindowEx* self);                                   /* J2DWindowEx::setMinSize */
void fn_800A2510(J2DWindowEx* self, const TBox2& box, const TBox2& contentsBox); /* J2DWindowEx::draw_private */
void fn_800A05FC(J2DWindow* self, const TBox2& box, const TBox2& contentsBox); /* J2DWindow::draw_private */
void fn_8009FCC0(J2DWindow* self, J2DPane* parent, JSURandomInputStream* stream, JKRArchive* archive); /* J2DWindow::private_readStream */
void fn_800A0CE4(J2DWindow* __restrict self, const JUTColor& __restrict color0, const JUTColor& __restrict color1,
                 const JUTColor& __restrict color2, const JUTColor& __restrict color3); /* J2DWindow::setContentsColor */
void* fn_80094C4C(void* self, u64 tag, const TBox2* bounds);           /* J2DPane::J2DPane(u64, const TBox2&) */
void fn_8009E904(J2DTextBox* self, J2DPane* parent, JSURandomInputStream* stream, JKRArchive* archive); /* J2DTextBox::private_readStream */
void fn_80097FE4(J2DPicture* self, const ResTIMG* img, const ResTLUT* tlut); /* J2DPicture::private_initiate */
void fn_80097B5C(J2DPicture* self, J2DPane* parent, JSURandomInputStream* stream, JKRArchive* archive); /* J2DPicture::private_readStream */
void fn_80094ED8(J2DPane* self, J2DPane* parent, JSURandomInputStream* stream); /* J2DPane::makePaneStream */
void* fn_80096948(J2DPane* self, JSURandomInputStream* stream, u32 resType, JKRArchive* archive); /* J2DPane::getPointer */
void fn_8009711C(s32* color);                                          /* JUtility::TColor::TColor */
void fn_80097128(void);                                                /* JGeometry::TVec2<s16>::TVec2 */
void fn_80099F5C(J2DPicture* self);                                    /* J2DPicture::setBlendKonstAlpha */
void fn_80098120(J2DPicture* self);                                    /* J2DPicture::initinfo */
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */
void dtor_80084580(void* ptr);                                         /* operator delete */
extern void* lbl_80499628[]; /* J2DPicture vtable */
extern void* lbl_80499948[]; /* J2DWindow vtable */
extern void* lbl_80499A18[]; /* J2DWindowEx vtable */
}

class JSURandomInputStream {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual s32 getAvailable() const;
    /* 0x10 */ virtual s32 skip(s32 amount);
    /* 0x14 */ virtual u32 readData(void* buffer, s32 length);
    /* 0x18 */ virtual s32 getLength() const;
    /* 0x1C */ virtual s32 getPosition() const;
    /* 0x20 */ virtual s32 seekPos(s32 offset, s32 whence);

    s32 readS32() {
        s32 value;
        fn_80086AF8(this, &value, sizeof(value));
        return value;
    }
    u32 readU32() {
        u32 value;
        fn_80086AF8(this, &value, sizeof(value));
        return value;
    }
    s16 readS16() {
        s16 value;
        fn_80086AF8(this, &value, sizeof(value));
        return value;
    }
    u16 readU16() {
        u16 value;
        fn_80086AF8(this, &value, sizeof(value));
        return value;
    }
    u8 readU8() {
        u8 value;
        fn_80086AF8(this, &value, sizeof(value));
        return value;
    }
    bool isGood() const { return mState == 0; }

    /* 0x04 */ u8 mState;
};

/* Slot names follow JSystem where the use is clear */
class JKRArchive {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual u32 getExpandedResSize(const void* resource) const;
};

struct JSUMemoryInputStream;

extern "C" {
extern u8 lbl_80499018[]; /* JSUIosBase vtable */
extern u8 lbl_80499028[]; /* JSURandomInputStream vtable */
extern u8 lbl_8049904C[]; /* JSUInputStream vtable */
extern u8 lbl_80499068[]; /* JSUMemoryInputStream vtable */
void* fn_80086A9C(void* self, s16 shouldDelete);                                   /* JSUInputStream::~JSUInputStream */
void fn_80087348(JSUMemoryInputStream* self, const void* buffer, s32 length);      /* JSUMemoryInputStream::setBuffer */
}

/* A JSUMemoryInputStream on the stack: its inline constructors and destructors, with the vtables by address */
struct JSUStackIosBase {
    JSUStackIosBase() {
        vtable = lbl_80499018;
        mState = 0;
    }

    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 mState;
};

struct JSUStackInputStream : public JSUStackIosBase {
    JSUStackInputStream() { vtable = lbl_8049904C; }
};

struct JSUStackRandomInputStream : public JSUStackInputStream {
    JSUStackRandomInputStream() { vtable = lbl_80499028; }
    ~JSUStackRandomInputStream() {
        vtable = lbl_80499028;
        fn_80086A9C(this, 0);
    }
};

struct JSUMemoryInputStream : public JSUStackRandomInputStream {
    JSUMemoryInputStream(const void* buffer, s32 length) {
        vtable = lbl_80499068;
        setBuffer(buffer, length);
    }
    ~JSUMemoryInputStream() { vtable = lbl_80499068; }

    void setBuffer(const void* buffer, s32 length) { fn_80087348(this, buffer, length); }

    JSURandomInputStream* getStream() { return (JSURandomInputStream*)this; }

    /* 0x08 */ const void* mBuffer;
    /* 0x0C */ s32 mLength;
    /* 0x10 */ s32 mPosition;
}; // size 0x14

struct ResNTAB;

/* JUTNameTab with its virtual destructor; the C code of this file uses the plain struct */
class JUTNameTabCpp {
public:
    /* 0x08 */ virtual ~JUTNameTabCpp();

    const ResNTAB* getResNameTable() const { return mNameTable; }

    /* 0x04 */ const ResNTAB* mNameTable;
    /* 0x08 */ u8 unk_0x08[0x8];
}; // size 0x10

/* Class, slot and parameter names follow JSystem (inferred) */
class J2DScreen : public J2DDrawPane {
public:
    /* 0x98 */ virtual J2DPane* createPane(const J2DScrnBlockHeader& header, JSURandomInputStream* stream, u32 flags, J2DPane* parent, JKRArchive* archive);

    /* 0x0DC */ u8 unk_0x0DC[0xF8 - 0x0DC];
    /* 0x0F8 */ const J2DAnmTransform* mTransform;
    /* 0x0FC */ u8 unk_0x0FC[0x100 - 0x0FC];
    /* 0x100 */ bool mScissor;
    /* 0x102 */ u16 mMaterialNum;
    /* 0x104 */ J2DMaterial* mMaterials;
    /* 0x108 */ J2DResReference* mTexRes;
    /* 0x10C */ J2DResReference* mFontRes;
    /* 0x110 */ JUTNameTabCpp* mNameTab;
    /* 0x114 */ JUTColor mColor;
};

class J2DGrafContext;
class J2DPictureEx;
struct J2DTextBoxEx;

/* The stream constructors used by J2DScreen::createPane */
extern "C" {
J2DPane* fn_80094DB8(J2DPane* self, J2DPane* parent, JSURandomInputStream* stream, bool isEx);                      /* J2DPane::J2DPane */
J2DPicture* fn_800971F8(J2DPicture* self, J2DPane* parent, JSURandomInputStream* stream, J2DMaterial* materials);   /* J2DPicture::J2DPicture */
J2DTextBox* fn_8009E0BC(J2DTextBox* self, J2DPane* parent, JSURandomInputStream* stream, JKRArchive* archive);      /* J2DTextBox::J2DTextBox */
J2DTextBox* fn_8009E150(J2DTextBox* self, J2DPane* parent, JSURandomInputStream* stream, u32 flags, J2DMaterial* materials); /* J2DTextBox::J2DTextBox */
J2DWindow* fn_8009F6B4(J2DWindow* self, J2DPane* parent, JSURandomInputStream* stream, JKRArchive* archive);        /* J2DWindow::J2DWindow */
J2DWindow* fn_8009F760(J2DWindow* self, J2DPane* parent, JSURandomInputStream* stream, J2DMaterial* materials);     /* J2DWindow::J2DWindow */
J2DWindowEx* fn_800A1EAC(J2DWindowEx* self, J2DPane* parent, JSURandomInputStream* stream, u32 flags, J2DMaterial* materials); /* J2DWindowEx::J2DWindowEx */
J2DPictureEx* fn_800B1A60(J2DPictureEx* self, J2DPane* parent, JSURandomInputStream* stream, u32 flags, J2DMaterial* materials); /* J2DPictureEx::J2DPictureEx */
J2DTextBoxEx* fn_800B6158(J2DTextBoxEx* self, J2DPane* parent, JSURandomInputStream* stream, u32 flags, J2DMaterial* materials); /* J2DTextBoxEx::J2DTextBoxEx */
}

extern "C" {
extern u8 lbl_80499520[]; /* J2DOrthoGraph vtable */
extern u8 lbl_80499548[]; /* J2DGrafContext vtable */
void* fn_800937B0(void* self, f32 x, f32 y, f32 width, f32 height, f32 far, f32 near); /* J2DOrthoGraph::J2DOrthoGraph */
void fn_80093894(void* self);                                                          /* J2DOrthoGraph::setPort */
void fn_8009556C(J2DPane* self, f32 x, f32 y, const J2DGrafContext* grafContext, bool clip, bool visible); /* J2DPane::draw */
void fn_80060138(u32* left, u32* top, u32* width, u32* height);                        /* GXGetScissor */
void fn_800600C0(u32 left, u32 top, u32 width, u32 height);                            /* GXSetScissor */
void fn_8005A464(s32 attr, s32 type);                                                  /* GXSetVtxDesc */
void fn_8005B93C(u8 numTexGens);                                                       /* GXSetNumTexGens */
void fn_8005C46C(s32 cullMode);                                                        /* GXSetCullMode */
void fn_8005D404(s32 chan, u8 enable, s32 ambSrc, s32 matSrc, u32 lightMask, s32 diffuseFunc, s32 attnFunc); /* GXSetChanCtrl */
void fn_8005E9E0(s32 tevStage, s32 mode);                                              /* GXSetTevOp */
void fn_8005EF80(s32 tevStage, s32 coord, u32 map, s32 color);                         /* GXSetTevOrder */
void fn_8005F11C(u8 numTevStages);                                                     /* GXSetNumTevStages */
}

/* A J2DOrthoGraph on the stack: its constructor and inline destructor, with the vtables by address */
struct J2DStackOrthoGraph {
    J2DStackOrthoGraph(f32 x, f32 y, f32 width, f32 height, f32 far, f32 near) {
        fn_800937B0(this, x, y, width, height, far, near);
    }
    ~J2DStackOrthoGraph() {
        vtable = lbl_80499520;
        vtable = lbl_80499548;
    }

    void setPort() { fn_80093894(this); }

    const J2DGrafContext* getGraf() const { return (const J2DGrafContext*)this; }

    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[0xD0];
}; // size 0xD4

/* The 'INF1' block of a screen resource */
struct J2DScrnInfoHeader {
    /* 0x00 */ u32 mTag;
    /* 0x04 */ u32 mSize;
    /* 0x08 */ u16 mWidth;
    /* 0x0A */ u16 mHeight;
    /* 0x0C */ u32 mColor;
}; // size 0x10

/* The animation type each loader block belongs to */
enum J2DAnmKind {
    J2DAnmKind_Transform = 0,
    J2DAnmKind_Color = 1,
    J2DAnmKind_TexPattern = 2,
    J2DAnmKind_TextureSRTKey = 4,
    J2DAnmKind_TevRegKey = 5,
    J2DAnmKind_Visibility = 6,
    J2DAnmKind_VtxColor = 7
};

/* The J2D animations a screen hands to its materials; names follow JSystem (inferred) */
class J2DAnmBase {
public:
    /* 0x08 */ virtual ~J2DAnmBase();
    /* 0x0C */ virtual void searchUpdateMaterialID(J2DScreen* screen);

    J2DAnmKind getKind() const { return mKind; }

    /* 0x04 */ u8 unk_0x04[0x0C - 0x04];
    /* 0x0C */ J2DAnmKind mKind;
}; // size 0x10

class J2DAnmTextureSRTKey : public J2DAnmBase {
public:
    u16 getUpdateMaterialNum() const { return mTrackNum / 3; }
    u16 getUpdateMaterialID(u16 index) const { return mUpdateMaterialID[index]; }

    /* 0x10 */ u8 unk_0x10[0x14 - 0x10];
    /* 0x14 */ u16 mTrackNum;
    /* 0x16 */ u8 unk_0x16[0x34 - 0x16];
    /* 0x34 */ u16* mUpdateMaterialID;
};

class J2DAnmColor : public J2DAnmBase {
public:
    u16 getUpdateMaterialNum() const { return mUpdateMaterialNum; }
    u16 getUpdateMaterialID(u16 index) const { return mUpdateMaterialID[index]; }

    /* 0x10 */ u8 unk_0x10[0x18 - 0x10];
    /* 0x18 */ u16 mUpdateMaterialNum;
    /* 0x1C */ u16* mUpdateMaterialID;
};

class J2DAnmTexPattern : public J2DAnmBase {
public:
    u16 getUpdateMaterialNum() const { return mUpdateMaterialNum; }
    u16 getUpdateMaterialID(u16 index) const { return mUpdateMaterialID[index]; }

    /* 0x10 */ u8 unk_0x10[0x1A - 0x10];
    /* 0x1A */ u16 mUpdateMaterialNum;
    /* 0x1C */ u16* mUpdateMaterialID;
};

class J2DAnmTevRegKey : public J2DAnmBase {
public:
    u16 getCRegUpdateMaterialNum() const { return mCRegUpdateMaterialNum; }
    u16 getKRegUpdateMaterialNum() const { return mKRegUpdateMaterialNum; }
    u16 getCRegUpdateMaterialID(u16 index) const { return mCRegUpdateMaterialID[index]; }
    u16 getKRegUpdateMaterialID(u16 index) const { return mKRegUpdateMaterialID[index]; }

    /* 0x10 */ u16 mCRegUpdateMaterialNum;
    /* 0x12 */ u16 mKRegUpdateMaterialNum;
    /* 0x14 */ u8 unk_0x14[0x24 - 0x14];
    /* 0x24 */ u16* mCRegUpdateMaterialID;
    /* 0x28 */ u8 unk_0x28[0x38 - 0x28];
    /* 0x38 */ u16* mKRegUpdateMaterialID;
};

extern "C" {
void fn_800AF738(J2DMaterial* self, J2DAnmTextureSRTKey* anm); /* J2DMaterial::setAnimation */
void fn_800AF8DC(J2DMaterial* self, J2DAnmTexPattern* anm);    /* J2DMaterial::setAnimation */
void fn_800AFA70(J2DMaterial* self, J2DAnmTevRegKey* anm);     /* J2DMaterial::setAnimation */
}
#pragma cplusplus reset

void* fn_800832A0(const char* name, void* fileLoader); /* JKRFileLoader::getGlbResource */
void* fn_800A68D4(J2DDataManage* self, const char* name); /* J2DDataManage::get */
extern J2DDataManage* lbl_8053A9B0;                    /* J2DScreen::mDataManage */

extern void* lbl_80499888[]; /* J2DTextBox vtable */
extern void* lbl_804994B0[]; /* JUTNameTab vtable */
extern void* lbl_80499AFC[];
extern void* lbl_80499B10[];
extern u8 lbl_80499AE8[];
extern void* lbl_80499B5C[]; /* J3DAnmBase vtable */
extern void* lbl_8049A338[]; /* J3DAnmColor vtable */

extern const J3DTevStageInfo lbl_80463250;    /* j3dDefaultTevStageInfo */
extern J3DTevSwapModeInfo lbl_8053BB10;       /* j3dDefaultTevSwapMode */

struct JKRHeap;
extern struct JKRHeap* lbl_8053A8A8; /* JKRHeap::sSystemHeap */
extern char* lbl_8053A9A0;           /* J2DPrint::mStrBuff */
extern u8 lbl_8053A9A4;              /* J2DPrint::mHeapFlag */
extern u32 lbl_8053A9A8;             /* J2DPrint::mStrBuffSize */

void* fn_80084514(u32 size, struct JKRHeap* heap, s32 alignment); /* operator new[] */
void dtor_80084580(void* ptr);
void fn_800845A4(void* ptr); /* operator delete[] */
void fn_800A66B8(J3DTevStage* self, const J3DTevStageInfo* info);
void* fn_800A63F4(const void* base, u32 offset);
void* fn_800A64CC(const void* base, u32 offset);
J3DAnmVtxColorIndexData* fn_800A6484(const void* base, u32 offset);
void* fn_800A643C(const void* base, u32 offset);
void* fn_800A6454(const void* base, u32 offset);
void* fn_800A646C(const void* base, u32 offset);

void fn_800A55E4(J3DAnmKeyLoader* self, J3DAnmTransformKey* anm, const J3DAnmTransformKeyData* data);
void fn_800A56A8(J3DAnmKeyLoader* self, J3DAnmTextureSRTKey* __restrict anm, const J3DAnmTextureSRTKeyData* __restrict data);
void* fn_800A64B4(const void* base, u32 offset);
void fn_800A58BC(J3DAnmKeyLoader* self, J3DAnmColorKey* anm, const J3DAnmColorKeyData* data);
void fn_800A59D0(J3DAnmKeyLoader* self, J3DAnmVtxColorKey* __restrict anm, const J3DAnmVtxColorKeyData* __restrict data);
void fn_800A6040(J3DAnmKeyLoader* self, J3DAnmTevRegKey* __restrict anm, const J3DAnmTevRegKeyData* __restrict data);
void* fn_800A640C(const void* base, u32 offset);
void* fn_800A6424(const void* base, u32 offset);
void fn_800A55BC(J3DAnmKeyLoader* self, const J3DAnmTransformKeyData* data); /* readAnmTransform */
void fn_800A5680(J3DAnmKeyLoader* self, const J3DAnmTransformKeyData* data); /* readAnmTextureSRT */
void fn_800A5894(J3DAnmKeyLoader* self, const J3DAnmColorKeyData* data);     /* readAnmColor */
void fn_800A59A8(J3DAnmKeyLoader* self, const J3DAnmVtxColorKeyData* data);  /* readAnmVtxColor */
void fn_800A6018(J3DAnmKeyLoader* self, const J3DAnmTransformKeyData* data); /* readAnmTevReg */
void* fn_800A649C(const void* base, u32 offset);
void* fn_800A64E4(const void* base, u32 offset);
u16* fn_800A64FC(const void* base, u32 offset);
s16* fn_800A6514(const void* base, u32 offset);
f32* fn_800A652C(const void* base, u32 offset);
void* fn_800A6544(const void* base, u32 offset);
void fn_8008E9B8(void* nameTab, const void* resource);
void* fn_800948E0(void* pane);
void* fn_8009DB08(const char* name);
void fn_8009E6DC(J2DTextBox* self, const void* font, const char* string, s16 length, s32 hBinding, s32 vBinding);

static inline u16 J3DAnmVtxColorKey_getAnmTableNum(const J3DAnmVtxColorKey* self, u8 index) {
    return self->mAnmTableNum[index];
}

static inline void J3DTevStage_setTevSwapModeInfo(J3DTevStage* self, const J3DTevSwapModeInfo* info) {
    self->mTevSwapModeInfo = (self->mTevSwapModeInfo & ~0x0C) | (info->mTexSel << 2);
    self->mTevSwapModeInfo = (self->mTevSwapModeInfo & ~0x03) | info->mRasSel;
}

#pragma cplusplus on
static inline void J2DTevStage_setTevColorAB(J3DTevStage* self, u32 a, u32 b) {
    self->mTevColorAB = (a << 4) | b;
}

static inline void J2DTevStage_setTevColorCD(J3DTevStage* self, u8 c, u8 d) {
    self->mTevColorCD = (c << 4) | d;
}

static inline void J2DTevStage_setTevColorOp(J3DTevStage* self, u8 op, u8 bias, u8 scale, u8 clamp, u8 reg) {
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

static inline void J2DTevStage_setTevAlphaABCD(J3DTevStage* self, u32 a, u8 b, u8 c, u8 d) {
    self->mTevAlphaAB = (self->mTevAlphaAB & ~0xE0) | (a << 5);
    self->mTevAlphaAB = (self->mTevAlphaAB & ~0x1C) | (b << 2);
    self->mTevAlphaAB = (self->mTevAlphaAB & ~0x03) | (c >> 1);
    self->mTevSwapModeInfo = (self->mTevSwapModeInfo & ~0x80) | (c << 7);
    self->mTevSwapModeInfo = (self->mTevSwapModeInfo & ~0x70) | (d << 4);
}

static inline void J2DTevStage_setTevAlphaOp(J3DTevStage* self, u8 op, u8 bias, u8 scale, u8 clamp, u8 reg) {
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

extern "C" J2DPicture* fn_80097064(J2DPicture* self) {
    fn_800948E0(self);
    *(void**)self = lbl_80499628;
    fn_80066FFC(self->mTexCoord, (void*)fn_80097128, 0, sizeof(TVec2S16), 4);
    self->mPalette = 0;
    self->mWhite.set(0xFFFFFFFF);
    self->mBlack.set(0xFFFFFFFF);
    fn_80066FFC(self->mCornerColor, (void*)fn_8009711C, 0, sizeof(JUTColor), 4);
    self->mBlendKonstColor.set(0xFFFFFFFF);
    self->mBlendKonstAlpha.set(0xFFFFFFFF);
    for (s32 i = 0; i < 4; i++) {
        self->mTexture[i] = 0;
    }
    self->unk_0x111 = 0;
    self->mTextureNum = 0;
    fn_80098120(self);
    return self;
}
#pragma cplusplus reset

void fn_8009711C(s32 *arg0) {
    *arg0 = -1;
}

void fn_80097128(void) {

}

#pragma cplusplus on
#pragma auto_inline off /* called, not inlined, by J2DScreen::createPane */
extern "C" J2DPicture* fn_8009712C(J2DPicture* self, J2DPane* parent, JSURandomInputStream* stream, JKRArchive* archive) {
    fn_800948E0(self);
    *(void**)self = lbl_80499628;
    fn_80066FFC(self->mTexCoord, (void*)fn_80097128, 0, sizeof(TVec2S16), 4);
    self->mPalette = 0;
    self->mWhite.set(0xFFFFFFFF);
    self->mBlack.set(0xFFFFFFFF);
    fn_80066FFC(self->mCornerColor, (void*)fn_8009711C, 0, sizeof(JUTColor), 4);
    self->mBlendKonstColor.set(0xFFFFFFFF);
    self->mBlendKonstAlpha.set(0xFFFFFFFF);
    fn_80097B5C(self, parent, stream, archive);
    return self;
}
#pragma auto_inline reset
#pragma cplusplus reset

s32 fn_800977E4(void) {
    return 0;
}

void fn_800977EC(void) {

}

s32 fn_800977F0(void) {
    return 0;
}

s32 fn_800977F8(void) {
    return 1;
}

#pragma cplusplus on
extern "C" J2DPicture* fn_80097800(J2DPicture* self, const ResTIMG* img) {
    fn_800948E0(self);
    *(void**)self = lbl_80499628;
    fn_80066FFC(self->mTexCoord, (void*)fn_80097128, 0, sizeof(TVec2S16), 4);
    self->mWhite.set(0xFFFFFFFF);
    self->mBlack.set(0xFFFFFFFF);
    fn_80066FFC(self->mCornerColor, (void*)fn_8009711C, 0, sizeof(JUTColor), 4);
    self->mBlendKonstColor.set(0xFFFFFFFF);
    self->mBlendKonstAlpha.set(0xFFFFFFFF);
    self->mTexture[0] = 0;
    self->mTexture[1] = 0;
    self->mTexture[2] = 0;
    self->mTexture[3] = 0;
    self->unk_0x111 = 0;
    self->mTextureNum = 0;
    if (img != 0) {
        self->append(img, lbl_8053B9D8);
    }
    self->mPalette = 0;
    fn_80098120(self);
    return self;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" bool fn_800978E8(J2DPicture* self, const ResTIMG* img, f32 blend) {
    return self->insert(img, self->mTextureNum, blend);
}

extern "C" bool fn_80097918(J2DPicture* self, const ResTIMG* img, u8 index, f32 blend) {
    return self->insert(img, 0, index, blend);
}

extern "C" bool fn_8009794C(J2DPicture* self, const char* name, f32 blend) {
    return self->insert(name, self->mTextureNum, blend);
}

extern "C" bool fn_8009797C(J2DPicture* self, const char* name, u8 index, f32 blend) {
    return self->insert(name, 0, index, blend);
}

extern "C" bool fn_800979B0(J2DPicture* self, JUTTexture* texture, f32 blend) {
    return self->insert(texture, self->mTextureNum, blend);
}

extern "C" J2DPicture* fn_800979E0(J2DPicture* self, u64 tag, const TBox2* bounds, const ResTIMG* img, const ResTLUT* tlut) {
    fn_80094C4C(self, tag, bounds);
    *(void**)self = lbl_80499628;
    fn_80066FFC(self->mTexCoord, (void*)fn_80097128, 0, sizeof(TVec2S16), 4);
    self->mPalette = 0;
    self->mWhite.set(0xFFFFFFFF);
    self->mBlack.set(0xFFFFFFFF);
    fn_80066FFC(self->mCornerColor, (void*)fn_8009711C, 0, sizeof(JUTColor), 4);
    self->mBlendKonstColor.set(0xFFFFFFFF);
    self->mBlendKonstAlpha.set(0xFFFFFFFF);
    self->mTexture[0] = 0;
    self->mTexture[1] = 0;
    self->mTexture[2] = 0;
    self->mTexture[3] = 0;
    self->unk_0x111 = 0;
    self->mTextureNum = 0;
    fn_80097FE4(self, img, tlut);
    fn_80098120(self);
    return self;
}

/* J2DPicture::setBlendRatio */
extern "C" void fn_80097AC0(J2DPicture* self, f32 ratio0, f32 ratio1, f32 ratio2, f32 ratio3, f32 ratio4, f32 ratio5,
                            f32 ratio6, f32 ratio7) {
    self->setBlendColorRatio(ratio0, ratio1, ratio2, ratio3, ratio4, ratio5, ratio6, ratio7);
    self->setBlendAlphaRatio(ratio0, ratio1, ratio2, ratio3, ratio4, ratio5, ratio6, ratio7);
}

extern "C" void fn_80097B5C(J2DPicture* self, J2DPane* parent, JSURandomInputStream* stream, JKRArchive* archive) {
    const ResTIMG* img;
    const ResTLUT* tlut;
    s32 position = stream->getPosition();
    J2DScrnBlockHeader header;
    fn_80086AF8(stream, &header, sizeof(header));
    self->mKind = header.mTag;
    fn_80094ED8(self, parent, stream);

    u8 flags = 0;
    u8 paramCount = stream->readU8();
    img = (const ResTIMG*)fn_80096948(self, stream, 'TIMG', archive);
    tlut = (const ResTLUT*)fn_80096948(self, stream, 'TLUT', archive);
    u8 binding = stream->readU8();

    paramCount -= 3;
    if (paramCount != 0) {
        flags = stream->readU8();
        paramCount--;
    }
    if (paramCount != 0) {
        stream->readU8();
        paramCount--;
    }
    self->mBlack = JUTColor(0);
    self->mWhite = JUTColor(0xFFFFFFFF);
    if (paramCount != 0) {
        self->mBlack = JUTColor(stream->readU32());
        paramCount--;
    }
    if (paramCount != 0) {
        self->mWhite = JUTColor(stream->readU32());
        paramCount--;
    }
    self->setCornerColor(JUTColor(0xFFFFFFFF), JUTColor(0xFFFFFFFF), JUTColor(0xFFFFFFFF), JUTColor(0xFFFFFFFF));
    for (s32 i = 0; paramCount != 0 && i < 4; i++) {
        self->mCornerColor[i] = JUTColor(stream->readU32());
        paramCount--;
    }
    fn_80086D7C(stream, position + header.mSize, 0);

    self->mTexture[0] = 0;
    self->mTexture[1] = 0;
    self->mTexture[2] = 0;
    self->mTexture[3] = 0;
    self->mTextureNum = 0;
    self->unk_0x111 = 1;
    if (img != 0) {
        self->mTexture[0] = new JUTTexture(img, 0);
        self->mTextureNum++;
    }
    if (tlut != 0) {
        self->mPalette = new JUTPalette(0, tlut);
        fn_800926F0(self->mTexture[0], self->mPalette);
    }
    fn_8009A214(self, self->mTexture[0], binding, flags & 3, (flags >> 2) & 1);
    self->setBlendRatio(1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
}

/* J2DPicture::initiate */
extern "C" void fn_80097F50(J2DPicture* self, const ResTIMG* img, const ResTLUT* tlut) {
    fn_80097FE4(self, img, tlut);
    if (self->mTexture[0] != 0) {
        fn_80095BCC(self, TBox2(0.0f, 0.0f, self->mTexture[0]->getWidth(), self->mTexture[0]->getHeight()));
    }
}

#pragma cplusplus on
extern "C" void fn_80097FE4(J2DPicture* self, const ResTIMG* img, const ResTLUT* tlut) {
    if (self->mTextureNum != 0) {
        return;
    }
    if (img != 0) {
        if (self->mTexture[0] == 0) {
            self->mTexture[0] = new JUTTexture(img, 0);
            if (self->mTexture[0] != 0) {
                self->mTextureNum++;
                self->unk_0x111 = (self->unk_0x111 & 0xE) | 1;
            }
        } else {
            fn_800923D8(self->mTexture[0], img, 0);
            self->mTextureNum++;
            self->unk_0x111 = (self->unk_0x111 & 0xE) | 1;
        }
    }
    self->mPalette = 0;
    if (tlut != 0 && self->mPalette == 0) {
        self->mPalette = new JUTPalette(0, tlut);
        if (self->mTexture[0] != 0) {
            fn_800926F0(self->mTexture[0], self->mPalette);
        }
    }
}

#pragma cplusplus on
extern "C" void fn_80098120(J2DPicture* self) {
    self->mKind = 'PIC1';
    fn_8009A214(self, 0, 0xF, 0, false);
    self->setBlendRatio(1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
    self->mBlack = JUTColor(0);
    self->mWhite = JUTColor(0xFFFFFFFF);
    self->setCornerColor(JUTColor(0xFFFFFFFF), JUTColor(0xFFFFFFFF), JUTColor(0xFFFFFFFF), JUTColor(0xFFFFFFFF));
}
#pragma cplusplus reset

#pragma cplusplus reset

/* J2DPicture::~J2DPicture */
extern "C" void* dtor_8009828C(J2DPicture* self, s16 flag) {
    if (self != 0) {
        *(void**)self = lbl_80499628;
        for (s32 i = 0; i < 4; i++) {
            if (self->unk_0x111 & (1 << i)) {
                dtor_80092364(self->mTexture[i], 1);
            }
        }
        dtor_80084580(self->mPalette);
        fn_800953D4(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern "C" bool fn_80098328(J2DPicture* self, u8 num) {
    for (u8 i = 0; i < num; i++) {
        if (i >= 4) {
            return false;
        }
        if (self->mTexture[i] == 0) {
            self->mTexture[i] = new JUTTexture();
            if (self->mTexture[i] == 0) {
                return false;
            }
            self->unk_0x111 |= 1 << i;
        }
    }
    return true;
}

#pragma cplusplus on
extern "C" void fn_80092584(JUTTexture* self, const ResTIMG* img, JUTPalette* palette); /* JUTTexture::storeTIMG */
extern "C" bool fn_80098408(J2DPicture* self, const ResTIMG* img, JUTPalette* palette, u8 index, f32 blend) {
    if (img == 0 || self->mTextureNum >= 4 || index >= 4 || index > self->mTextureNum) {
        return false;
    }

    u8 tlutID = 0;
    if (img->indexTexture != 0 && palette == 0) {
        tlutID = self->getUsableTlut(self->mTextureNum);
    }

    JUTTexture* texture;
    if (self->mTexture[self->mTextureNum] == 0) {
        texture = new JUTTexture(img, tlutID);
        if (palette != 0) {
            fn_80092584(texture, img, palette);
        }
        for (u8 i = 3; i > index; i--) {
            self->mTexture[i] = self->mTexture[i - 1];
            self->mBlendColorRatio[i] = self->mBlendColorRatio[i - 1];
            self->mBlendAlphaRatio[i] = self->mBlendAlphaRatio[i - 1];
        }
        self->unk_0x111 = (self->unk_0x111 & ((1 << index) - 1)) | ((self->unk_0x111 & ~((1 << index) - 1)) << 1);
        self->unk_0x111 |= 1 << index;
    } else {
        texture = self->mTexture[self->mTextureNum];
        if (palette == 0) {
            fn_800923D8(texture, img, tlutID);
        } else {
            fn_80092584(texture, img, palette);
        }
        u8 allocated[4];
        allocated[0] = self->unk_0x111 & 1;
        allocated[1] = (self->unk_0x111 >> 1) & 1;
        allocated[2] = (self->unk_0x111 >> 2) & 1;
        allocated[3] = (self->unk_0x111 >> 3) & 1;
        for (u8 i = self->mTextureNum; i > index; i--) {
            self->mTexture[i] = self->mTexture[i - 1];
            allocated[i] = allocated[i - 1];
            self->mBlendColorRatio[i] = self->mBlendColorRatio[i - 1];
            self->mBlendAlphaRatio[i] = self->mBlendAlphaRatio[i - 1];
        }
        self->unk_0x111 = 0;
        for (u8 i = 0; i < 4; i++) {
            if (allocated[i] != 0) {
                self->unk_0x111 |= 1 << i;
            }
        }
        self->unk_0x111 |= 1 << index;
    }
    self->mTexture[index] = texture;
    self->mBlendColorRatio[index] = blend;
    self->mBlendAlphaRatio[index] = blend;
    if (self->mTextureNum == 0 && self->mTexture[0] != 0) {
        fn_80095BCC(self, TBox2(0.0f, 0.0f, self->mTexture[0]->getWidth(), self->mTexture[0]->getHeight()));
        fn_8009A214(self, 0, 0xF, 0, false);
    }
    self->mTextureNum++;
    fn_80099E0C(self);
    fn_80099F5C(self);
    return true;
}
#pragma cplusplus reset

extern "C" bool fn_80098734(J2DPicture* self, const char* name, JUTPalette* palette, u8 index, f32 blend) {
    return self->insert((const ResTIMG*)fn_8009DB08(name), palette, index, blend);
}

#pragma cplusplus on
extern "C" bool fn_800987AC(J2DPicture* self, JUTTexture* texture, u8 index, f32 blend) {
    if (texture == 0 || self->mTextureNum >= 4 || index >= 4 || index > self->mTextureNum) {
        return false;
    }
    if (self->mTexture[3] != 0 && (self->unk_0x111 & 8)) {
        dtor_80092364(self->mTexture[3], 1);
        self->unk_0x111 &= 7;
    }
    for (u8 i = 3; i > index; i--) {
        self->mTexture[i] = self->mTexture[i - 1];
        self->mBlendColorRatio[i] = self->mBlendColorRatio[i - 1];
        self->mBlendAlphaRatio[i] = self->mBlendAlphaRatio[i - 1];
    }
    self->unk_0x111 = (self->unk_0x111 & ((1 << index) - 1)) | ((self->unk_0x111 & ~((1 << index) - 1)) << 1);
    self->mTexture[index] = texture;
    self->unk_0x111 &= ~(1 << index);
    self->mBlendColorRatio[index] = blend;
    self->mBlendAlphaRatio[index] = blend;
    if (self->mTextureNum == 0 && self->mTexture != 0) {
        fn_80095BCC(self, TBox2(0.0f, 0.0f, self->mTexture[0]->getWidth(), self->mTexture[0]->getHeight()));
        fn_8009A214(self, 0, 0xF, 0, false);
    }
    self->mTextureNum++;
    fn_80099E0C(self);
    fn_80099F5C(self);
    return true;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" bool fn_80098984(J2DPicture* self, u8 index) {
    if (self->mTextureNum <= index || self->mTextureNum == 1) {
        return false;
    }
    if (self->unk_0x111 & (1 << index)) {
        dtor_80092364(self->mTexture[index], 1);
    }
    for (u8 i = index; i < self->mTextureNum - 1; i++) {
        self->mTexture[i] = self->mTexture[i + 1];
        self->mBlendColorRatio[i] = self->mBlendColorRatio[i + 1];
        self->mBlendAlphaRatio[i] = self->mBlendAlphaRatio[i + 1];
    }
    self->mTexture[self->mTextureNum - 1] = 0;
    self->unk_0x111 = (self->unk_0x111 & ((1 << index) - 1)) | ((self->unk_0x111 & ~((1 << (index + 1)) - 1)) >> 1);
    self->mTextureNum--;
    fn_80099E0C(self);
    fn_80099F5C(self);
    return true;
}
#pragma cplusplus reset

extern "C" bool fn_80098AB4(J2DPicture* self, JUTTexture* texture) {
    u8 i;

    for (i = 0; i < self->mTextureNum; i++) {
        if (self->mTexture[i] == texture) {
            break;
        }
    }
    return self->remove(i);
}

extern "C" const ResTIMG* fn_80098B14(J2DPicture* self, const ResTIMG* img, u8 index) {
    if (index > self->mTextureNum || index >= 4 || img == 0) {
        return 0;
    }
    if (index < self->mTextureNum) {
        const ResTIMG* oldImg = self->getTexture(index)->getTexInfo();
        u8 tlutID = 0;

        if (img->indexTexture != 0) {
            tlutID = self->getUsableTlut(index);
        }
        fn_800923D8(self->getTexture(index), img, tlutID);
        return oldImg;
    }
    self->append(img, lbl_8053B9D8);
    return 0;
}

/* J2DPicture::getTexture */
extern "C" JUTTexture* fn_80098BFC(const J2DPicture* self, u8 index) {
    if (index < 4) {
        return self->mTexture[index];
    }
    return 0;
}

extern "C" const ResTIMG* fn_80098C20(J2DPicture* self, const char* name, u8 index) {
    return self->changeTexture((const ResTIMG*)fn_8009DB08(name), index);
}

extern "C" void fn_800925B8(JUTTexture* self, const ResTIMG* img, JUTPalette* palette, s32 tlutName); /* JUTTexture::storeTIMG */
extern "C" s32 fn_8009A69C(J2DPicture* self, const ResTIMG* img, u8 index);
extern "C" const ResTIMG* fn_80098C78(J2DPicture* self, const ResTIMG* img, u8 index, JUTPalette* palette) {
    if (index > self->mTextureNum || index >= 4 || img == 0) {
        return 0;
    }
    if (index < self->mTextureNum) {
        const ResTIMG* oldImg = self->getTexture(index)->getTexInfo();
        s32 tlutName = 0;

        if (img->indexTexture != 0) {
            u8 tlutID = self->getUsableTlut(index);
            tlutName = fn_8009A69C(self, img, tlutID);
        }
        fn_800925B8(self->getTexture(index), img, palette, tlutName);
        return oldImg;
    }
    self->append(img, palette, lbl_8053B9D8);
    return 0;
}

extern "C" bool fn_80098D80(J2DPicture* self, const ResTIMG* img, JUTPalette* palette, f32 blend) {
    return self->insert(img, palette, self->mTextureNum, blend);
}

extern "C" const ResTIMG* fn_80098DB0(J2DPicture* self, const char* name, u8 index, JUTPalette* palette) {
    return self->changeTexture((const ResTIMG*)fn_8009DB08(name), index, palette);
}

extern "C" void fn_80098E18(J2DPicture* self, f32 x, f32 y) {
    Mtx mtx;

    fn_80046898(mtx);
    self->drawSelf(x, y, &mtx);
}

/* J2DPicture::drawSelf */
extern "C" void fn_80098E80(J2DPicture* self, f32 x, f32 y, Mtx* mtx) {
    if (self->mTexture[0] != 0 && self->mTextureNum != 0) {
        self->drawFullSet(self->mGlobalBounds.i.x + x, self->mGlobalBounds.i.y + y, self->mBounds.getWidth(),
                          self->mBounds.getHeight(), mtx);
    }
}

extern "C" void fn_80098EEC(J2DPicture* self, Mtx* mtx) {
    if (self->mTexture[0] != 0 && self->mTextureNum != 0) {
        self->drawTexCoord(self->mBounds.i.x, self->mBounds.i.y, self->mTexCoord[0].x, self->mTexCoord[0].y,
                           self->mTexCoord[1].x, self->mTexCoord[1].y, self->mTexCoord[2].x, self->mTexCoord[2].y,
                           self->mTexCoord[3].x, self->mTexCoord[3].y, mtx);
    }
}

extern "C" void fn_80098F60(J2DPicture* self, f32 x, f32 y, f32 width, f32 height, bool mirrorX, bool mirrorY,
                            bool rotate90) {
    if (self->unk_0xB0 != 0 && self->mTextureNum != 0 && self->mTexture[0] != 0) {
        for (u8 i = 0; i < self->mTextureNum; i++) {
            self->load(i);
        }

        fn_8005B93C(self->mTextureNum);
        self->mColorAlpha = self->mAlpha;

        JUTColor color[4];
        fn_8009A0AC(self, color);
        fn_8009990C(self);

        self->makeMatrix(x, y, 0.0f, 0.0f);
        fn_8005FDF4(self->mPositionMtx, 0);
        fn_8005FE94(0);

        fn_8005AD7C();
        fn_8005A464(9, 1);             /* GX_VA_POS, GX_DIRECT */
        fn_8005A464(11, 1);            /* GX_VA_CLR0, GX_DIRECT */
        fn_8005A464(13, 1);            /* GX_VA_TEX0, GX_DIRECT */
        fn_8005ADB4(0, 9, 1, 4, 0);    /* GX_VA_POS, GX_POS_XYZ, GX_F32 */

        TVec2S16 texCoord[4];
        fn_8009A250(self, texCoord, self->mTexture[0], 15, (mirrorX << 1) | mirrorY, rotate90);

        f32 z = 0.0f;
        fn_8005ADB4(0, 13, 1, 3, 8);   /* GX_VA_TEX0, GX_TEX_ST, GX_S16 */
        fn_8005C24C(0x80, 0, 4);       /* GX_QUADS */
        GXPosition3f32(z, z, z);
        GXColor1u32(color[0]);
        GXTexCoord2s16(texCoord[0].x, texCoord[0].y);
        GXPosition3f32(width, z, z);
        GXColor1u32(color[1]);
        GXTexCoord2s16(texCoord[1].x, texCoord[1].y);
        GXPosition3f32(width, height, z);
        GXColor1u32(color[3]);
        GXTexCoord2s16(texCoord[3].x, texCoord[3].y);
        GXPosition3f32(z, height, z);
        GXColor1u32(color[2]);
        GXTexCoord2s16(texCoord[2].x, texCoord[2].y);
        fn_8005ADB4(0, 13, 1, 2, 15);  /* GX_VA_TEX0, GX_TEX_ST, GX_U16 */

        fn_8005B93C(0);
        fn_8005F11C(1);
        fn_8005E9E0(0, 4);             /* GX_TEVSTAGE0, GX_PASSCLR */
        fn_8005EF80(0, 0xFF, 0xFF, 4); /* GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0 */

        Mtx mtx;
        fn_80046898(mtx);
        fn_8005FDF4(mtx, 0);
        fn_8005D404(4, 0, 0, 1, 0, 0, 2); /* GX_COLOR0A0, GX_SRC_REG, GX_SRC_VTX, GX_DF_NONE, GX_AF_NONE */
        fn_8005A464(13, 0);            /* GX_VA_TEX0, GX_NONE */
    }
}

/* J2DPicture::load(index) */
extern "C" void fn_80099254(J2DPicture* self, u8 index) {
    self->load(index, index);
}

/* J2DPicture::load(texMapID, index) */
extern "C" void fn_80099288(J2DPicture* self, s32 texMapID, u8 index) {
    if (index < self->mTextureNum && index < 4 && self->mTexture[index] != 0) {
        fn_80092984(self->mTexture[index], texMapID);
    }
}

extern "C" void fn_800992D4(J2DPicture* self, const TBox2& box, const TBox2& texBox) {
    if (self->unk_0xB0 != 0 && self->mTextureNum != 0 && self->mTexture[0] != 0) {
        for (u8 i = 0; i < self->mTextureNum; i++) {
            self->load(i);
        }

        fn_8005B93C(self->mTextureNum);

        f32 s0 = (box.i.x - texBox.i.x) / texBox.getWidth();
        f32 s1 = 1.0f + (box.f.x - texBox.f.x) / texBox.getWidth();
        f32 t0 = (box.i.y - texBox.i.y) / texBox.getHeight();
        f32 t1 = 1.0f + (box.f.y - texBox.f.y) / texBox.getHeight();
        self->mColorAlpha = self->mAlpha;

        JUTColor color[4];
        fn_8009A0AC(self, color);
        fn_8009990C(self);

        fn_8005AD7C();
        fn_8005A464(9, 1);             /* GX_VA_POS, GX_DIRECT */
        fn_8005A464(11, 1);            /* GX_VA_CLR0, GX_DIRECT */
        fn_8005A464(13, 1);            /* GX_VA_TEX0, GX_DIRECT */
        fn_8005ADB4(0, 13, 1, 4, 0);   /* GX_VA_TEX0, GX_TEX_ST, GX_F32 */
        fn_8005ADB4(0, 9, 1, 4, 0);    /* GX_VA_POS, GX_POS_XYZ, GX_F32 */
        fn_8005C24C(0x80, 0, 4);       /* GX_QUADS */
        f32 x0 = box.i.x;
        f32 y0 = box.i.y;
        f32 x1 = box.f.x;
        f32 y1 = box.f.y;
        f32 z = 0.0f;
        GXPosition3f32((s16)x0, (s16)y0, z);
        GXColor1u32(color[0]);
        GXTexCoord2f32(s0, t0);
        GXPosition3f32((s16)x1, (s16)y0, z);
        GXColor1u32(color[1]);
        GXTexCoord2f32(s1, t0);
        GXPosition3f32((s16)x1, (s16)y1, z);
        GXColor1u32(color[3]);
        GXTexCoord2f32(s1, t1);
        GXPosition3f32((s16)x0, (s16)y1, z);
        GXColor1u32(color[2]);
        GXTexCoord2f32(s0, t1);
        fn_8005ADB4(0, 9, 1, 3, 0);    /* GX_VA_POS, GX_POS_XYZ, GX_S16 */
        fn_8005ADB4(0, 13, 1, 2, 15);  /* GX_VA_TEX0, GX_TEX_ST, GX_U16 */

        fn_8005B93C(0);
        fn_8005F11C(1);
        fn_8005E9E0(0, 4);             /* GX_TEVSTAGE0, GX_PASSCLR */
        fn_8005EF80(0, 0xFF, 0xFF, 4); /* GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0 */
        fn_8005D404(4, 0, 0, 1, 0, 0, 2); /* GX_COLOR0A0, GX_SRC_REG, GX_SRC_VTX, GX_DF_NONE, GX_AF_NONE */
        fn_8005A464(13, 0);            /* GX_VA_TEX0, GX_NONE */
    }
}

extern "C" void fn_800996D0(J2DPicture* self, f32 x, f32 y, f32 width, f32 height, s16 s0, s16 t0, s16 s1, s16 t1,
                            s16 s2, s16 t2, s16 s3, s16 t3, Mtx* mtx) {
    if (self->mTextureNum != 0) {
        for (u8 i = 0; i < self->mTextureNum; i++) {
            self->load(i);
        }

        f32 x1 = x + width;
        f32 y1 = y + height;
        f32 z = 0.0f;
        fn_8005B93C(self->mTextureNum);

        JUTColor color[4];
        fn_8009A0AC(self, color);
        fn_8009990C(self);

        Mtx drawMtx;
        fn_800468F8(*mtx, self->mGlobalMtx, drawMtx);
        fn_8005FDF4(drawMtx, 0);

        fn_8005AD7C();
        fn_8005A464(9, 1);             /* GX_VA_POS, GX_DIRECT */
        fn_8005A464(11, 1);            /* GX_VA_CLR0, GX_DIRECT */
        fn_8005A464(13, 1);            /* GX_VA_TEX0, GX_DIRECT */
        fn_8005ADB4(0, 9, 1, 4, 0);    /* GX_VA_POS, GX_POS_XYZ, GX_F32 */
        fn_8005ADB4(0, 13, 1, 3, 8);   /* GX_VA_TEX0, GX_TEX_ST, GX_S16 */
        fn_8005C24C(0x80, 0, 4);       /* GX_QUADS */
        GXPosition3f32(x, y, z);
        GXColor1u32(color[0]);
        GXTexCoord2s16(s0, t0);
        GXPosition3f32(x1, y, z);
        GXColor1u32(color[1]);
        GXTexCoord2s16(s1, t1);
        GXPosition3f32(x1, y1, z);
        GXColor1u32(color[3]);
        GXTexCoord2s16(s3, t3);
        GXPosition3f32(x, y1, z);
        GXColor1u32(color[2]);
        GXTexCoord2s16(s2, t2);
        fn_8005ADB4(0, 13, 1, 2, 15);  /* GX_VA_TEX0, GX_TEX_ST, GX_U16 */
        fn_8005ADB4(0, 9, 1, 3, 0);    /* GX_VA_POS, GX_POS_XYZ, GX_S16 */
    }
}

extern "C" void fn_80099DAC(J2DPicture* self, f32 ratio0, f32 ratio1, f32 ratio2, f32 ratio3, f32 ratio4, f32 ratio5,
                            f32 ratio6, f32 ratio7) {
    self->mBlendColorRatio[0] = ratio0;
    self->mBlendColorRatio[1] = ratio1;
    self->mBlendColorRatio[2] = ratio2;
    self->mBlendColorRatio[3] = ratio3;
    fn_80099E0C(self);
}

#pragma cplusplus on
extern "C" void fn_80099DDC(J2DPicture* self, f32 ratio0, f32 ratio1, f32 ratio2, f32 ratio3, f32 ratio4, f32 ratio5,
                            f32 ratio6, f32 ratio7) {
    self->mBlendAlphaRatio[0] = ratio0;
    self->mBlendAlphaRatio[1] = ratio1;
    self->mBlendAlphaRatio[2] = ratio2;
    self->mBlendAlphaRatio[3] = ratio3;
    fn_80099F5C(self);
}

extern "C" void fn_80099E0C(J2DPicture* self) {
    u32 konstColor = 0;

    for (u8 i = 1; i < self->mTextureNum; i++) {
        f32 sum = 0.0f;
        for (u8 j = 0; j < i; j++) {
            sum += self->mBlendColorRatio[j];
        }

        f32 total = sum + self->mBlendColorRatio[i];
        if (total != 0.0f) {
            konstColor |= (u8)(255.0f * (1.0f - sum / total)) << ((i - 1) * 8);
        }
    }

    self->mBlendKonstColor = konstColor;
}

#pragma cplusplus on
extern "C" void fn_80099F5C(J2DPicture* self) {
    u32 konstAlpha = 0;

    for (u8 i = 1; i < self->mTextureNum; i++) {
        f32 sum = 0.0f;
        for (u8 j = 0; j < i; j++) {
            sum += self->mBlendAlphaRatio[j];
        }

        f32 total = sum + self->mBlendAlphaRatio[i];
        if (total != 0.0f) {
            konstAlpha |= (u8)(255.0f * (1.0f - sum / total)) << ((i - 1) * 8);
        }
    }

    self->mBlendKonstAlpha = konstAlpha;
}
#pragma cplusplus reset

extern "C" void fn_8009A0AC(J2DPicture* self, JUTColor* color) {
    color[0] = self->mCornerColor[0];
    color[1] = self->mCornerColor[1];
    color[2] = self->mCornerColor[2];
    color[3] = self->mCornerColor[3];

    if (self->mColorAlpha != 0xFF) {
        color[0].a = color[0].a * self->mColorAlpha / 0xFF;
        color[1].a = color[1].a * self->mColorAlpha / 0xFF;
        color[2].a = color[2].a * self->mColorAlpha / 0xFF;
        color[3].a = color[3].a * self->mColorAlpha / 0xFF;
    }
}

#pragma cplusplus reset

extern "C" void fn_8009A1D0(J2DPicture* __restrict self, const TVec2S16* __restrict texCoord) {
    for (s32 i = 0; i < 4; i++) {
        self->mTexCoord[i] = texCoord[i];
    }
}

extern "C" void fn_8009A214(J2DPicture* self, const JUTTexture* texture, s32 binding, s32 mirror, bool rotate90) {
    fn_8009A250(self, self->mTexCoord, texture, binding, mirror, rotate90);
}

#pragma cplusplus on
extern "C" s16 fn_80096890(f32 value, u8 fracBits); /* J2DCast_F32_TO_S16 */
#pragma cplusplus on
extern "C" void fn_8009A250(J2DPicture* self, TVec2S16* texCoord, const JUTTexture* texture, s32 binding, s32 mirror,
                            bool rotate90) {
    bool bindLeft;
    bool bindRight;
    bool bindTop;
    bool bindBottom;

    if (!rotate90) {
        bindLeft = (mirror & 2) ? bool(binding & 4) : bool(binding & 8);
        bindRight = (mirror & 2) ? bool(binding & 8) : bool(binding & 4);
        bindTop = (mirror & 1) ? bool(binding & 1) : bool(binding & 2);
        bindBottom = (mirror & 1) ? bool(binding & 2) : bool(binding & 1);
    } else {
        bindLeft = (mirror & 2) ? bool(binding & 1) : bool(binding & 2);
        bindRight = (mirror & 2) ? bool(binding & 2) : bool(binding & 1);
        bindTop = (mirror & 1) ? bool(binding & 8) : bool(binding & 4);
        bindBottom = (mirror & 1) ? bool(binding & 4) : bool(binding & 8);
    }

    f32 width = !rotate90 ? self->mBounds.getWidth() : self->mBounds.getHeight();
    f32 height = !rotate90 ? self->mBounds.getHeight() : self->mBounds.getWidth();
    f32 texWidth;
    f32 texHeight;
    if (texture == 0) {
        texWidth = width;
        texHeight = height;
    } else {
        texWidth = texture->getWidth();
        texHeight = texture->getHeight();
    }

    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
    if (bindLeft) {
        left = 0.0f;
        if (bindRight) {
            right = 1.0f;
        } else {
            right = width / texWidth;
        }
    } else if (bindRight) {
        left = 1.0f - width / texWidth;
        right = 1.0f;
    } else {
        left = 0.5f - width / texWidth / 2.0f;
        right = 0.5f + width / texWidth / 2.0f;
    }

    if (bindTop) {
        top = 0.0f;
        if (bindBottom) {
            bottom = 1.0f;
        } else {
            bottom = height / texHeight;
        }
    } else if (bindBottom) {
        top = 1.0f - height / texHeight;
        bottom = 1.0f;
    } else {
        top = 0.5f - height / texHeight / 2.0f;
        bottom = 0.5f + height / texHeight / 2.0f;
    }

    if (mirror & 2) {
        f32 temp = left;
        left = right;
        right = temp;
    }
    if (mirror & 1) {
        f32 temp = top;
        top = bottom;
        bottom = temp;
    }

    s16 s0 = fn_80096890(left, 8);
    s16 s1 = fn_80096890(right, 8);
    s16 t0 = fn_80096890(top, 8);
    s16 t1 = fn_80096890(bottom, 8);

    if (!rotate90) {
        texCoord[0].x = s0;
        texCoord[0].y = t0;
        texCoord[1].x = s1;
        texCoord[1].y = t0;
        texCoord[2].x = s0;
        texCoord[2].y = t1;
        texCoord[3].x = s1;
        texCoord[3].y = t1;
    } else {
        texCoord[0].x = s0;
        texCoord[0].y = t1;
        texCoord[1].x = s0;
        texCoord[1].y = t0;
        texCoord[2].x = s1;
        texCoord[2].y = t1;
        texCoord[3].x = s1;
        texCoord[3].y = t0;
    }
}
#pragma cplusplus reset

extern "C" bool fn_8009A568(J2DPicture* self, const ResTIMG* img) {
    for (u8 i = 0; i < self->mTextureNum; i++) {
        if (self->mTexture[i] != NULL && self->mTexture[i]->getTexInfo() == img) {
            return true;
        }
    }
    return fn_80096328(self, img);
}

#pragma cplusplus on
extern "C" u8 fn_8009A5CC(J2DPicture* self, u8 index) {
    u8 usedTluts = 0;

    for (u8 i = 0; i < self->mTextureNum; i++) {
        if (i != index && self->mTexture[i] != 0) {
            const ResTIMG* img = self->mTexture[i]->getTexInfo();
            if (img != 0 && img->indexTexture != 0) {
                s32 base = 0;
                s32 tlutName = self->mTexture[i]->mTlutName;
                if (tlutName >= 0x10) {
                    base = 0x10;
                }
                u8 tlut = tlutName - base;
                if (tlut < 4) {
                    usedTluts |= 1 << tlut;
                }
            }
        }
    }
    u8 tlutID = 0;
    for (u8 i = 0; i < 4; i++) {
        if ((usedTluts & (1 << i)) == 0) {
            tlutID = i;
            break;
        }
    }
    return tlutID;
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
extern "C" s32 fn_8009A69C(J2DPicture* self, const ResTIMG* img, u8 index) {
    if (img->numColors > 0x100) {
        return index % 4 + 0x10;
    }
    return index;
}
#pragma cplusplus reset

#pragma cplusplus reset

s32 fn_8009A6D0(void) {
    return 0x12;
}

#pragma cplusplus on
extern "C" bool fn_8009A6D8(J2DPicture* self, const char* name, JUTPalette* palette, f32 blend) {
    return self->insert(name, palette, self->mTextureNum, blend);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" bool fn_8009A708(J2DPicture* self, JUTTexture* texture, f32 blend) {
    return self->insert(texture, 0, blend);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" bool fn_8009A738(J2DPicture* self, const char* name, JUTPalette* palette, f32 blend) {
    return self->insert(name, palette, 0, blend);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" bool fn_8009A768(J2DPicture* self, const char* name, f32 blend) {
    return self->insert(name, 0, blend);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" bool fn_8009A798(J2DPicture* self, const ResTIMG* img, JUTPalette* palette, f32 blend) {
    return self->insert(img, palette, 0, blend);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" bool fn_8009A7C8(J2DPicture* self, const ResTIMG* img, f32 blend) {
    return self->insert(img, 0, blend);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" bool fn_8009A7F8(J2DPicture* self) {
    return self->remove(self->mTextureNum - 1);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8009A830(J2DPicture* self, f32 x, f32 y, u8 index, bool mirrorX, bool mirrorY, bool rotate90) {
    if (index < self->mTextureNum && self->mTexture[index] != 0) {
        self->draw(x, y, self->mTexture[index]->getWidth(), self->mTexture[index]->getHeight(), mirrorX, mirrorY, rotate90);
    }
}

#pragma cplusplus on
extern "C" void fn_8009A8C8(J2DPicture* self, f32 x, f32 y, bool mirrorX, bool mirrorY, bool rotate90) {
    self->draw(x, y, 0, mirrorX, mirrorY, rotate90);
}

#pragma cplusplus on
extern "C" void fn_8009A908(J2DPicture* self, f32 x, f32 y, f32 width, f32 height, f32 texX, f32 texY, f32 texWidth, f32 texHeight) {
    self->drawOut(TBox2(x, y, x + width, y + height), TBox2(texX, texY, texX + texWidth, texY + texHeight));
}

#pragma cplusplus on
extern "C" void fn_8009A96C(J2DPicture* self, f32 x, f32 y, f32 width, f32 height, f32 texX, f32 texY) {
    if (self->mTexture[0] != 0) {
        self->drawOut(TBox2(x, y, x + width, y + height),
                      TBox2(texX, texY, texX + self->mTexture[0]->getWidth(), texY + self->mTexture[0]->getHeight()));
    }
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

u8 fn_8009AA18(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x110);
}

#pragma cplusplus on
extern "C" bool fn_8009AA20(J2DPicture* __restrict self, const JUTColor* __restrict black) {
    self->mBlack = *black;
    return true;
}

#pragma cplusplus on
extern "C" bool fn_8009AA48(J2DPicture* __restrict self, const JUTColor* __restrict white) {
    self->mWhite = *white;
    return true;
}
#pragma cplusplus reset

/* J2DPicture::setBlackWhite */
extern "C" bool fn_8009AA70(J2DPicture* __restrict self, const JUTColor* __restrict black, const JUTColor* __restrict white) {
    self->mBlack = *black;
    self->mWhite = *white;
    return true;
}

/* J2DPicture::getBlack */
extern "C" JUTColor fn_8009AAB8(const J2DPicture* self) {
    return self->mBlack;
}

/* J2DPicture::getWhite */
extern "C" JUTColor fn_8009AAC4(const J2DPicture* self) {
    return self->mWhite;
}
#pragma cplusplus reset

s32 fn_8009AAD0(void) {
    return 0;
}

#pragma cplusplus on
extern "C" bool fn_800963B0(J2DPane* self, const ResFONT* font); /* J2DPane::isUsed */

/* J2DPicture::isUsed(const ResFONT*) */
extern "C" bool fn_8009AAD8(J2DPicture* self, const ResFONT* font) {
    return fn_800963B0(self, font);
}
#pragma cplusplus reset

void fn_8009AAF8(void) {

}

extern u8 lbl_804997D8[]; /* J2DPrint vtable */

#pragma cplusplus on
/* Class and member names follow JSystem (inferred) */
struct J2DPrint {
    void setFontSize(f32 sizeX, f32 sizeY) {
        mFontSizeX = sizeX > 0.0f ? sizeX : 0.0f;
        mFontSizeY = sizeY > 0.0f ? sizeY : 0.0f;
    }

    /* 0x00 */ void* vtable;
    /* 0x04 */ JUTFont* mFont;
    /* JUTColor without its constructors: fn_8009AAFC and fn_8009AB8C, called by name, are J2DPrint's constructors */
    struct Color : public GXColor {
        operator u32() const { return *(u32*)&r; }
        void set(u32 color) { *(u32*)&r = color; }
    };

    /* 0x08 */ Color unk_0x08;
    /* 0x0C */ Color unk_0x0C;
    /* 0x10 */ f32 mCurCharSpacing;
    /* 0x14 */ f32 mCurLineSpacing;
    /* 0x18 */ f32 mCurFontSizeX;
    /* 0x1C */ f32 mCurFontSizeY;
    /* 0x20 */ s16 mCurTabWidth;
    /* 0x22 */ u8 unk_0x22; // current value of unk_0x5A
    /* 0x24 */ f32 mCursorX;
    /* 0x28 */ f32 mCursorY;
    /* 0x2C */ f32 unk_0x2C;
    /* 0x30 */ f32 unk_0x30;
    /* 0x34 */ f32 unk_0x34;
    /* 0x38 */ Color mBlack;
    /* 0x3C */ Color mWhite;
    /* 0x40 */ Color mCharColor;
    /* 0x44 */ Color mGradColor;
    /* 0x48 */ f32 mCharSpacing;
    /* 0x4C */ f32 mLineSpacing;
    /* 0x50 */ f32 mFontSizeX;
    /* 0x54 */ f32 mFontSizeY;
    /* 0x58 */ s16 mTabWidth;
    /* 0x5A */ u8 unk_0x5A;
};

extern "C" {
void fn_8005B93C(u8 numTexGens);                                                            /* GXSetNumTexGens */
void fn_8005B6BC(s32 coord, s32 func, s32 src, u32 mtx, u8 normalize, u32 postMtx);         /* GXSetTexCoordGen2 */
void fn_8009B090(J2DPrint* self, const char* string, f32 width, f32 height, int hBinding, int vBinding, f32 x, f32 y,
                 u8 alpha);                                                                 /* J2DPrint::printReturn */
}

/* J2DPrint::private_initiate */
extern "C" void fn_8009AC68(J2DPrint* self, JUTFont* font, f32 charSpacing, f32 lineSpacing, JUTColor charColor, JUTColor gradColor,
                            JUTColor black, JUTColor white, bool useFontLeading);

/* J2DPrint::J2DPrint(JUTFont*, f32, f32) */
extern "C" J2DPrint* fn_8009AAFC(J2DPrint* self, JUTFont* font, f32 charSpacing, f32 lineSpacing) {
    self->vtable = lbl_804997D8;
    self->unk_0x08.set(0xFFFFFFFF);
    self->unk_0x0C.set(0xFFFFFFFF);
    self->mBlack.set(0xFFFFFFFF);
    self->mWhite.set(0xFFFFFFFF);
    self->mCharColor.set(0xFFFFFFFF);
    self->mGradColor.set(0xFFFFFFFF);
    fn_8009AC68(self, font, charSpacing, lineSpacing, JUTColor(0xFFFFFFFF), JUTColor(0xFFFFFFFF), JUTColor(0),
                JUTColor(0xFFFFFFFF), false);
    return self;
}

/* J2DTextBox is in another file in the original: drop auto_inline off once this file is split. */
#pragma auto_inline off
#pragma cplusplus on
extern "C" J2DPrint* fn_8009AB8C(J2DPrint* __restrict self, JUTFont* font, f32 charSpacing, f32 lineSpacing, JUTColor charColor,
                                 JUTColor gradColor, JUTColor black, JUTColor white) {
    self->vtable = lbl_804997D8;
    self->unk_0x08.set(0xFFFFFFFF);
    self->unk_0x0C.set(0xFFFFFFFF);
    self->mBlack.set(0xFFFFFFFF);
    self->mWhite.set(0xFFFFFFFF);
    self->mCharColor.set(0xFFFFFFFF);
    self->mGradColor.set(0xFFFFFFFF);
    fn_8009AC68(self, font, charSpacing, lineSpacing, charColor, gradColor, black, white, false);
    return self;
}
#pragma cplusplus reset

#pragma cplusplus reset

void* fn_8009AC20(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_804997D8;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus on
extern "C" char* fn_8009AE50(u32 size);                    /* J2DPrint::setBuffer */
extern "C" void fn_8009AEBC(J2DPrint* self);               /* J2DPrint::setFontSize */
extern "C" void fn_8009AF54(J2DPrint* self, f32 x, f32 y); /* J2DPrint::locate */
extern "C" void fn_8009C230(J2DPrint* self);               /* J2DPrint::initiate */
extern "C" void fn_8009AC68(J2DPrint* __restrict self, JUTFont* font, f32 charSpacing, f32 lineSpacing, JUTColor charColor,
                            JUTColor gradColor, JUTColor black, JUTColor white, bool useFontLeading) {
    if (lbl_8053A9A0 == 0) {
        fn_8009AE50(0x400);
    }
    self->mFont = font;
    self->mCharSpacing = charSpacing;
    self->mLineSpacing = 32.0f;
    if (self->mFont != 0) {
        self->mLineSpacing = !useFontLeading ? lineSpacing : self->mFont->getLeading();
    }
    self->unk_0x5A = true;
    fn_8009AF54(self, 0.0f, 0.0f);
    *(JUTColor*)&self->mCharColor = charColor;
    *(JUTColor*)&self->mGradColor = gradColor;
    *(JUTColor*)&self->mBlack = black;
    *(JUTColor*)&self->mWhite = white;
    if (self->mFont == 0) {
        self->mTabWidth = 80;
    } else {
        self->mTabWidth = self->mFont->getWidth() * 4;
    }
    if (self->mFont != 0) {
        fn_8009AEBC(self);
        self->mFont->setGX(*(JUTColor*)&self->mBlack, *(JUTColor*)&self->mWhite);
    }
    fn_8009C230(self);
}
#pragma cplusplus reset

char* fn_8009AE50(u32 size) {
    char* prev = lbl_8053A9A0;

    if (lbl_8053A9A4) {
        dtor_80084580(lbl_8053A9A0);
    }
    lbl_8053A9A0 = fn_80084514(size, lbl_8053A8A8, 0);
    lbl_8053A9A8 = size;
    lbl_8053A9A4 = TRUE;
    return prev;
}

#pragma auto_inline reset

#pragma cplusplus on
extern "C" void fn_8009AEBC(J2DPrint* self) {
    if (self->mFont != 0) {
        self->mFontSizeX = self->mFont->getCellWidth();
        self->mFontSizeY = self->mFont->getCellHeight();
    }
}
#pragma cplusplus reset

#pragma cplusplus on
static inline void J2DPrint_locate(J2DPrint* self, f32 x, f32 y) {
    self->mCursorX = x;
    self->mCursorY = y;
    self->unk_0x2C = x;
    self->unk_0x30 = y;
    self->unk_0x34 = 0.0f;
}

/* J2DPrint::locate; J2DTextBox, a separate file in the original, calls it: after a split, drop auto_inline off and the
   inline above */
#pragma auto_inline off
extern "C" void fn_8009AF54(J2DPrint* self, f32 x, f32 y) {
    J2DPrint_locate(self, x, y);
}
#pragma auto_inline reset

#pragma cplusplus on
extern "C" int fn_8006B4E8(char* str, u32 size, const char* format, va_list args); /* vsnprintf */
extern "C" u32 strlen(const char* str);
extern "C" void fn_8009C230(J2DPrint* self); /* J2DPrint::initiate */
extern "C" f32 fn_8009B3AC(J2DPrint* self, const u8* str, u32 length, s32 width, u16* lineOffsets, TVec2* size, u8 alpha, bool draw); /* J2DPrint::parse */
extern u8 lbl_8053A9AC; /* set when the text didn't fit in mStrBuff */
extern "C" f32 fn_8009AF70(J2DPrint* self, f32 x, f32 y, u8 alpha, const char* format, ...) {
    va_list args;
    TVec2 size;

    J2DPrint_locate(self, x, y);
    va_start(args, format);
    fn_8009C230(self);
    int length = fn_8006B4E8(lbl_8053A9A0, lbl_8053A9A8, format, args);
    va_end(args);
    if (length < 0) {
        return 0.0f;
    }
    if (length >= lbl_8053A9A8) {
        length = lbl_8053A9A8 - 1;
        lbl_8053A9AC = true;
    }
    fn_8009B3AC(self, (const u8*)lbl_8053A9A0, length, 0x7FFFFFFF, 0, &size, alpha, true);
    return size.x;
}

#pragma cplusplus on
extern "C" void fn_8009B090(J2DPrint* self, const char* string, f32 width, f32 height, int hBinding, int vBinding, f32 x, f32 y,
                            u8 alpha) {
    if (self->mFont == 0) {
        return;
    }
    fn_8009C230(self);
    self->mCursorX = self->unk_0x2C;
    self->mCursorY = self->unk_0x30;
    int length = strlen(string);
    if (length >= lbl_8053A9A8) {
        length = lbl_8053A9A8 - 1;
        lbl_8053A9AC = true;
    }
    u16 lineOffsets[256 + 1]; // one per line and the 0xFFFF terminator
    TVec2 size;
    f32 textHeight = fn_8009B3AC(self, (const u8*)string, length, (int)width, lineOffsets, &size, alpha, false);
    f32 ascent = self->mFont->getAscent() * (self->mFontSizeY / self->mFont->getCellHeight());
    textHeight += ascent;
    switch (vBinding) {
        case 2:
            break;
        case 1:
            y += (int)(height - textHeight - 0.5f);
            break;
        case 0:
            y += (int)(height - textHeight - 0.5f) / 2;
            break;
    }
    for (int i = 0; lineOffsets[i] != 0xFFFF; i++) {
        switch (hBinding) {
            case 2:
                lineOffsets[i] = 0;
                break;
            case 1:
                lineOffsets[i] = width - lineOffsets[i];
                break;
            case 0:
                lineOffsets[i] = (width - lineOffsets[i]) / 2.0f;
                break;
        }
    }
    fn_8009C230(self);
    self->unk_0x2C += x;
    self->unk_0x30 += y + ascent;
    self->mCursorX = self->unk_0x2C;
    self->mCursorY = self->unk_0x30;
    fn_8009B3AC(self, (const u8*)string, length, (int)width, lineOffsets, &size, alpha, true);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8009BB68(J2DPrint* self, int ctrlCode) {
    switch (ctrlCode) {
        case 0x08: // backspace
            self->unk_0x2C -= self->unk_0x34;
            self->unk_0x34 = 0.0f;
            break;
        case 0x09: // tab
            if (self->mCurTabWidth > 0) {
                f32 cursorX = self->unk_0x2C;
                self->unk_0x2C = self->mCurTabWidth + self->mCurTabWidth * ((int)cursorX / self->mCurTabWidth);
                self->unk_0x34 = self->unk_0x2C - cursorX;
            }
            break;
        case 0x0A: // line feed
            self->unk_0x34 = 0.0f;
            self->unk_0x2C = self->mCursorX;
            self->unk_0x30 += self->mCurLineSpacing;
            break;
        case 0x0D: // carriage return
            self->unk_0x34 = 0.0f;
            self->unk_0x2C = self->mCursorX;
            break;
        case 0x1C: // cursor right
            self->unk_0x2C += 1.0f;
            break;
        case 0x1D: // cursor left
            self->unk_0x2C -= 1.0f;
            break;
        case 0x1E: // cursor up
            self->unk_0x30 -= 1.0f;
            break;
        case 0x1F: // cursor down
            self->unk_0x30 += 1.0f;
            break;
    }
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8009C230(J2DPrint* self) {
    self->unk_0x08 = self->mCharColor;
    self->unk_0x0C = self->mGradColor;
    self->mCurCharSpacing = self->mCharSpacing;
    self->mCurLineSpacing = self->mLineSpacing;
    self->unk_0x22 = self->unk_0x5A;
    self->mCurTabWidth = self->mTabWidth;
    self->mCurFontSizeX = self->mFontSizeX;
    self->mCurFontSizeY = self->mFontSizeY;
}

#pragma cplusplus on
extern "C" s32 fn_8006DA94(const char* str, char** end, int base); /* strtol */
extern "C" u32 fn_8006DB84(const char* str, char** end, int base); /* strtoul */
extern "C" s32 fn_8009C2A4(J2DPrint* self, const u8** str, s32 defaultValue, s32 errorValue, int base) {
    const u8* start = *str;
    char* end;
    s32 number;

    if (*start != '[') {
        return defaultValue;
    }
    *str = start + 1;
    number = 0;
    if (base == 10) {
        number = fn_8006DA94((const char*)*str, &end, base);
    } else if (base == 16) {
        u32 length;

        number = fn_8006DB84((const char*)*str, &end, base);
        length = (const u8*)end - *str;
        if (length != 8) {
            if (length == 6) {
                number = (number << 8) | 0xFF;
            } else {
                *str = start;
                return errorValue;
            }
        }
    }
    if (*(const u8*)end != ']') {
        *str = start;
        return errorValue;
    }
    if (*str == (const u8*)end) {
        *str = (const u8*)end + 1;
        return defaultValue;
    }
    *str = (const u8*)end + 1;
    return number;
}

#pragma cplusplus on
extern "C" f32 fn_8009C3B8(J2DPrint* self, const u8** str, f32 defaultValue, f32 errorValue, int base) {
    const u8* start = *str;
    char* end;
    s32 number;

    if (*start != '[') {
        return defaultValue;
    }
    *str = start + 1;
    number = 0;
    if (base == 10) {
        number = fn_8006DA94((const char*)*str, &end, base);
    } else if (base == 16) {
        u32 length;

        number = fn_8006DB84((const char*)*str, &end, base);
        length = (const u8*)end - *str;
        if (length != 8) {
            if (length == 6) {
                number = (number << 8) | 0xFF;
            } else {
                *str = start;
                return errorValue;
            }
        }
    }
    if (*(const u8*)end != ']') {
        *str = start;
        return errorValue;
    }
    if (*str == (const u8*)end) {
        *str = (const u8*)end + 1;
        return defaultValue;
    }
    *str = (const u8*)end + 1;
    return number;
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
extern "C" J2DScreen* fn_8009C4EC(J2DScreen* self) {
    fn_80094AA4(self, 0, true, 'root', TBox2(TVec2(0.0f, 0.0f), 640.0f, 480.0f));
    *(void**)self = lbl_804997E8;
    self->mColor.set(0xFFFFFFFF);
    self->unk_0x04 = 0xFFFF;
    self->mScissor = false;
    self->mMaterialNum = 0;
    self->mMaterials = 0;
    self->mTexRes = 0;
    self->mFontRes = 0;
    self->mNameTab = 0;
    return self;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8009C5FC(J2DScreen* self);
extern "C" J2DScreen* fn_8009C594(J2DScreen* self, s16 flag) {
    if (self != 0) {
        *(void**)self = lbl_804997E8;
        fn_8009C5FC(self);
        fn_800953D4(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80066F08(void* array, void* dtor);                   /* __destroy_new_array */
extern "C" J2DMaterial* fn_800AF0B4(J2DMaterial* self, s16 flag);       /* J2DMaterial::~J2DMaterial */

/* J2DScreen::clean */
extern "C" void fn_8009C5FC(J2DScreen* self) {
    fn_80066F08(self->mMaterials, (void*)fn_800AF0B4);
    self->mMaterialNum = 0;
    self->mMaterials = 0;
    fn_800845A4(self->mTexRes);
    self->mTexRes = 0;
    fn_800845A4(self->mFontRes);
    self->mFontRes = 0;
    if (self->mNameTab != 0) {
        fn_800845A4((void*)self->mNameTab->getResNameTable());
        delete self->mNameTab;
        self->mNameTab = 0;
    }
}

#pragma cplusplus on
extern "C" bool fn_8009C7B0(J2DScreen* self, JSURandomInputStream* stream, u32 flags, JKRArchive* archive);
extern "C" bool fn_8009C69C(J2DScreen* self, const char* name, u32 flags, JKRArchive* archive) {
    if (archive == NULL) {
        return false;
    }
    void* resource = fn_800832A0(name, archive);
    if (resource != NULL) {
        u32 size = archive->getExpandedResSize(resource);
        JSUMemoryInputStream stream(resource, size);
        return fn_8009C7B0(self, stream.getStream(), flags, archive);
    }
    return false;
}
#pragma cplusplus reset

/* J2DScreen::private_set */
extern "C" bool fn_8009C7E0(J2DScreen* self, JSURandomInputStream* stream, u32 flags, JKRArchive* archive);

/* J2DScreen::setPriority(JSURandomInputStream*, u32, JKRArchive*) */
extern "C" bool fn_8009C7B0(J2DScreen* self, JSURandomInputStream* stream, u32 flags, JKRArchive* archive) {
    if (archive == NULL) {
        return false;
    }
    return fn_8009C7E0(self, stream, flags, archive);
}

#pragma cplusplus on
extern "C" bool fn_8009C920(J2DScreen* self, JSURandomInputStream* stream); /* J2DScreen::checkSignature */
extern "C" bool fn_8009C980(J2DScreen* self, JSURandomInputStream* stream); /* J2DScreen::getScreenInformation */
extern "C" s32 fn_8009CA7C(J2DScreen* self, J2DPane* parent, JSURandomInputStream* stream, u32 flags, JKRArchive* archive); /* J2DScreen::makeHierarchyPanes */
extern "C" bool fn_8009C7E0(J2DScreen* self, JSURandomInputStream* stream, u32 flags, JKRArchive* archive) {
    if (!fn_8009C920(self, stream)) {
        return false;
    }
    if (!fn_8009C980(self, stream)) {
        return false;
    }
    bool result = fn_8009CA7C(self, self, stream, flags, archive) != 2;
    if ((flags & 0x1F0000) == 0) {
        fn_8009C5FC(self);
    }
    return result ? stream->isGood() : false;
}
#pragma cplusplus reset

/* The header of a screen resource */
struct J2DScrnHeader {
    /* 0x00 */ u32 mTag;
    /* 0x04 */ u32 mType;
    /* 0x08 */ u8 unk_0x08[0x20 - 0x08];
}; // size 0x20

/* J2DScreen::checkSignature */
extern "C" bool fn_8009C920(J2DScreen* self, JSURandomInputStream* stream) {
    J2DScrnHeader header;

    fn_80086AF8(stream, &header, sizeof(header));
    if (header.mTag != 'SCRN' || (header.mType != 'blo1' && header.mType != 'blo2')) {
        return false;
    }
    return true;
}

/* J2DScreen::getScreenInformation */
extern "C" bool fn_8009C980(J2DScreen* self, JSURandomInputStream* stream) {
    J2DScrnInfoHeader info;

    fn_80086AF8(stream, &info, sizeof(info));
    if (info.mTag != 'INF1') {
        return false;
    }
    fn_80095BCC(self, TBox2(0.0f, 0.0f, info.mWidth, info.mHeight));
    self->mColor = JUTColor(info.mColor);
    if (info.mSize > sizeof(info)) {
        stream->skip(info.mSize - sizeof(info));
    }
    return true;
}

extern "C" J2DPane* fn_8009CFDC(J2DScreen* self, const J2DScrnBlockHeader& header, JSURandomInputStream* stream, u32 flags, J2DPane* parent) {
    return self->createPane(header, stream, flags, parent, 0);
}

#pragma cplusplus on
extern "C" J2DPane* fn_8009D00C(J2DScreen* self, const J2DScrnBlockHeader& header, JSURandomInputStream* stream, J2DPane* parent,
                                u32 flags, JKRArchive* archive) {
    J2DPane* pane;

    switch ((s32)header.mTag) {
    case 'PAN1': {
        J2DPane* newPane = (J2DPane*)fn_80084370(0x100);
        if (newPane != 0) {
            newPane = fn_80094DB8(newPane, parent, stream, false);
        }
        pane = newPane;
        break;
    }
    case 'WIN1': {
        J2DWindow* window = (J2DWindow*)fn_80084370(0x148);
        if (window != 0) {
            window = fn_8009F6B4(window, parent, stream, archive);
        }
        pane = window;
        break;
    }
    case 'PIC1': {
        J2DPicture* picture = (J2DPicture*)fn_80084370(0x168);
        if (picture != 0) {
            picture = fn_8009712C(picture, parent, stream, archive);
        }
        pane = picture;
        break;
    }
    case 'TBX1': {
        J2DTextBox* textBox = (J2DTextBox*)fn_80084370(0x138);
        if (textBox != 0) {
            textBox = fn_8009E0BC(textBox, parent, stream, archive);
        }
        pane = (J2DPane*)textBox;
        break;
    }
    case 'PAN2': {
        J2DPane* newPane = (J2DPane*)fn_80084370(0x100);
        if (newPane != 0) {
            newPane = fn_80094DB8(newPane, parent, stream, true);
        }
        pane = newPane;
        break;
    }
    case 'WIN2':
        if (flags & 0x1F0000) {
            J2DWindowEx* window = (J2DWindowEx*)fn_80084370(0x180);
            if (window != 0) {
                window = fn_800A1EAC(window, parent, stream, flags, self->mMaterials);
            }
            pane = window;
        } else {
            J2DWindow* window = (J2DWindow*)fn_80084370(0x148);
            if (window != 0) {
                window = fn_8009F760(window, parent, stream, self->mMaterials);
            }
            pane = window;
        }
        break;
    case 'PIC2':
        if (flags & 0x1F0000) {
            J2DPictureEx* picture = (J2DPictureEx*)fn_80084370(0x1A8);
            if (picture != 0) {
                picture = fn_800B1A60(picture, parent, stream, flags, self->mMaterials);
            }
            pane = (J2DPane*)picture;
        } else {
            J2DPicture* picture = (J2DPicture*)fn_80084370(0x168);
            if (picture != 0) {
                picture = fn_800971F8(picture, parent, stream, self->mMaterials);
            }
            pane = picture;
        }
        break;
    case 'TBX2':
        if (flags & 0x1F0000) {
            J2DTextBoxEx* textBox = (J2DTextBoxEx*)fn_80084370(0x148);
            if (textBox != 0) {
                textBox = fn_800B6158(textBox, parent, stream, flags, self->mMaterials);
            }
            pane = (J2DPane*)textBox;
        } else {
            J2DTextBox* textBox = (J2DTextBox*)fn_80084370(0x138);
            if (textBox != 0) {
                textBox = fn_8009E150(textBox, parent, stream, flags, self->mMaterials);
            }
            pane = (J2DPane*)textBox;
        }
        break;
    default: {
        /* unknown block: make an empty pane of it and skip the rest */
        s32 position = header.mSize + stream->getPosition();
        J2DPane* newPane = (J2DPane*)fn_80084370(0x100);
        if (newPane != 0) {
            newPane = fn_80094DB8(newPane, parent, stream, false);
        }
        pane = newPane;
        fn_80086D7C(stream, position, 0);
        break;
    }
    }
    return pane;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8009D340(J2DScreen* self, f32 x, f32 y, const J2DGrafContext* grafContext) {
    u32 left;
    u32 top;
    u32 width;
    u32 height;

    if (self->mScissor) {
        fn_80060138(&left, &top, &width, &height);
    }
    if (grafContext != NULL) {
        fn_8009556C(self, x, y, grafContext, self->mScissor, true);
    } else {
        J2DStackOrthoGraph orthoGraph(0.0f, 0.0f, 640.0f, 480.0f, -1.0f, 1.0f);
        orthoGraph.setPort();
        fn_8009556C(self, x, y, orthoGraph.getGraf(), self->mScissor, true);
    }
    if (self->mScissor) {
        fn_800600C0(left, top, width, height);
    }
    fn_8005E8B8(0);
    for (s32 i = 0; i < 16; i++) {
        fn_8005E8DC(i);
    }
    fn_8005F11C(1);
    fn_8005E9E0(0, 4);             /* GX_TEVSTAGE0, GX_PASSCLR */
    fn_8005EF80(0, 0xFF, 0xFF, 4); /* GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0 */
    fn_8005A464(13, 0);            /* GX_VA_TEX0, GX_NONE */
    fn_8005C46C(GX_CULL_NONE);
    fn_8005B93C(0);
    fn_8005D404(4, 0, 0, 1, 0, 0, 2); /* GX_COLOR0A0, GX_SRC_REG, GX_SRC_VTX, GX_DF_NONE, GX_AF_NONE */
    for (s32 i = 0; i < 4; i++) {
        fn_8005EE30(i, 0, 1, 2, 3);
    }
}
#pragma cplusplus reset

extern "C" J2DPane* fn_8009D50C(J2DScreen* self, u64 tag) {
    if (tag == 0) {
        return 0;
    }
    return fn_800961C8(self, tag);
}

extern "C" J2DPane* fn_80096278(J2DPane* self, u64 tag); /* J2DPane::searchUserInfo */

/* J2DScreen::searchUserInfo */
extern "C" J2DPane* fn_8009D54C(J2DScreen* self, u64 tag) {
    if (tag == 0) {
        return 0;
    }
    return fn_80096278(self, tag);
}

#pragma cplusplus on
extern "C" void fn_8009D58C(J2DScreen* self, f32 x, f32 y, Mtx* mtx) {
    JUTColor color(self->mColor);
    u8 alpha = color.a;
    alpha = alpha * self->mAlpha / 255;
    if (alpha != 0) {
        color = (color & 0xFFFFFF00) | alpha;
        fn_8005F48C(1, 4, 5, 15);   /* GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET */
        fn_8005ADB4(0, 9, 1, 4, 0); /* GX_VA_POS, GX_POS_XYZ, GX_F32 */
        fn_8005C24C(0x80, 0, 4);    /* GX_QUADS */
        f32 z = 0.0f;
        GXPosition3f32(z, z, z);
        GXColor1u32(color);
        GXPosition3f32(self->mBounds.getWidth(), z, z);
        GXColor1u32(color);
        GXPosition3f32(self->mBounds.getWidth(), self->mBounds.getHeight(), z);
        GXColor1u32(color);
        GXPosition3f32(z, self->mBounds.getHeight(), z);
        GXColor1u32(color);
        fn_8005ADB4(0, 9, 1, 3, 0); /* GX_VA_POS, GX_POS_XYZ, GX_S16 */
    }
}
#pragma cplusplus reset

extern "C" J2DResReference* fn_8009D6E4(J2DScreen* self, JSURandomInputStream* stream, u32 flags) {
    s32 position = stream->getPosition();
    stream->skip(4);
    s32 size = stream->readS32();
    stream->skip(4);
    s32 offset = stream->readS32();
    fn_80086D7C(stream, position + offset, 0);
    size -= offset;
    char* buffer = (flags & 0x1F0000) ? (char*)fn_80084478(size) : (char*)fn_800844C4(size, -4);
    J2DResReference* resReference = (J2DResReference*)buffer;
    if (buffer != 0) {
        fn_80086AF8(stream, buffer, size);
    }
    return resReference;
}

/* The name table of a resource block */
struct ResNTAB {
    struct Entry {
        /* 0x0 */ u16 mKeyCode;
        /* 0x2 */ u16 mOffs;
    };

    /* 0x0 */ u16 mEntryNum;
    /* 0x2 */ u16 unk_0x02;
    /* 0x4 */ Entry mEntries[1];

    const char* getName(u16 index) const { return (const char*)this + mEntries[index].mOffs; }
};

/* The fields are only used by the factory's own functions (text_800A68D4.c) */
struct J2DMaterialFactory {
    /* 0x00 */ u32 unk_0x00[0x5C / 4];
}; // size 0x5C

extern "C" {
void* fn_800671B0(void* block, void* ctor, void* dtor, u32 size, u32 count); /* __construct_new_array */
J2DMaterial* fn_800AEF1C(J2DMaterial* self);                                 /* J2DMaterial::J2DMaterial */
J2DMaterialFactory* fn_800B014C(J2DMaterialFactory* self, const void* block); /* J2DMaterialFactory::J2DMaterialFactory */
void fn_800B0310(const J2DMaterialFactory* self, J2DMaterial* material, s32 index, u32 flags, J2DResReference* texRes,
                 J2DResReference* fontRes, JKRArchive* archive);             /* J2DMaterialFactory::create */
JUTNameTabCpp* fn_8008E97C(JUTNameTabCpp* self, const ResNTAB* nameTable);   /* JUTNameTab::JUTNameTab */
}

/* J2DScreen::createMaterial */
extern "C" bool fn_8009D7D8(J2DScreen* self, JSURandomInputStream* stream, u32 flags, JKRArchive* archive) {
    J2DScrnBlockHeader header;
    u16 materialNum;

    s32 position = stream->getPosition();
    fn_80086AF8(stream, &header, sizeof(header));
    fn_80086AF8(stream, &materialNum, sizeof(materialNum));
    self->mMaterialNum = materialNum;
    stream->skip(2);

    if (flags & 0x1F0000) {
        u32 count = self->mMaterialNum;
        self->mMaterials = (J2DMaterial*)fn_800671B0(fn_80084478(count * sizeof(J2DMaterial) + 0x10), (void*)fn_800AEF1C,
                                                     (void*)fn_800AF0B4, sizeof(J2DMaterial), count);
    } else {
        u32 count = self->mMaterialNum;
        self->mMaterials = (J2DMaterial*)fn_800671B0(fn_800844C4(count * sizeof(J2DMaterial) + 0x10, -4), (void*)fn_800AEF1C,
                                                     (void*)fn_800AF0B4, sizeof(J2DMaterial), count);
    }
    u8* buffer = (u8*)fn_800844C4(header.mSize, -4);
    if (self->mMaterials != 0 && buffer != 0) {
        fn_80086D7C(stream, position, 0);
        fn_80086AF8(stream, buffer, header.mSize);

        J2DMaterialFactory factory;
        fn_800B014C(&factory, buffer);
        for (u16 i = 0; i < self->mMaterialNum; i++) {
            fn_800B0310(&factory, &self->mMaterials[i], i, flags, self->mTexRes, self->mFontRes, archive);
        }

        if (flags & 0x1F0000) {
            /* keep a copy of the name table, up to the end of its last name */
            const char* nameTable =
                (const char*)buffer + ((buffer[0x14] << 24) | (buffer[0x15] << 16) | (buffer[0x16] << 8) | buffer[0x17]);
            const ResNTAB* ntab = (const ResNTAB*)nameTable;
            u16 size = ntab->mEntries[ntab->mEntryNum - 1].mOffs;
            while (nameTable[size] != '\0') {
                size++;
            }
            size++;
            char* nameTableCopy = (char*)fn_80084478(size);
            if (nameTableCopy == 0) {
                goto failed;
            }
            for (u16 i = 0; i < size; i++) {
                nameTableCopy[i] = nameTable[i];
            }
            JUTNameTabCpp* nameTab = (JUTNameTabCpp*)fn_80084370(sizeof(JUTNameTabCpp));
            if (nameTab != 0) {
                nameTab = fn_8008E97C(nameTab, (const ResNTAB*)nameTableCopy);
            }
            self->mNameTab = nameTab;
            if (self->mNameTab == 0) {
                fn_800845A4(nameTableCopy);
                goto failed;
            }
        }
        fn_800845A4(buffer);
        return true;
    }

failed:
    fn_800845A4(buffer);
    fn_8009C5FC(self);
    return false;
}

/* J2DScreen::isUsed(const ResTIMG*) */
extern "C" bool fn_8009DAC8(J2DScreen* self, const ResTIMG* img) {
    return fn_80096328(self, img);
}

/* J2DScreen::isUsed(const ResFONT*) */
extern "C" bool fn_8009DAE8(J2DScreen* self, const ResFONT* font) {
    return fn_800963B0(self, font);
}

#pragma auto_inline off
void* fn_8009DB08(const char* name) {
    void* resource = fn_800832A0(name, NULL);

    if (resource == NULL && lbl_8053A9B0 != NULL) {
        resource = fn_800A68D4(lbl_8053A9B0, name);
    }
    return resource;
}
#pragma auto_inline reset

/* J2DScreen::animation */
extern "C" void fn_8009DB58(J2DScreen* self) {
    self->animationTransform(self->mTransform);
    for (u16 i = 0; i < self->mMaterialNum; i++) {
        fn_800AFC6C(&self->mMaterials[i]);
    }
}

/* J2DScreen::setAnimation(J2DAnmColor*) */
extern "C" void fn_8009DBCC(J2DScreen* self, J2DAnmColor* anm) {
    anm->searchUpdateMaterialID(self);
    u16 materialNum = anm->getUpdateMaterialNum();
    for (u16 i = 0; i < materialNum; i++) {
        u16 materialID = anm->getUpdateMaterialID(i);
        if (materialID < self->mMaterialNum) {
            fn_800AF5F4(&self->mMaterials[materialID], anm);
        }
    }
}

/* J2DScreen::setAnimation(J2DAnmTextureSRTKey*) */
extern "C" void fn_8009DC70(J2DScreen* self, J2DAnmTextureSRTKey* anm) {
    anm->searchUpdateMaterialID(self);
    u16 materialNum = anm->getUpdateMaterialNum();
    for (u16 i = 0; i < materialNum; i++) {
        u16 materialID = anm->getUpdateMaterialID(i);
        if (materialID < self->mMaterialNum) {
            fn_800AF738(&self->mMaterials[materialID], anm);
        }
    }
}

/* J2DScreen::setAnimation(J2DAnmTexPattern*) */
extern "C" void fn_8009DD2C(J2DScreen* self, J2DAnmTexPattern* anm) {
    anm->searchUpdateMaterialID(self);
    u16 materialNum = anm->getUpdateMaterialNum();
    for (u16 i = 0; i < materialNum; i++) {
        u16 materialID = anm->getUpdateMaterialID(i);
        if (materialID < self->mMaterialNum) {
            fn_800AF8DC(&self->mMaterials[materialID], anm);
        }
    }
}

/* J2DScreen::setAnimation(J2DAnmTevRegKey*) */
extern "C" void fn_8009DDD0(J2DScreen* self, J2DAnmTevRegKey* anm) {
    anm->searchUpdateMaterialID(self);
    u16 cRegMaterialNum = anm->getCRegUpdateMaterialNum();
    for (u16 i = 0; i < cRegMaterialNum; i++) {
        u16 materialID = anm->getCRegUpdateMaterialID(i);
        if (materialID < self->mMaterialNum) {
            fn_800AFA70(&self->mMaterials[materialID], anm);
        }
    }
    u16 kRegMaterialNum = anm->getKRegUpdateMaterialNum();
    for (u16 i = 0; i < kRegMaterialNum; i++) {
        u16 materialID = anm->getKRegUpdateMaterialID(i);
        if (materialID < self->mMaterialNum) {
            fn_800AFA70(&self->mMaterials[materialID], anm);
        }
    }
}

struct J2DAnmVtxColor;
struct J2DAnmVisibilityFull;
extern "C" void fn_80096D8C(J2DPane* self, J2DAnmVtxColor* anm);       /* J2DPane::setVtxColorAnimation */
extern "C" void fn_80096CD8(J2DPane* self, J2DAnmVisibilityFull* anm); /* J2DPane::setVisibileAnimation */

/* J2DScreen::setAnimation(J2DAnmVtxColor*) */
extern "C" void fn_8009DEBC(J2DScreen* self, J2DAnmVtxColor* anm) {
    fn_80096D8C(self, anm);
}

/* J2DScreen::setAnimation(J2DAnmVisibilityFull*) */
extern "C" void fn_8009DEDC(J2DScreen* self, J2DAnmVisibilityFull* anm) {
    fn_80096CD8(self, anm);
}

#pragma cplusplus reset

s32 fn_8009DEFC(void) {
    return 8;
}

#pragma cplusplus on
extern "C" void fn_8009DF04(J2DPane* self) {
    self->makeMatrix(self->mTranslateX, self->mTranslateY);
}

extern "C" void fn_80096A94(J2DPane* self, J2DAnmBase* anm); /* J2DPane::setAnimation */
extern "C" void fn_80096BBC(J2DPane* self);                  /* J2DPane::clearAnmTransform (inferred) */

/* J2DScreen::setAnimation(J2DAnmBase*) */
extern "C" void fn_8009DF58(J2DScreen* self, J2DAnmBase* anm) {
    fn_80096A94(self, anm);
}

/* J2DScreen::clearAnmTransform (inferred) */
extern "C" void fn_8009DF78(J2DScreen* self) {
    fn_80096BBC(self);
}

extern "C" void fn_80096B7C(J2DPane* self, J2DAnmTransform* anm); /* J2DPane::setAnimation */

/* J2DScreen::setAnimation(J2DAnmTransform*) */
extern "C" void fn_8009DF38(J2DScreen* self, J2DAnmTransform* anm) {
    fn_80096B7C(self, anm);
}
#pragma cplusplus reset

void fn_8009DF98(void) {

}

void fn_8009DF9C(void) {

}

J2DTextBox* fn_8009DFA0(J2DTextBox* self) {
    fn_800948E0(self);
    self->vtable = lbl_80499888;
    self->mFont = NULL;
    self->mCharColor = 0xFFFFFFFF;
    self->mGradientColor = 0xFFFFFFFF;
    self->mStringPtr = NULL;
    self->mWhite = 0xFFFFFFFF;
    self->mBlack = 0xFFFFFFFF;
    fn_8009E6DC(self, NULL, NULL, 0, 2, 2);
    return self;
}

J2DTextBox* fn_8009E018(J2DTextBox* self, const char* fontName, const char* string, s16 length) {
    fn_800948E0(self);
    self->vtable = lbl_80499888;
    self->mFont = NULL;
    self->mCharColor = 0xFFFFFFFF;
    self->mGradientColor = 0xFFFFFFFF;
    self->mStringPtr = NULL;
    self->mWhite = 0xFFFFFFFF;
    self->mBlack = 0xFFFFFFFF;
    fn_8009E6DC(self, fn_8009DB08(fontName), string, length, 2, 2);
    return self;
}

#pragma cplusplus on
/* J2DTextBox::J2DTextBox(J2DPane*, JSURandomInputStream*, JKRArchive*) */
extern "C" J2DTextBox* fn_8009E0BC(J2DTextBox* self, J2DPane* parent, JSURandomInputStream* stream, JKRArchive* archive) {
    fn_800948E0(self);
    self->vtable = lbl_80499888;
    self->mFont = 0;
    self->mCharColor = 0xFFFFFFFF;
    self->mGradientColor = 0xFFFFFFFF;
    self->mStringPtr = 0;
    self->mWhite = 0xFFFFFFFF;
    self->mBlack = 0xFFFFFFFF;
    fn_8009E904(self, parent, stream, archive);
    return self;
}

extern "C" J2DTextBox* fn_8009E150(J2DTextBox* self, J2DPane* parent, JSURandomInputStream* stream, u32 flags,
                                   J2DMaterial* materials) {
    fn_800948E0(self);
    self->vtable = lbl_80499888;
    self->mFont = 0;
    self->mCharColor = 0xFFFFFFFF;
    self->mGradientColor = 0xFFFFFFFF;
    self->mStringPtr = 0;
    self->mWhite = 0xFFFFFFFF;
    self->mBlack = 0xFFFFFFFF;

    s32 position = stream->getPosition();
    J2DScrnBlockHeader header;
    fn_80086AF8(stream, &header, sizeof(header));
    ((J2DPane*)self)->mKind = 'TBX1';

    s32 panePosition = stream->getPosition();
    J2DScrnBlockHeader paneHeader;
    fn_80086CC0(stream, &paneHeader, sizeof(paneHeader));
    fn_80096684((J2DPane*)self, parent, stream);
    fn_80086D7C(stream, panePosition + paneHeader.mSize, 0);

    J2DTextBoxExInfo info;
    fn_80086AF8(stream, &info, sizeof(info));
    J2DMaterial* material = 0;
    if (info.mMaterialIndex != 0xFFFF) {
        material = &materials[info.mMaterialIndex];
        if (material != 0) {
            if (material->getTevBlock() != 0) {
                JUTFont* font = material->getTevBlock()->getFont();
                if (font != 0) {
                    self->mFont = font;
                    material->getTevBlock()->setFontUndeleteFlag();
                }
            }
            ((J2DPane*)self)->mAlpha = material->getColorBlock()->getMatColor(0)->a;
        }
    }
    self->mCharSpacing = info.mCharSpacing;
    self->mLineSpacing = info.mLineSpacing;
    self->mFontSizeX = info.mFontSizeX;
    self->mFontSizeY = info.mFontSizeY;
    self->mBinding = (info.mHBinding << 2) | info.mVBinding;
    *(JUTColor*)&self->mCharColor = JUTColor(info.mCharColor);
    *(JUTColor*)&self->mGradientColor = JUTColor(info.mGradientColor);
    ((J2DPane*)self)->setConnectParent(info.mConnectParent != 0);

    u16 bufferSize = 0;
    if (!(flags & 0x02000000)) {
        bufferSize = info.mBufferSize;
        if ((s16)info.mBufferSize == -1) {
            bufferSize = info.mStringLength + 1;
        }
    }
    self->mStringLength = 0;
    self->mStringPtr = 0;
    if (bufferSize != 0) {
        self->mStringPtr = (char*)fn_80084478(bufferSize);
    }
    if (self->mStringPtr != 0) {
        self->mStringLength = bufferSize;
        u16 length = bufferSize - 1 < info.mStringLength ? (u16)(bufferSize - 1) : info.mStringLength;
        fn_80086CC0(stream, self->mStringPtr, length);
        self->mStringPtr[length] = 0;
    }
    stream->skip(info.mStringLength);
    fn_80086D7C(stream, position + header.mSize, 0);

    *(JUTColor*)&self->mBlack = JUTColor(0);
    *(JUTColor*)&self->mWhite = JUTColor(0xFFFFFFFF);
    if (material != 0 && material->getTevBlock() != 0 && material->getTevBlock()->getTevStageNum() != 1) {
        GXColorS10 black;
        GXColorS10 white;

        J2DGXColorS10* tevColor = material->getTevBlock()->getTevColor(0);
        black.r = tevColor->r;
        black.g = tevColor->g;
        black.b = tevColor->b;
        black.a = tevColor->a;
        tevColor = material->getTevBlock()->getTevColor(1);
        white.r = tevColor->r;
        white.g = tevColor->g;
        white.b = tevColor->b;
        white.a = tevColor->a;

        *(JUTColor*)&self->mBlack = JUTColor(black.r, black.g, black.b, black.a);
        *(JUTColor*)&self->mWhite = JUTColor(white.r, white.g, white.b, white.a);
    }
    self->unk_0x10C[0] = 0.0f;
    self->unk_0x10C[1] = 0.0f;
    self->mFontOwned = true;
    return self;
}
#pragma cplusplus reset

#pragma cplusplus reset

void fn_8009E5B0(void) {

}

s32 fn_8009E5B4(void) {
    return 0;
}

#pragma cplusplus on
/* J2DTextBox::J2DTextBox(u64, const TBox2&, const ResFONT*, const char*, s16, HBinding, VBinding) */
extern "C" J2DTextBox* fn_8009E5BC(J2DTextBox* self, u64 tag, const TBox2* bounds, const ResFONT* font, const char* string,
                                   s16 length, s32 hBinding, s32 vBinding) {
    fn_80094C4C(self, tag, bounds);
    self->vtable = lbl_80499888;
    self->mFont = 0;
    self->mCharColor = 0xFFFFFFFF;
    self->mGradientColor = 0xFFFFFFFF;
    self->mStringPtr = 0;
    self->mWhite = 0xFFFFFFFF;
    self->mBlack = 0xFFFFFFFF;
    fn_8009E6DC(self, font, string, length, hBinding, vBinding);
    return self;
}

/* J2DTextBox::J2DTextBox(u64, const TBox2&, const char*, const char*, s16, HBinding, VBinding) */
extern "C" J2DTextBox* fn_8009E648(J2DTextBox* self, u64 tag, const TBox2* bounds, const char* fontName, const char* string,
                                   s16 length, s32 hBinding, s32 vBinding) {
    fn_80094C4C(self, tag, bounds);
    self->vtable = lbl_80499888;
    self->mFont = 0;
    self->mCharColor = 0xFFFFFFFF;
    self->mGradientColor = 0xFFFFFFFF;
    self->mStringPtr = 0;
    self->mWhite = 0xFFFFFFFF;
    self->mBlack = 0xFFFFFFFF;
    fn_8009E6DC(self, fn_8009DB08(fontName), string, length, hBinding, vBinding);
    return self;
}

#pragma cplusplus on
extern "C" JUTFont* fn_80090DF0(JUTFont* self, const void* resFont, void* heap); /* JUTResFont::JUTResFont */
extern "C" u32 strlen(const char* str);
extern "C" char* fn_8006D97C(char* dst, const char* src, u32 n); /* strncpy */
extern "C" void fn_8009E6DC(J2DTextBox* self, const void* resFont, const char* string, s16 length, s32 hBinding, s32 vBinding) {
    if (resFont != 0) {
        JUTFont* font = (JUTFont*)fn_80084370(0x70);
        if (font != 0) {
            font = fn_80090DF0(font, resFont, 0);
        }
        self->mFont = font;
    }
    self->mCharColor = 0xFFFFFFFF;
    self->mGradientColor = 0xFFFFFFFF;
    *(JUTColor*)&self->mBlack = JUTColor(0);
    *(JUTColor*)&self->mWhite = JUTColor(0xFFFFFFFF);
    self->mBinding = (hBinding << 2) | vBinding;
    self->mStringLength = 0;
    self->mStringPtr = 0;
    if (string != 0 && length != 0) {
        u32 stringLength = strlen(string);
        u16 size = length;
        if (length == -1) {
            if (stringLength >= 0xFFFF) {
                stringLength = 0xFFFE;
            }
            size = stringLength + 1;
        }
        self->mStringPtr = (char*)fn_80084478(size);
        if (size != 0 && self->mStringPtr != 0) {
            fn_8006D97C(self->mStringPtr, string, size - 1);
            self->mStringPtr[size - 1] = 0;
            self->mStringLength = size;
        }
    }
    self->unk_0x10C[0] = 0.0f;
    self->unk_0x10C[1] = 0.0f;
    self->mCharSpacing = 0.0f;
    if (self->mFont == 0) {
        self->mLineSpacing = 0.0f;
        self->mFontSizeX = 0.0f;
        self->mFontSizeY = 0.0f;
    } else {
        self->mLineSpacing = ((JUTFont*)self->mFont)->getLeading();
        self->mFontSizeX = ((JUTFont*)self->mFont)->getWidth();
        self->mFontSizeY = ((JUTFont*)self->mFont)->getHeight();
    }
    ((J2DPane*)self)->mKind = 'TBX1';
    self->mFontOwned = true;
}

#pragma cplusplus on
extern "C" void fn_80094ED8(J2DPane* self, J2DPane* parent, JSURandomInputStream* stream); /* J2DPane::makePaneStream */
extern "C" void* fn_80096948(J2DPane* self, JSURandomInputStream* stream, u32 resType, JKRArchive* archive); /* J2DPane::getPointer */
extern "C" void fn_8009E904(J2DTextBox* self, J2DPane* parent, JSURandomInputStream* stream, JKRArchive* archive) {
    s32 position = stream->getPosition();
    J2DScrnBlockHeader header;
    fn_80086AF8(stream, &header, sizeof(header));
    ((J2DPane*)self)->mKind = header.mTag;
    fn_80094ED8((J2DPane*)self, parent, stream);

    u8 paramCount = stream->readU8();
    void* resFont = fn_80096948((J2DPane*)self, stream, 'FONT', archive);
    if (resFont != 0) {
        JUTFont* font = (JUTFont*)fn_80084370(0x70);
        if (font != 0) {
            font = fn_80090DF0(font, resFont, 0);
        }
        self->mFont = font;
    }
    self->mCharColor = stream->readU32();
    self->mGradientColor = stream->readU32();
    self->mBinding = stream->readU8();
    self->mCharSpacing = stream->readS16();
    self->mLineSpacing = stream->readS16();
    self->mFontSizeX = stream->readU16();
    self->mFontSizeY = stream->readU16();

    s16 length = stream->readU16();
    self->mStringPtr = (char*)fn_80084478(length + 1);
    if (self->mStringPtr != 0) {
        fn_80086AF8(stream, self->mStringPtr, length);
        self->mStringPtr[length] = 0;
        self->mStringLength = length + 1;
    } else {
        stream->skip(length);
        self->mStringLength = 0;
    }

    paramCount -= 10;
    if (paramCount != 0) {
        if (stream->readU8() != 0) {
            ((J2DPane*)self)->setConnectParent(true);
        }
        paramCount--;
    }
    *(JUTColor*)&self->mBlack = JUTColor(0);
    *(JUTColor*)&self->mWhite = JUTColor(0xFFFFFFFF);
    if (paramCount != 0) {
        self->mBlack = stream->readU32();
        paramCount--;
    }
    if (paramCount != 0) {
        self->mWhite = stream->readU32();
    }
    self->unk_0x10C[0] = 0.0f;
    self->unk_0x10C[1] = 0.0f;
    fn_80086D7C(stream, position + header.mSize, 0);
    self->mFontOwned = true;
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
/* J2DTextBox::~J2DTextBox */
extern "C" J2DTextBox* dtor_8009EC54(J2DTextBox* self, s16 flag) {
    if (self != 0) {
        self->vtable = lbl_80499888;
        if (self->mFontOwned) {
            delete (JUTFont*)self->mFont;
        }
        fn_800845A4(self->mStringPtr);
        fn_800953D4((J2DPane*)self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

/* J2DTextBox::setFont */
extern "C" void fn_8009ECEC(J2DTextBox* self, JUTFont* font) {
    if (font != 0) {
        if (self->mFontOwned) {
            delete (JUTFont*)self->mFont;
        }
        self->mFont = font;
        self->mFontOwned = false;
    }
}

#pragma cplusplus on
#pragma auto_inline off
/* J2DTextBox::draw(f32, f32) */
extern "C" void fn_8009ED5C(J2DTextBox* self, f32 x, f32 y) {
    if (((J2DPane*)self)->unk_0xB0) {
        J2DPrint print;
        Mtx mtx;

        fn_8009AB8C(&print, (JUTFont*)self->mFont, self->mCharSpacing, self->mLineSpacing, *(JUTColor*)&self->mCharColor,
                    *(JUTColor*)&self->mGradientColor, *(JUTColor*)&self->mBlack, *(JUTColor*)&self->mWhite);
        print.setFontSize(self->mFontSizeX, self->mFontSizeY);
        ((J2DPane*)self)->makeMatrix(x, y, 0.0f, 0.0f);
        fn_8005FDF4(((J2DPane*)self)->mPositionMtx, 0);
        fn_8005FE94(0); /* GX_PNMTX0 */
        fn_8005E8B8(0);
        for (int i = 0; i < 16; i++) {
            fn_8005E8DC(i);
        }
        fn_8005B93C(1);
        fn_8005B6BC(0, 1, 4, 0x3C, 0, 0x7D); /* GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_PTIDENTITY */
        if (self->mStringPtr != 0) {
            fn_8009AF70(&print, 0.0f, 0.0f, ((J2DPane*)self)->mAlpha, "%s", self->mStringPtr);
        }
        fn_80046898(mtx);
        fn_8005FDF4(mtx, 0);
        fn_8009AC20(&print, -1);
    }
}

#pragma cplusplus on
extern "C" void fn_8009EF00(J2DTextBox* self, f32 x, f32 y, f32 width, s32 hBinding) {
    if (((J2DPane*)self)->unk_0xB0) {
        u32 print[sizeof(J2DPrint) / sizeof(u32)]; /* a J2DPrint, constructed by fn_8009AB8C */
        Mtx mtx;

        fn_8009AB8C((J2DPrint*)print, (JUTFont*)self->mFont, self->mCharSpacing, self->mLineSpacing, *(JUTColor*)&self->mCharColor,
                    *(JUTColor*)&self->mGradientColor, *(JUTColor*)&self->mBlack, *(JUTColor*)&self->mWhite);
        ((J2DPrint*)print)->setFontSize(self->mFontSizeX, self->mFontSizeY);
        ((J2DPane*)self)->makeMatrix(x, y, 0.0f, 0.0f);
        fn_8005FDF4(((J2DPane*)self)->mPositionMtx, 0);
        fn_8005FE94(0); /* GX_PNMTX0 */
        fn_8005E8B8(0);
        for (int i = 0; i < 16; i++) {
            fn_8005E8DC(i);
        }
        fn_8005B93C(1);
        fn_8005B6BC(0, 1, 4, 0x3C, 0, 0x7D); /* GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_PTIDENTITY */
        if (self->mStringPtr != 0) {
            fn_8009B090((J2DPrint*)print, self->mStringPtr, width, 0.0f, hBinding, 2, 0.0f, -self->mFontSizeY,
                        ((J2DPane*)self)->mAlpha);
        }
        fn_80046898(mtx);
        fn_8005FDF4(mtx, 0);
        fn_8009AC20(print, -1);
    }
}
#pragma cplusplus reset

#pragma auto_inline reset
#pragma cplusplus reset

#pragma cplusplus reset

s32 fn_8009F0D0(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x124);
}

#pragma cplusplus on
/* J2DTextBox::setConnectParent */
extern "C" bool fn_8009F0D8(J2DTextBox* self, bool connected) {
    J2DPaneTree* parent = self->mPaneTree.mParent;
    if (parent == 0) {
        return false;
    }
    if (((J2DPane*)parent->mObject)->getTypeID() != 0x11) {
        return false;
    }
    self->mConnected = connected;
    return connected;
}

extern "C" void fn_8009F150(J2DPicture* self, f32 x, f32 y) {
    Mtx mtx;

    fn_80046898(mtx);
    self->drawSelf(x, y, &mtx);
}

#pragma cplusplus on
/* J2DTextBox::drawSelf(f32, f32, Mtx*) */
extern "C" void fn_8009F1B8(J2DTextBox* self, f32 x, f32 y, Mtx* mtx) {
    J2DPane* pane = (J2DPane*)self;
    J2DPrint print;
    Mtx drawMtx;

    fn_8009AB8C(&print, (JUTFont*)self->mFont, self->mCharSpacing, self->mLineSpacing, *(JUTColor*)&self->mCharColor,
                *(JUTColor*)&self->mGradientColor, *(JUTColor*)&self->mBlack, *(JUTColor*)&self->mWhite);
    print.setFontSize(self->mFontSizeX, self->mFontSizeY);
    fn_800468F8(*mtx, pane->mGlobalMtx, drawMtx);
    fn_8005FDF4(drawMtx, 0);
    fn_8005E8B8(0);
    for (int i = 0; i < 16; i++) {
        fn_8005E8DC(i);
    }
    fn_8005B93C(1);
    fn_8005B6BC(0, 1, 4, 0x3C, 0, 0x7D); /* GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_PTIDENTITY */
    fn_8009AF54(&print, x + pane->mBounds.i.x, y + pane->mBounds.i.y);
    if (self->mStringPtr != 0) {
        fn_8009B090(&print, self->mStringPtr, 0.0001f + pane->mBounds.getWidth(), pane->mBounds.getHeight(),
                    (self->mBinding >> 2) & 3, self->mBinding & 3, self->unk_0x10C[0], self->unk_0x10C[1], pane->mColorAlpha);
    }
    fn_8009AC20(&print, -1);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8009F360(J2DTextBox* self, f32 width, f32 height) {
    if (self->mConnected && &self->mPaneTree != NULL) {
        J2DPaneTree* parentTree = self->mPaneTree.mParent;
        if (parentTree != NULL) {
            J2DPane* parent = (J2DPane*)parentTree->mObject;
            if (parent->getTypeID() == 0x11) {
                const TBox2& bounds = ((J2DPane*)self)->mBounds;
                parent->resize(parent->mBounds.getWidth() + (width - bounds.getWidth()),
                               parent->mBounds.getHeight() + (height - bounds.getHeight()));
                return;
            }
        }
    }
    fn_80095EAC((J2DPane*)self, width, height);
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
/* J2DTextBox::isUsed(const ResFONT*) */
extern "C" bool fn_8009F464(J2DTextBox* self, const ResFONT* font) {
    JUTFont* textFont = (JUTFont*)self->mFont;
    if (textFont && textFont->getResFont() == font) {
        return true;
    }
    return fn_800963B0((J2DPane*)self, font);
}
#pragma cplusplus reset

s32 fn_8009F4D0(void) {
    return 0x13;
}

s32 fn_8009F4D8(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x100);
}

#pragma cplusplus on
/* J2DTextBox::setBlack */
extern "C" bool fn_8009F4E0(J2DTextBox* __restrict self, const JUTColor* __restrict black) {
    *(JUTColor*)&self->mBlack = *black;
    return true;
}

/* J2DTextBox::setWhite */
extern "C" bool fn_8009F508(J2DTextBox* __restrict self, const JUTColor* __restrict white) {
    *(JUTColor*)&self->mWhite = *white;
    return true;
}

/* J2DTextBox::setBlackWhite */
extern "C" bool fn_8009F530(J2DTextBox* __restrict self, const JUTColor* __restrict black, const JUTColor* __restrict white) {
    *(JUTColor*)&self->mBlack = *black;
    *(JUTColor*)&self->mWhite = *white;
    return true;
}
#pragma cplusplus reset

void fn_8009F578(s32 *arg0, void *arg1) {
    *arg0 = M2C_FIELD(arg1, s32 *, 0x12C);
}

void fn_8009F584(s32 *arg0, void *arg1) {
    *arg0 = M2C_FIELD(arg1, s32 *, 0x128);
}

s32 fn_8009F590(void) {
    return 0;
}

#pragma cplusplus on
/* J2DTextBox::isUsed(const ResTIMG*) */
extern "C" bool fn_8009F598(J2DTextBox* self, const ResTIMG* img) {
    return fn_80096328((J2DPane*)self, img);
}
#pragma cplusplus reset

void fn_8009F5B8(void) {

}

#pragma cplusplus on
static inline void J2DWindow_setContentsColor(J2DWindow* self, const JUTColor& contentsColor) {
    JUTColor color(contentsColor);
    fn_800A0CE4(self, JUTColor(color), JUTColor(color), JUTColor(color), JUTColor(color));
}

/* J2DWindow::J2DWindow() */
extern "C" J2DWindow* fn_8009F5BC(J2DWindow* self) {
    fn_800948E0(self);
    *(void***)self = lbl_80499948;
    self->mFrameTexture[0] = 0;
    self->mFrameTexture[1] = 0;
    self->mFrameTexture[2] = 0;
    self->mFrameTexture[3] = 0;
    self->mContentsTexture = 0;
    self->mPalette = 0;
    self->mContentsColor[0].set(0xFFFFFFFF);
    self->mContentsColor[1].set(0xFFFFFFFF);
    self->mContentsColor[2].set(0xFFFFFFFF);
    self->mContentsColor[3].set(0xFFFFFFFF);
    self->mWhite.set(0xFFFFFFFF);
    self->mBlack.set(0xFFFFFFFF);
    self->unk_0x144 = 0;
    J2DWindow_setContentsColor(self, JUTColor(0xFFFFFFFF));
    self->mBlack = JUTColor(0);
    self->mWhite = JUTColor(0xFFFFFFFF);
    return self;
}
#pragma cplusplus reset

#pragma cplusplus on
/* J2DWindow::J2DWindow(J2DPane*, JSURandomInputStream*, JKRArchive*) */
extern "C" J2DWindow* fn_8009F6B4(J2DWindow* self, J2DPane* parent, JSURandomInputStream* stream, JKRArchive* archive) {
    fn_800948E0(self);
    *(void***)self = lbl_80499948;
    self->mFrameTexture[0] = 0;
    self->mFrameTexture[1] = 0;
    self->mFrameTexture[2] = 0;
    self->mFrameTexture[3] = 0;
    self->mContentsTexture = 0;
    self->mPalette = 0;
    self->mContentsColor[0].set(0xFFFFFFFF);
    self->mContentsColor[1].set(0xFFFFFFFF);
    self->mContentsColor[2].set(0xFFFFFFFF);
    self->mContentsColor[3].set(0xFFFFFFFF);
    self->mWhite.set(0xFFFFFFFF);
    self->mBlack.set(0xFFFFFFFF);
    fn_8009FCC0(self, parent, stream, archive);
    return self;
}

#pragma cplusplus on
extern "C" void fn_800A01A4(J2DWindow* self) {
    if (self->mFrameTexture[0] != NULL && self->mFrameTexture[1] != NULL && self->mFrameTexture[2] != NULL &&
        self->mFrameTexture[3] != NULL) {
        self->mMinWidth = self->mFrameTexture[0]->getWidth() + self->mFrameTexture[1]->getWidth();
        self->mMinHeight = self->mFrameTexture[0]->getHeight() + self->mFrameTexture[2]->getHeight();
    } else {
        self->mMinWidth = 1;
        self->mMinHeight = 1;
        return;
    }
    self->unk_0x145[0] = 0;
    if (*self->mFrameTexture[0] != *self->mFrameTexture[1]) {
        self->unk_0x145[0] |= 1;
    }
    if (*self->mFrameTexture[1] != *self->mFrameTexture[3]) {
        self->unk_0x145[0] |= 2;
    }
    if (*self->mFrameTexture[3] != *self->mFrameTexture[2]) {
        self->unk_0x145[0] |= 4;
    }
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
#pragma auto_inline off
extern "C" J2DWindow* fn_800A0420(J2DWindow* self, s16 flag) {
    if (self != NULL) {
        *(void***)self = lbl_80499948;
        dtor_80092364(self->mFrameTexture[0], 1);
        dtor_80092364(self->mFrameTexture[1], 1);
        dtor_80092364(self->mFrameTexture[2], 1);
        dtor_80092364(self->mFrameTexture[3], 1);
        dtor_80084580(self->mPalette);
        dtor_80092364(self->mContentsTexture, 1);
        fn_800953D4(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus on
extern "C" void fn_800A04C8(J2DWindow* self, const TBox2& box) {
    TBox2 contentsBox;
    if (self->mFrameTexture[0] != 0 && self->mFrameTexture[1] != 0 && self->mFrameTexture[2] != 0 &&
        self->mFrameTexture[3] != 0) {
        contentsBox.set(self->mFrameTexture[0]->getWidth(), self->mFrameTexture[0]->getHeight(),
                        box.getWidth() - self->mFrameTexture[1]->getWidth(),
                        box.getHeight() - self->mFrameTexture[2]->getHeight());
    } else {
        contentsBox.set(0.0f, 0.0f, box.getWidth(), box.getHeight());
    }
    self->draw_private(box, contentsBox);
}

#pragma cplusplus on
extern "C" f32 lbl_8053BA78;
#pragma cplusplus on
extern "C" void fn_800A0A80(J2DWindow* self, const TBox2& box, const TBox2& contentsBox) {
    Mtx mtx;

    if (box.getWidth() >= self->mMinWidth && box.getHeight() >= self->mMinHeight && self->unk_0xB0) {
        self->makeMatrix(box.i.x, box.i.y, 0.0f, 0.0f);
        fn_8005FDF4(self->mPositionMtx, 0);
        fn_8005FE94(0);
        f32 height = box.getHeight();
        f32 width = box.getWidth();
        self->mColorAlpha = self->mAlpha;
        fn_800A05FC(self, TBox2(lbl_8053BA78, lbl_8053BA78, width, height), contentsBox);
        fn_80046898(mtx);
        fn_8005FDF4(mtx, 0);
    }
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800A0BB8(J2DWindow* self, f32 width, f32 height) {
    f32 oldWidth = self->mBounds.getWidth();
    f32 oldHeight = self->mBounds.getHeight();
    fn_80095EAC(self, width, height);

    f32 dx = width - oldWidth;
    f32 dy = height - oldHeight;
    self->mContentsBounds.f.add(dx, dy);

    for (JSUPaneTreeIterator iter(self->mPaneTree.getFirstChild()); iter != self->mPaneTree.getEndChild(); ++iter) {
        if (iter->getTypeID() == 0x13) {
            J2DPane* child = iter.getObject();
            if (((J2DTextBox*)child)->mConnected) {
                fn_80095EAC(child, dx + child->mBounds.getWidth(), dy + child->mBounds.getHeight());
            }
        }
    }
}
#pragma cplusplus reset

#pragma auto_inline reset
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800A0CE4(J2DWindow* __restrict self, const JUTColor& __restrict color0, const JUTColor& __restrict color1,
                            const JUTColor& __restrict color2, const JUTColor& __restrict color3) {
    self->mContentsColor[0] = color0.toUInt32();
    self->mContentsColor[1] = color1.toUInt32();
    self->mContentsColor[2] = color2.toUInt32();
    self->mContentsColor[3] = color3.toUInt32();
}

extern "C" void fn_800A0D90(J2DPicture* self, f32 x, f32 y) {
    Mtx mtx;

    fn_80046898(mtx);
    self->drawSelf(x, y, &mtx);
}

extern "C" void fn_800A0DF8(J2DWindow* self, f32 x, f32 y, Mtx* mtx) {
    Mtx drawMtx;
    TBox2 box(self->mBounds);

    box.addPos(x, y);
    if (box.getWidth() >= self->mMinWidth && box.getHeight() >= self->mMinHeight) {
        fn_800468F8(*mtx, self->mGlobalMtx, drawMtx);
        fn_8005FDF4(drawMtx, 0);
        fn_800A05FC(self, box, self->mContentsBounds);
    }
    fn_8009614C(self, self->mContentsBounds);
}

extern "C" void fn_8005D3C8(u8 numChans); /* GXSetNumChans */
extern "C" void fn_800A0EF0(J2DWindow* self, const TBox2& box) {
    if (box.isValid()) {
        fn_8005D3C8(1);
        fn_8005B93C(0);
        fn_8005F11C(1);
        fn_8005E9E0(0, 4); /* GX_TEVSTAGE0, GX_PASSCLR */
        fn_8005EF80(0, 0xFF, 0xFF, 4);
        if ((self->mContentsColor[0] & 0xFF) == 0xFF && (self->mContentsColor[1] & 0xFF) == 0xFF &&
            (self->mContentsColor[2] & 0xFF) == 0xFF && (self->mContentsColor[3] & 0xFF) == 0xFF &&
            self->mColorAlpha == 0xFF) {
            fn_8005F48C(0, 1, 0, 0xF);
        } else {
            fn_8005F48C(1, 4, 5, 0xF);
        }
        fn_8005AD7C();
        fn_8005A464(9, 1);   /* GX_VA_POS, GX_DIRECT */
        fn_8005A464(0xB, 1); /* GX_VA_CLR0, GX_DIRECT */
        fn_8005D404(4, 0, 0, 1, 0, 0, 2);
        fn_8005E8B8(0);
        for (s32 i = 0; i < 16; i++) {
            fn_8005E8DC(i);
        }

        if (self->mContentsTexture == NULL) {
            JUTColor color0(self->mContentsColor[0].toUInt32());
            JUTColor color2(self->mContentsColor[2].toUInt32());
            JUTColor color1(self->mContentsColor[1].toUInt32());
            JUTColor color3(self->mContentsColor[3].toUInt32());
            if (self->mColorAlpha != 0xFF) {
                color0.a = color0.a * self->mColorAlpha / 0xFF;
                color2.a = color2.a * self->mColorAlpha / 0xFF;
                color1.a = color1.a * self->mColorAlpha / 0xFF;
                color3.a = color3.a * self->mColorAlpha / 0xFF;
            }
            fn_8005ADB4(0, 9, 1, 4, 0); /* GX_VA_POS, GX_POS_XYZ, GX_F32 */
            fn_8005C24C(0x80, 0, 4);    /* GX_QUADS */
            f32 x0 = box.i.x;
            f32 y0 = box.i.y;
            f32 z = 0.0f;
            f32 x1 = box.f.x;
            f32 y1 = box.f.y;
            GXPosition3f32(x0, y0, z);
            GXColor1u32(color0);
            GXPosition3f32(x1, y0, z);
            GXColor1u32(color1);
            GXPosition3f32(x1, y1, z);
            GXColor1u32(color3);
            GXPosition3f32(x0, y1, z);
            GXColor1u32(color2);
            fn_8005ADB4(0, 9, 1, 3, 0); /* GX_VA_POS, GX_POS_XYZ, GX_S16 */
        } else {
            fn_8005AD7C();
            fn_8005A464(9, 1);
            fn_8005A464(0xB, 1);
            fn_8005A464(0xD, 1); /* GX_VA_TEX0, GX_DIRECT */
            fn_8005B93C(1);
            fn_800A15D8(self, box.i.x, box.i.y, box.getWidth(), box.getHeight());
        }
    }
}

#pragma cplusplus on
extern "C" void fn_800A122C(J2DWindow* self, JUTTexture* texture, f32 x, f32 y, f32 width, f32 height, u16 s1, u16 t1,
                            u16 s0, u16 t0, bool load) {
    f32 x1 = x + width;
    f32 y1 = y + height;
    f32 z = 0.0f;

    if (load) {
        fn_80092984(texture, 0);
        fn_800A1938(self, texture, self->mBlack, self->mWhite);
    }

    u32 rgba = 0xFFFFFF00;
    rgba |= self->mColorAlpha;
    JUTColor color(rgba);
    fn_8005ADB4(0, 9, 1, 4, 0); /* GX_VA_POS, GX_POS_XYZ, GX_F32 */
    fn_8005C24C(0x80, 0, 4);    /* GX_QUADS */
    GXPosition3f32(x, y, z);
    GXColor1u32(color);
    GXTexCoord2u16(s0, t0);
    GXPosition3f32(x1, y, z);
    GXColor1u32(color);
    GXTexCoord2u16(s1, t0);
    GXPosition3f32(x1, y1, z);
    GXColor1u32(color);
    GXTexCoord2u16(s1, t1);
    GXPosition3f32(x, y1, z);
    GXColor1u32(color);
    GXTexCoord2u16(s0, t1);
    fn_8005ADB4(0, 9, 1, 3, 0); /* GX_VA_POS, GX_POS_XYZ, GX_S16 */
}

extern "C" void fn_800A13AC(J2DWindow* self, JUTTexture* texture, f32 x, f32 y, bool mirrorX, bool mirrorY, bool load) {
    f32 y1;
    f32 x1;
    x1 = x + texture->getWidth();
    y1 = y + texture->getHeight();

    if (load) {
        fn_80092984(texture, 0);
        fn_800A1938(self, texture, self->mBlack, self->mWhite);
    }

    JUTColor color(self->mColorAlpha | 0xFFFFFFFFFFFFFF00ULL);
    fn_8005ADB4(0, 9, 1, 4, 0); /* GX_VA_POS, GX_POS_XYZ, GX_F32 */
    fn_8005C24C(0x80, 0, 4);    /* GX_QUADS */
    f32 z = 0.0f;
    s16 s0 = mirrorX ? 0x8000 : 0;
    s16 t0 = mirrorY ? 0x8000 : 0;
    s16 s1 = mirrorX ? 0 : 0x8000;
    s16 t1 = mirrorY ? 0x8000 : 0;
    s16 s2 = mirrorX ? 0 : 0x8000;
    s16 t2 = mirrorY ? 0 : 0x8000;
    s16 s3 = mirrorX ? 0x8000 : 0;
    s16 t3 = mirrorY ? 0 : 0x8000;
    GXPosition3f32(x, y, z);
    GXColor1u32(color);
    GXTexCoord2s16(s0, t0);
    GXPosition3f32(x1, y, z);
    GXColor1u32(color);
    GXTexCoord2s16(s1, t1);
    GXPosition3f32(x1, y1, z);
    GXColor1u32(color);
    GXTexCoord2s16(s2, t2);
    GXPosition3f32(x, y1, z);
    GXColor1u32(color);
    GXTexCoord2s16(s3, t3);
    fn_8005ADB4(0, 9, 1, 3, 0); /* GX_VA_POS, GX_POS_XYZ, GX_S16 */
}

extern "C" void fn_800A15D8(J2DWindow* self, f32 x, f32 y, f32 width, f32 height) {
    f32 x1 = x + width;
    f32 y1 = y + height;
    f32 z = 0.0f;
    f32 repeatS = width / self->mContentsTexture->getWidth();
    f32 s0 = -(repeatS - 1.0f) / 2.0f;
    f32 repeatT = height / self->mContentsTexture->getHeight();
    f32 t0 = -(repeatT - 1.0f) / 2.0f;
    f32 s1 = s0 + repeatS;
    f32 t1 = t0 + repeatT;

    JUTColor color[4];
    self->getContentsColor(color[0], color[1], color[2], color[3]);
    if (self->mColorAlpha != 0xFF) {
        color[0].a = color[0].a * self->mColorAlpha / 0xFF;
        color[1].a = color[1].a * self->mColorAlpha / 0xFF;
        color[2].a = color[2].a * self->mColorAlpha / 0xFF;
        color[3].a = color[3].a * self->mColorAlpha / 0xFF;
    }

    fn_80092984(self->mContentsTexture, 0);
    fn_800A1938(self, self->mContentsTexture, JUTColor(0), JUTColor(0xFFFFFFFF));
    fn_8005ADB4(0, 13, 1, 4, 0);  /* GX_VA_TEX0, GX_TEX_ST, GX_F32 */
    fn_8005ADB4(0, 9, 1, 4, 0);   /* GX_VA_POS, GX_POS_XYZ, GX_F32 */
    fn_8005C24C(0x80, 0, 4);      /* GX_QUADS */
    GXPosition3f32(x, y, z);
    GXColor1u32(color[0]);
    GXTexCoord2f32(s0, t0);
    GXPosition3f32(x1, y, z);
    GXColor1u32(color[1]);
    GXTexCoord2f32(s1, t0);
    GXPosition3f32(x1, y1, z);
    GXColor1u32(color[3]);
    GXTexCoord2f32(s1, t1);
    GXPosition3f32(x, y1, z);
    GXColor1u32(color[2]);
    GXTexCoord2f32(s0, t1);
    fn_8005ADB4(0, 13, 1, 2, 15); /* GX_VA_TEX0, GX_TEX_ST, GX_U16 */
    fn_8005ADB4(0, 9, 1, 3, 0);   /* GX_VA_POS, GX_POS_XYZ, GX_S16 */
}
#pragma cplusplus reset

void fn_8005EA6C(s32 stage, s32 a, s32 b, s32 c, s32 d);                        /* GXSetTevColorIn */
void fn_8005EAB0(s32 stage, s32 a, s32 b, s32 c, s32 d);                        /* GXSetTevAlphaIn */
void fn_8005EAF4(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 outReg); /* GXSetTevColorOp */
void fn_8005EB5C(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 outReg); /* GXSetTevAlphaOp */
extern "C" void fn_8005EBC4(s32 reg, GXColor color);                            /* GXSetTevColor */
void fn_800A1938(void *arg1, u32 *arg2, u32 *arg3) {
    M2C_UNK fn_8005EA6C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_8005EAB0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_8005EAF4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_8005EB5C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_8005EBC4(M2C_UNK, u32 *);
    u32 sp1C;
    s32 sp18;
    u32 sp14;
    u32 sp10;
    u32 spC;
    s32 sp8;

    if (((u32) *arg2 == 0U) && ((u32) (*arg3 + 0x10000) == -1U)) {
        fn_8005EF80(0, 0, 0, 4);
        fn_8005EA6C(0, 0xF, 8, 0xA, 0xF);
        if ((s32) M2C_FIELD(M2C_FIELD(arg1, void **, 0x20), u8 *, 1) != 0) {
            fn_8005EAB0(0, 7, 4, 5, 7);
        } else {
            sp18 = -1;
            sp1C = -1U;
            fn_8005EBC4(3, &sp1C);
            fn_8005EAB0(0, 7, 3, 5, 7);
        }
        fn_8005EAF4(0, 0, 0, 0, 1, 0);
        fn_8005EB5C(0, 0, 0, 0, 1, 0);
        fn_8005F11C(1);
        fn_8005F48C(1, 4, 5, 0xF);
    } else {
        fn_8005EF80(0, 0, 0, 0xFF);
        sp14 = *arg2;
        fn_8005EBC4(1, &sp14);
        sp10 = *arg3;
        fn_8005EBC4(2, &sp10);
        fn_8005EA6C(0, 2, 4, 8, 0xF);
        if ((s32) M2C_FIELD(M2C_FIELD(arg1, void **, 0x20), u8 *, 1) != 0) {
            fn_8005EAB0(0, 1, 2, 4, 7);
        } else {
            sp8 = -1;
            spC = -1U;
            fn_8005EBC4(3, &spC);
            fn_8005EAB0(0, 1, 2, 3, 7);
        }
        fn_8005EAF4(0, 0, 0, 0, 1, 0);
        fn_8005EB5C(0, 0, 0, 0, 1, 0);
        fn_8005EF80(1, 0xFF, 0xFF, 4);
        fn_8005EA6C(1, 0xF, 0, 0xA, 0xF);
        fn_8005EAB0(1, 7, 0, 5, 7);
        fn_8005EAF4(1, 0, 0, 0, 1, 0);
        fn_8005EB5C(1, 0, 0, 0, 1, 0);
        fn_8005F11C(2);
    }
    fn_8005B6BC(0, 1, 4, 0x3C, 0, 0x7D);
    fn_8005F48C(1, 4, 5, 0xF);
}

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
extern "C" JUTTexture* fn_800A1C10(const J2DWindow* self, u8 frame, u8 index) {
    JUTTexture* textures[4] = { self->mFrameTexture[0], self->mFrameTexture[1], self->mFrameTexture[2],
                                self->mFrameTexture[3] };

    if (frame >= 4 || index != 0) {
        return 0;
    }
    return textures[frame];
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" bool fn_800A1C8C(J2DWindow* self, const ResTIMG* img) {
    JUTTexture* textures[5] = { self->mFrameTexture[0], self->mFrameTexture[1], self->mFrameTexture[2],
                                self->mFrameTexture[3], self->mContentsTexture };

    for (u8 i = 0; i < 5; i++) {
        if (textures[i] != 0 && textures[i]->getTexInfo() == img) {
            return true;
        }
    }
    return fn_80096328(self, img);
}
#pragma cplusplus reset

s32 fn_800A1D44(void) {
    return 0x11;
}

#pragma cplusplus on
extern "C" void fn_800A1D4C(J2DDrawPane* self, f32 x, f32 y, f32 width, f32 height) {
    self->draw(TBox2(x, y, x + width, y + height));
}

extern "C" bool fn_800A1D94(J2DWindow* __restrict self, const JUTColor* __restrict black) {
    self->mBlack = *black;
    return true;
}

#pragma cplusplus on
extern "C" bool fn_800A1DBC(J2DWindow* __restrict self, const JUTColor* __restrict white) {
    self->mWhite = *white;
    return true;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" bool fn_800A1DE4(J2DWindow* __restrict self, const JUTColor* __restrict black, const JUTColor* __restrict white) {
    self->mBlack = *black;
    self->mWhite = *white;
    return true;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" JUTColor fn_800A1E2C(const J2DWindow* self) {
    return self->mBlack;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" JUTColor fn_800A1E38(const J2DWindow* self) {
    return self->mWhite;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" JUTTexture* fn_800A1E44(const J2DWindow* self, u8 index) {
    if (index != 0) {
        return 0;
    }
    return self->mContentsTexture;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800A1E5C(const J2DWindow* self, J2DWindowExMaterial* material) {
    material->mFrameMaterial[0] = 0;
    material->mFrameMaterial[1] = 0;
    material->mFrameMaterial[2] = 0;
    material->mFrameMaterial[3] = 0;
    material->mContentsMaterial = 0;
}
#pragma cplusplus reset

#pragma cplusplus reset

s32 fn_800A1E78(void) {
    return 0;
}

s32 fn_800A1E80(void) {
    return 0;
}

#pragma cplusplus on
/* J2DWindow::isUsed(const ResFONT*) */
extern "C" bool fn_800A1E88(J2DWindow* self, const ResFONT* font) {
    return fn_800963B0(self, font);
}
#pragma cplusplus reset

void fn_800A1EA8(void) {

}


#pragma cplusplus on
/* J2DWindowEx::J2DWindowEx(J2DPane*, JSURandomInputStream*, u32, J2DMaterial*) */
extern "C" J2DWindowEx* fn_800A1EAC(J2DWindowEx* self, J2DPane* parent, JSURandomInputStream* stream, u32 flags,
                                    J2DMaterial* materials) {
    fn_8009F5BC(self);
    *(void***)self = lbl_80499A18;
    self->unk_0x174 = 0;
    self->mAnmVtxColor = 0;

    s32 position = stream->getPosition();
    J2DScrnBlockHeader header;
    fn_80086AF8(stream, &header, sizeof(header));
    self->mKind = header.mTag;

    s32 panePosition = stream->getPosition();
    J2DScrnBlockHeader paneHeader;
    fn_80086CC0(stream, &paneHeader, sizeof(paneHeader));
    fn_80096684(self, parent, stream);
    fn_80086D7C(stream, panePosition + paneHeader.mSize, 0);

    J2DWindowExInfo info;
    fn_80086AF8(stream, &info, sizeof(info));
    JUTColor* contentsColor[4] = { &self->mContentsColor[0], &self->mContentsColor[1], &self->mContentsColor[2],
                                   &self->mContentsColor[3] };
    for (u32 i = 0; i < 4; i++) {
        self->frameMaterialIndex(i) = info.mFrameMaterialIndex[i];
        self->frameMaterial(i) = 0;
        if (self->frameMaterialIndex(i) != 0xFFFF) {
            self->frameMaterial(i) = &materials[self->frameMaterialIndex(i)];
            materials[self->frameMaterialIndex(i)].mPane = self;
        }
        self->vtxColorIndex(i) = info.mVtxColorIndex[i];
        *contentsColor[i] = JUTColor(info.mContentsColor[i]);
    }
    self->unk_0x144 = info.unk_0x18;
    self->mContentsBounds.set(info.mContentsX, info.mContentsY, info.mContentsX + info.mContentsWidth,
                              info.mContentsY + info.mContentsHeight);
    self->mAnmVisibilityIndex = info.mAnmVisibilityIndex;
    self->mContentsMaterialIndex = info.mContentsMaterialIndex;
    self->mContentsMaterial = 0;
    if (self->mContentsMaterialIndex != 0xFFFF) {
        self->mContentsMaterial = &materials[self->mContentsMaterialIndex];
        materials[self->mContentsMaterialIndex].mPane = self;
    }
    fn_80086D7C(stream, position + header.mSize, 0);

    self->rewriteAlpha();
    self->mFrameTexture[0] = 0;
    self->mFrameTexture[1] = 0;
    self->mFrameTexture[2] = 0;
    self->mFrameTexture[3] = 0;
    self->mPalette = 0;
    self->mContentsTexture = 0;
    self->unk_0x170 = 0;
    fn_800A21B4(self);
    return self;
}
#pragma cplusplus reset

s32 fn_800A2194(void) {
    return 0;
}

void fn_800A219C(void) {

}

s32 fn_800A21A0(void) {
    return 0;
}

void fn_800A21A8(void) {

}

void fn_800A21AC(void) {

}

void fn_800A21B0(void) {

}

#pragma cplusplus on
extern "C" void fn_800A21B4(J2DWindowEx* self) {
    self->mMinWidth = 1;
    self->mMinHeight = 1;
    if (self->mFrameMaterial[0] != NULL && self->mFrameMaterial[1] != NULL && self->mFrameMaterial[2] != NULL &&
        self->mFrameMaterial[3] != NULL) {
        if (self->mFrameMaterial[0]->getTevBlock() != NULL && self->mFrameMaterial[1]->getTevBlock() != NULL &&
            self->mFrameMaterial[2]->getTevBlock() != NULL && self->mFrameMaterial[3]->getTevBlock() != NULL) {
            if (self->mFrameMaterial[0]->getTevBlock()->getTexture(0) != NULL &&
                self->mFrameMaterial[1]->getTevBlock()->getTexture(0) != NULL &&
                self->mFrameMaterial[2]->getTevBlock()->getTexture(0) != NULL &&
                self->mFrameMaterial[3]->getTevBlock()->getTexture(0) != NULL) {
                self->mMinWidth = ((JUTTexture*)self->mFrameMaterial[0]->getTevBlock()->getTexture(0))->getWidth() +
                                  ((JUTTexture*)self->mFrameMaterial[1]->getTevBlock()->getTexture(0))->getWidth();
                self->mMinHeight = ((JUTTexture*)self->mFrameMaterial[0]->getTevBlock()->getTexture(0))->getHeight() +
                                   ((JUTTexture*)self->mFrameMaterial[2]->getTevBlock()->getTexture(0))->getHeight();
            }
        }
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" J2DWindowEx* fn_800A2378(J2DWindowEx* self, s16 flag) {
    if (self != NULL) {
        *(void***)self = lbl_80499A18;
        for (u8 i = 0; i < 4; i++) {
            if (self->unk_0x170 & (1 << i)) {
                delete self->mFrameMaterial[i];
            }
        }
        if (self->unk_0x170 & 0x10) {
            delete self->mContentsMaterial;
        }
        fn_800A0420(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800A2470(J2DWindowEx* self, f32 x, f32 y, Mtx* mtx) {
    Mtx drawMtx;
    TBox2 box(self->mBounds);

    box.addPos(x, y);
    fn_800468F8(*mtx, self->mGlobalMtx, drawMtx);
    fn_8005FDF4(drawMtx, 0);
    fn_800A2510(self, box, self->mContentsBounds);
    fn_8009614C(self, self->mContentsBounds);
}

#pragma cplusplus on
extern "C" void fn_800A2C00(J2DWindowEx* self, const TBox2& box) {
    if (!box.isValid()) {
        return;
    }
    if (self->mContentsMaterial == 0) {
        return;
    }
    if (self->mContentsMaterial->mVisible) {
        fn_800AF174(self->mContentsMaterial);
        fn_8005AD7C();
        fn_8005A464(9, 1);  /* GX_VA_POS, GX_DIRECT */
        fn_8005A464(11, 1); /* GX_VA_CLR0, GX_DIRECT */

        JUTColor color0(self->mContentsColor[0].toUInt32());
        JUTColor color2(self->mContentsColor[2].toUInt32());
        JUTColor color1(self->mContentsColor[1].toUInt32());
        JUTColor color3(self->mContentsColor[3].toUInt32());
        if (self->mContentsMaterial->getColorBlock()->getMatSrc(1) == 1) {
            if (self->mContentsMaterial->getMaterialAlphaCalc() == 1) {
                color0.a = color0.a * self->mColorAlpha / 0xFF;
                color2.a = color2.a * self->mColorAlpha / 0xFF;
                color1.a = color1.a * self->mColorAlpha / 0xFF;
                color3.a = color3.a * self->mColorAlpha / 0xFF;
            }
        } else if (self->mInfluencedAlpha) {
            fn_8005D2D8(2, JUTColor(self->mColorAlpha)); /* GX_ALPHA0 */
        }

        f32 s0, t0, s1, t1;
        bool hasTexture = false;
        if (self->mContentsMaterial->getTevBlock() != 0 &&
            self->mContentsMaterial->getTevBlock()->getTexture(0) != 0) {
            hasTexture = true;
            fn_8005A464(13, 1); /* GX_VA_TEX0, GX_DIRECT */
            f32 width = ((JUTTexture*)self->mContentsMaterial->getTevBlock()->getTexture(0))->getWidth();
            f32 height = ((JUTTexture*)self->mContentsMaterial->getTevBlock()->getTexture(0))->getHeight();
            s0 = -(box.getWidth() / width - 1.0f) / 2.0f;
            t0 = -(box.getHeight() / height - 1.0f) / 2.0f;
            s1 = s0 + box.getWidth() / width;
            t1 = t0 + box.getHeight() / height;
        }

        fn_8005ADB4(0, 9, 1, 4, 0);  /* GX_VA_POS, GX_POS_XYZ, GX_F32 */
        fn_8005ADB4(0, 13, 1, 4, 0); /* GX_VA_TEX0, GX_TEX_ST, GX_F32 */
        fn_8005C24C(0x80, 0, 4);     /* GX_QUADS */
        GXPosition3f32(box.i.x, box.i.y, 0.0f);
        GXColor1u32(color0);
        if (hasTexture) {
            GXTexCoord2f32(s0, t0);
        }
        GXPosition3f32(box.f.x, box.i.y, 0.0f);
        GXColor1u32(color1);
        if (hasTexture) {
            GXTexCoord2f32(s1, t0);
        }
        GXPosition3f32(box.f.x, box.f.y, 0.0f);
        GXColor1u32(color3);
        if (hasTexture) {
            GXTexCoord2f32(s1, t1);
        }
        GXPosition3f32(box.i.x, box.f.y, 0.0f);
        GXColor1u32(color2);
        if (hasTexture) {
            GXTexCoord2f32(s0, t1);
        }
        fn_8005ADB4(0, 13, 1, 2, 15); /* GX_VA_TEX0, GX_TEX_ST, GX_U16 */
        fn_8005ADB4(0, 9, 1, 3, 0);   /* GX_VA_POS, GX_POS_XYZ, GX_S16 */
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800A302C(J2DWindowEx* self, f32 x, f32 y, f32 width, f32 height, u16 s1, u16 t1, u16 s0, u16 t0,
                            J2DMaterial* material, bool load) {
    if (material != 0 && material->mVisible) {
        f32 x1 = x + width;
        f32 y1 = y + height;
        f32 z = 0.0f;

        if (load) {
            fn_800AF174(material);
        }

        JUTColor color(0xFFFFFFFF);
        J2DPane* parent = fn_80096668(self);
        if (material->getColorBlock()->getMatSrc(1) == 1) {
            if (material->getMaterialAlphaCalc() == 1) {
                u8 alpha = 0xFF;
                if (material->getColorBlock() != 0) {
                    alpha = material->getColorBlock()->getMatColor(0)->a;
                }
                if (parent != 0 && self->mInfluencedAlpha) {
                    alpha = (alpha * parent->mColorAlpha) / 0xFF;
                }
                u32 rgba = 0xFFFFFF00;
                rgba |= alpha;
                color = JUTColor(rgba);
            }
        } else if (parent != 0 && self->mInfluencedAlpha && load) {
            u8 alpha = material->getColorBlock()->getMatColor(0)->a;
            alpha = (alpha * parent->mColorAlpha) / 0xFF;
            fn_8005D2D8(2, JUTColor(alpha)); /* GX_ALPHA0 */
        }

        fn_8005ADB4(0, 9, 1, 4, 0); /* GX_VA_POS, GX_POS_XYZ, GX_F32 */
        fn_8005C24C(0x80, 0, 4);    /* GX_QUADS */
        GXPosition3f32(x, y, z);
        GXColor1u32(color);
        GXTexCoord2u16(s0, t0);
        GXPosition3f32(x1, y, z);
        GXColor1u32(color);
        GXTexCoord2u16(s1, t0);
        GXPosition3f32(x1, y1, z);
        GXColor1u32(color);
        GXTexCoord2u16(s1, t1);
        GXPosition3f32(x, y1, z);
        GXColor1u32(color);
        GXTexCoord2u16(s0, t1);
        fn_8005ADB4(0, 9, 1, 3, 0); /* GX_VA_POS, GX_POS_XYZ, GX_S16 */
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800A3290(J2DWindowEx* self, const TBox2& box) {
    JUTTexture* textures[4];
    bool missing = false;
    for (s32 i = 0; i < 4; i++) {
        if (self->mFrameMaterial[i] == 0) {
            return;
        }
        if (self->mFrameMaterial[i]->getTevBlock() == 0) {
            return;
        }
        textures[i] = (JUTTexture*)self->mFrameMaterial[i]->getTevBlock()->getTexture(0);
        if (textures[i] == 0) {
            missing = true;
        }
    }

    TBox2 contentsBox;
    if (!missing) {
        contentsBox.set(textures[0]->getWidth(), textures[0]->getHeight(), box.getWidth() - textures[1]->getWidth(),
                        box.getHeight() - textures[2]->getHeight());
    } else {
        contentsBox.set(0.0f, 0.0f, box.getWidth(), box.getHeight());
    }
    self->draw_private(box, contentsBox);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800A3424(J2DWindowEx* __restrict self, const TBox2& __restrict box, const TBox2& contentsBox) {
    Mtx mtx;

    self->rewriteAlpha();
    self->mColorAlpha = self->mAlpha;
    self->makeMatrix(box.i.x, box.i.y, 0.0f, 0.0f);
    fn_8005FDF4(self->mPositionMtx, 0);
    fn_8005FE94(0);
    fn_800A2510(self, TBox2(0.0f, 0.0f, box.getWidth(), box.getHeight()), contentsBox);
    for (int i = 0; i < 4; i++) {
        fn_8005EE30(i, 0, 1, 2, 3);
    }
    fn_8005E8B8(0);
    for (int i = 0; i < 16; i++) {
        fn_8005E8DC(i);
    }
    fn_80046898(mtx);
    fn_8005FDF4(mtx, 0);
}
#pragma cplusplus reset

extern "C" void fn_800A354C(J2DWindowEx* self, bool useBlackWhite) {
    for (int i = 0; i < 4; i++) {
        J3DTevStage* stage = self->mFrameMaterial[i]->getTevBlock()->getTevStage(0);
        JUTTexture* texture = (JUTTexture*)self->mFrameMaterial[i]->getTevBlock()->getTexture(0);
        bool isOpaqueIntensity = false;
        if (texture != NULL && (texture->getFormat() == 0 || texture->getFormat() == 1) &&
            texture->getTransparency() == 0) {
            isOpaqueIntensity = true;
        }

        if (!useBlackWhite) {
            fn_800A3670(self, stage, isOpaqueIntensity ? J2DWindowEx::STAGE_INTENSITY : J2DWindowEx::STAGE_TEXTURE);
        } else {
            fn_800A3670(self, stage,
                        isOpaqueIntensity ? J2DWindowEx::STAGE_BLACK_WHITE_INTENSITY
                                          : J2DWindowEx::STAGE_BLACK_WHITE_TEXTURE);
            fn_800A3670(self, self->mFrameMaterial[i]->getTevBlock()->getTevStage(1), J2DWindowEx::STAGE_MODULATE);
        }
    }
}

#pragma cplusplus on
extern "C" void fn_800A3670(J2DWindowEx* self, J3DTevStage* stage, J2DWindowEx::stage_enum type) {
    J2DTevStageArgs colorArgs[6] = {
        {15, 8, 10, 15}, {15, 8, 10, 15}, {15, 10, 0, 15}, {2, 4, 8, 15}, {2, 4, 8, 15}, {15, 15, 15, 10},
    };
    J2DTevStageArgs alphaArgs[6] = {
        {7, 4, 5, 7}, {5, 7, 7, 7}, {7, 5, 0, 7}, {1, 2, 4, 7}, {7, 7, 7, 2}, {7, 7, 7, 5},
    };
    J2DTevStageOp ops[6] = {
        {0, 0, 0, 1, 0}, {0, 0, 0, 1, 0}, {0, 0, 0, 1, 0}, {0, 0, 0, 1, 0}, {0, 0, 0, 1, 0}, {0, 0, 0, 1, 0},
    };

    J2DTevStage_setTevColorAB(stage, colorArgs[type].a, colorArgs[type].b);
    J2DTevStage_setTevColorCD(stage, colorArgs[type].c, colorArgs[type].d);
    J2DTevStage_setTevColorOp(stage, ops[type].op, ops[type].bias, ops[type].scale, ops[type].clamp, ops[type].reg);
    J2DTevStage_setTevAlphaABCD(stage, alphaArgs[type].a, alphaArgs[type].b, alphaArgs[type].c, alphaArgs[type].d);
    J2DTevStage_setTevAlphaOp(stage, ops[type].op, ops[type].bias, ops[type].scale, ops[type].clamp, ops[type].reg);
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
extern "C" bool fn_800A392C(J2DWindowEx* self, JUTColor black) {
    JUTColor oldBlack;
    JUTColor white;

    if (!fn_800A3D2C(self, &oldBlack, &white)) {
        return false;
    }
    return self->setBlackWhite(black, white);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" bool fn_800A3EC0(const J2DWindowEx* self, JUTColor black, JUTColor white); /* J2DWindowEx::isSetBlackWhite */

/* J2DWindowEx::setTevOrder */
static inline void J2DWindowEx_setTevOrder(J2DWindowEx* self, bool twoStages) {
    /* high byte: texture coordinate and map, low byte: color channel */
    u16 tevOrder[2];

    if (!twoStages) {
        tevOrder[0] = 0x0004;
        tevOrder[1] = 0xFFFF;
    } else {
        tevOrder[0] = 0x00FF;
        tevOrder[1] = 0xFF04;
    }
    for (u8 i = 0; i < 2; i++) {
        s32 orderInfo = tevOrder[i];
        u8 texID = orderInfo >> 8;
        J2DTevOrder order;
        order.mTexCoordID = texID;
        order.mTexMapID = texID;
        order.mColorChannelID = orderInfo;
        for (int j = 0; j < 4; j++) {
            if (self->mFrameMaterial[j]->getTevBlock()->getMaxStage() > i) {
                self->mFrameMaterial[j]->getTevBlock()->setTevOrder(i, order);
            }
        }
    }
}

extern "C" bool fn_800A39B4(J2DWindowEx* self, JUTColor white) {
    JUTColor black;
    JUTColor oldWhite;

    if (!fn_800A3D2C(self, &black, &oldWhite)) {
        return false;
    }
    return self->setBlackWhite(black, white);
}

#pragma cplusplus on
extern "C" bool fn_800A3A3C(J2DWindowEx* self, JUTColor black, JUTColor white) {
    if (self->mFrameMaterial[0] == NULL) {
        return false;
    }
    if (self->mFrameMaterial[0]->getTevBlock() == NULL) {
        return false;
    }
    if (self->mFrameMaterial[1] == NULL) {
        return false;
    }
    if (self->mFrameMaterial[1]->getTevBlock() == NULL) {
        return false;
    }
    if (self->mFrameMaterial[2] == NULL) {
        return false;
    }
    if (self->mFrameMaterial[2]->getTevBlock() == NULL) {
        return false;
    }
    if (self->mFrameMaterial[3] == NULL) {
        return false;
    }
    if (self->mFrameMaterial[3]->getTevBlock() == NULL) {
        return false;
    }
    if (!fn_800A3EC0(self, black, white)) {
        return false;
    }

    bool hasBlackWhite = false;
    if (black.toUInt32() != 0 || white.toUInt32() != 0xFFFFFFFF) {
        hasBlackWhite = true;
    }
    u8 stageNum = hasBlackWhite ? 2 : 1;
    for (int i = 0; i < 4; i++) {
        self->mFrameMaterial[i]->getTevBlock()->setTevStageNum(stageNum);
    }
    J2DWindowEx_setTevOrder(self, hasBlackWhite);
    fn_800A354C(self, hasBlackWhite);

    if (hasBlackWhite) {
        u8 blackR = black.r;
        u8 blackG = black.g;
        u8 blackB = black.b;
        u8 blackA = black.a;
        u8 whiteR = white.r;
        u8 whiteG = white.g;
        u8 whiteB = white.b;
        u8 whiteA = white.a;

        for (int i = 0; i < 4; i++) {
            self->mFrameMaterial[i]->getTevBlock()->setTevColor(0, J2DGXColorS10(blackR, blackG, blackB, blackA));
            self->mFrameMaterial[i]->getTevBlock()->setTevColor(1, J2DGXColorS10(whiteR, whiteG, whiteB, whiteA));
        }
    }
    return true;
}
#pragma cplusplus reset

#pragma cplusplus reset

void fn_800A3D28(void) {

}

#pragma cplusplus on
#pragma auto_inline off
extern "C" bool fn_800A3D2C(const J2DWindowEx* self, JUTColor* black, JUTColor* white) {
    if (self->mFrameMaterial[0] == NULL) {
        return false;
    }
    if (self->mFrameMaterial[0]->getTevBlock() == NULL) {
        return false;
    }

    bool isBlackWhite = self->mFrameMaterial[0]->getTevBlock()->getTevStageNum() != 1;

    *black = JUTColor(0);
    *white = JUTColor(0xFFFFFFFF);
    if (isBlackWhite) {
        J2DGXColorS10 color0 = *self->mFrameMaterial[0]->getTevBlock()->getTevColor(0);
        J2DGXColorS10 color1 = *self->mFrameMaterial[0]->getTevBlock()->getTevColor(1);

        *black = JUTColor(color0.r, color0.g, color0.b, color0.a);
        *white = JUTColor(color1.r, color1.g, color1.b, color1.a);
    }
    return true;
}
#pragma auto_inline reset
#pragma cplusplus reset

#pragma cplusplus on
extern "C" bool fn_800A3EC0(const J2DWindowEx* self, JUTColor black, JUTColor white) {
    if (*(u32*)&black == 0 && *(u32*)&white == 0xFFFFFFFF) {
        return true;
    }
    for (int i = 0; i < 4; i++) {
        if (self->mFrameMaterial[i]->mTevBlock->getMaxStage() == 1) {
            return false;
        }
    }
    return true;
}

extern "C" JUTColor fn_800A3F58(const J2DWindowEx* self) {
    JUTColor black;
    JUTColor white;

    if (!fn_800A3D2C(self, &black, &white)) {
        return JUTColor(0);
    }
    return black;
}

extern "C" JUTColor fn_800A3FB8(const J2DWindowEx* self) {
    JUTColor black;
    JUTColor white;

    if (!fn_800A3D2C(self, &black, &white)) {
        return JUTColor(0xFFFFFFFF);
    }
    return white;
}

extern "C" void fn_800A4018(J2DWindowEx* self, u8 alpha) {
    self->mAlpha = alpha;
    for (u32 i = 0; i < 4; i++) {
        J2DMaterial* material = self->mFrameMaterial[i];
        if (material != NULL && material->getColorBlock() != NULL) {
            material->getColorBlock()->getMatColor(0)->a = alpha;
        }
    }
    if (self->mContentsMaterial != NULL && self->mContentsMaterial->getColorBlock() != NULL) {
        self->mContentsMaterial->getColorBlock()->getMatColor(0)->a = alpha;
    }
}

#pragma cplusplus on
extern "C" void fn_800A409C(J2DWindowEx* self, s32 cullMode) {
    self->mCullMode = cullMode;
    for (int i = 0; i < 4; i++) {
        if (self->mFrameMaterial[i] != NULL) {
            self->mFrameMaterial[i]->getColorBlock()->setCullMode(cullMode);
        }
    }
    if (self->mContentsMaterial != NULL) {
        self->mContentsMaterial->getColorBlock()->setCullMode(cullMode);
    }
    fn_80096578(self, cullMode);
}

#pragma cplusplus on
extern "C" void fn_800A4114(J2DWindowEx* self) {
    if (self->mContentsMaterial != NULL) {
        self->mAlpha = self->mContentsMaterial->getColorBlock()->getMatColor(0)->a;
    }
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void* fn_800A412C(J2DWindowEx* self, u8 frame, u8 index) {
    J2DMaterial* material = self->getFrameMaterial(frame);

    if (material != NULL && material->mTevBlock != NULL) {
        return material->mTevBlock->getTexture(index);
    }
    return NULL;
}

#pragma cplusplus on
extern "C" J2DMaterial* fn_800A4194(J2DWindowEx* self, u8 frame) {
    if (frame >= 4) {
        return 0;
    }
    return self->mFrameMaterial[frame];
}

#pragma cplusplus on
extern "C" void* fn_800A41B8(J2DWindowEx* self, u8 index) {
    J2DMaterial* material = self->getContentsMaterial();

    if (material != NULL && material->mTevBlock != NULL) {
        return material->mTevBlock->getTexture(index);
    }
    return NULL;
}

#pragma cplusplus on
extern "C" J2DMaterial* fn_800A4220(J2DWindowEx* self) {
    return self->mContentsMaterial;
}

#pragma cplusplus on
extern "C" bool fn_800A4228(J2DWindowEx* self, const ResTIMG* img) {
    for (u8 i = 0; i < 4; i++) {
        if (self->mFrameMaterial[i] != NULL && self->mFrameMaterial[i]->mTevBlock != NULL) {
            for (u32 j = 0; j < 8; j++) {
                JUTTexture* texture = (JUTTexture*)self->mFrameMaterial[i]->mTevBlock->getTexture(j);
                if (texture != NULL && texture->mTexInfo == img) {
                    return true;
                }
            }
        }
    }
    if (self->mContentsMaterial != NULL && self->mContentsMaterial->mTevBlock != NULL) {
        for (u32 i = 0; i < 8; i++) {
            JUTTexture* texture = (JUTTexture*)self->mContentsMaterial->mTevBlock->getTexture(i);
            if (texture != NULL && texture->mTexInfo == img) {
                return true;
            }
        }
    }
    return fn_80096328(self, img);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800A4340(J2DWindowEx* self, J2DAnmColor* anm) {
    for (u8 i = 0; i < 4; i++) {
        if (fn_800A4580(self, i)) {
            fn_800AF5F4(self->mFrameMaterial[i], anm);
        }
    }
    if (self->mContentsMaterial != NULL) {
        fn_800AF5F4(self->mContentsMaterial, anm);
    }
}

/* J2DWindowEx::setAnimation(J2DAnmTextureSRTKey*) */
extern "C" void fn_800A43D0(J2DWindowEx* self, J2DAnmTextureSRTKey* anm) {
    for (u8 i = 0; i < 4; i++) {
        if (fn_800A4580(self, i)) {
            fn_800AF738(self->mFrameMaterial[i], anm);
        }
    }
    if (self->mContentsMaterial != NULL) {
        fn_800AF738(self->mContentsMaterial, anm);
    }
}

/* J2DWindowEx::setAnimation(J2DAnmTexPattern*) */
extern "C" void fn_800A4460(J2DWindowEx* self, J2DAnmTexPattern* anm) {
    for (u8 i = 0; i < 4; i++) {
        if (fn_800A4580(self, i)) {
            fn_800AF8DC(self->mFrameMaterial[i], anm);
        }
    }
    if (self->mContentsMaterial != NULL) {
        fn_800AF8DC(self->mContentsMaterial, anm);
    }
}

/* J2DWindowEx::setAnimation(J2DAnmTevRegKey*) */
extern "C" void fn_800A44F0(J2DWindowEx* self, J2DAnmTevRegKey* anm) {
    for (u8 i = 0; i < 4; i++) {
        if (fn_800A4580(self, i)) {
            fn_800AFA70(self->mFrameMaterial[i], anm);
        }
    }
    if (self->mContentsMaterial != NULL) {
        fn_800AFA70(self->mContentsMaterial, anm);
    }
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
extern "C" bool fn_800A4580(const J2DWindowEx* self, u8 index) {
    for (u8 i = 0; i < index; i++) {
        if (self->mFrameMaterial[i] == self->mFrameMaterial[index]) {
            return false;
        }
    }
    return self->mFrameMaterial[index] != NULL;
}

#pragma cplusplus on
/* J2DAnmVisibilityFull::getVisibility */
extern "C" void fn_800B95C0(const J2DAnmVisibilityFull* self, u16 index, u8* visible);
/* J2DPane::animationPane */
extern "C" const J2DAnmTransform* fn_80096E40(J2DPane* self, const J2DAnmTransform* transform);

extern "C" void fn_800A45DC(J2DWindowEx* self, void* arg1) {
    self->unk_0x174 = arg1;
}

#pragma cplusplus on
extern "C" void fn_800A45E4(J2DWindowEx* self, const J3DAnmVtxColorKey* anm) {
    self->mAnmVtxColor = anm;
    self->mAnmVtxColorFlag = 0;
    if (anm != 0) {
        u32 tableNum = J3DAnmVtxColorKey_getAnmTableNum(anm, 0);
        for (u8 i = 0; i < 4; i++) {
            if (self->mVtxColorIndex[i] != 0xFFFF) {
                for (u16 j = 0; j < tableNum; j++) {
                    J3DAnmVtxColorIndexData* data = &anm->mVtxColorIndexData[0][j];
                    u16* indices = &anm->mVtxColorIndexPointer[0][data->mOffset];
                    for (u16 k = 0; k < data->mNum; k++) {
                        if (self->mVtxColorIndex[i] == indices[k]) {
                            self->mAnmVtxColor = anm;
                            self->mAnmVtxColorFlag |= 1 << i;
                            goto next;
                        }
                    }
                }
            }
        next:;
        }
    }
    if (self->mAnmVtxColorFlag == 0) {
        self->mAnmVtxColor = 0;
    }
}

#pragma cplusplus on
extern "C" const J2DAnmTransform* fn_800A46C4(J2DWindowEx* self, const J2DAnmTransform* transform) {
    if (self->unk_0x174 != 0 && self->mAnmVisibilityIndex != 0xFFFF) {
        u8 visible;
        fn_800B95C0((const J2DAnmVisibilityFull*)self->unk_0x174, self->mAnmVisibilityIndex, &visible);
        if (visible) {
            self->unk_0xB0 = true;
        } else {
            self->unk_0xB0 = false;
        }
    }
    JUTColor* colors[4] = {
        &self->mContentsColor[0],
        &self->mContentsColor[1],
        &self->mContentsColor[2],
        &self->mContentsColor[3],
    };
    if (self->getAnmVtxColor() != 0) {
        u32 tableNum = self->getAnmVtxColor()->getAnmTableNum(0);
        for (u8 i = 0; i < 4; i++) {
            if (self->mAnmVtxColorFlag & (1 << i)) {
                for (u16 j = 0; j < tableNum; j++) {
                    J3DAnmVtxColorIndexData* data = &self->getAnmVtxColor()->mVtxColorIndexData[0][j];
                    u16* indices = &self->getAnmVtxColor()->mVtxColorIndexPointer[0][data->mOffset];
                    for (u16 k = 0; k < data->mNum; k++) {
                        if (self->mVtxColorIndex[i] == indices[k]) {
                            self->getAnmVtxColor()->getColor(0, j, colors[i]);
                            goto next;
                        }
                    }
                }
            }
        next:;
        }
    }
    return fn_80096E40(self, transform);
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

void fn_800A4870(void) {

}

#pragma cplusplus on
extern "C" void fn_800A4874(const J2DWindowEx* __restrict self, J2DWindowExMaterial* __restrict material) {
    material->mFrameMaterial[0] = self->mFrameMaterial[0];
    material->mFrameMaterial[1] = self->mFrameMaterial[1];
    material->mFrameMaterial[2] = self->mFrameMaterial[2];
    material->mFrameMaterial[3] = self->mFrameMaterial[3];
    material->mContentsMaterial = self->mContentsMaterial;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800A48A0(J2DDrawPane* self, f32 x, f32 y, f32 width, f32 height) {
    self->draw(TBox2(TVec2(x, y), x + width, y + height));
}

extern "C" void fn_800A48F8(J2DPane* self, u8 cullBack) {
    GXCullMode mode = GX_CULL_NONE;
    if (cullBack) {
        mode = GX_CULL_BACK;
    }
    self->setCullBack(mode);
}

/* J2DWindowEx::isUsed(const ResFONT*) */
extern "C" bool fn_800A4934(J2DWindowEx* self, const ResFONT* font) {
    return fn_800963B0(self, font);
}

/* J2DWindowEx::setAnimation(J2DAnmTransform*) */
extern "C" void fn_800A4954(J2DWindowEx* self, J2DAnmTransform* anm) {
    fn_80096B7C(self, anm);
}

/* J2DWindowEx::setAnimation(J2DAnmBase*) */
extern "C" void fn_800A4974(J2DWindowEx* self, J2DAnmBase* anm) {
    fn_80096A94(self, anm);
}
#pragma cplusplus reset

extern u8 lbl_80499B34[];
HandlerTable* fn_800A5130(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_80499B34;
        if (self != NULL) {
            self->vtable = lbl_80499B5C;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

/* destructor, with those of the name table and the base class inlined */
J3DAnmColor* fn_800A518C(J3DAnmColor* self, s16 flag) {
    if (self != NULL) {
        self->vtable = lbl_8049A338;
        if (&self->mUpdateMaterialName != NULL) {
            self->mUpdateMaterialName.vtable = lbl_804994B0;
        }
        if (self != NULL) {
            self->vtable = lbl_80499B5C;
        }
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern u8 lbl_80499B48[];
HandlerTable* fn_800A5200(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_80499B48;
        if (self != NULL) {
            self->vtable = lbl_80499B5C;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void* fn_800A525C(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_80499B5C;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

/* constructor, with the base class's inlined */
J3DAnmKeyLoader* fn_800A52A4(J3DAnmKeyLoader* self) {
    self->vtable = lbl_80499B10;
    self->vtable = lbl_80499AFC;
    return self;
}

void* fn_800A52C0(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_80499B10;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

HandlerTable* fn_800A5308(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_80499AFC;
        if (self != NULL) {
            self->vtable = lbl_80499B10;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void* fn_800A5364(J3DAnmKeyLoader* self, const JUTDataFileHeader* file) {
    u32 blockNum = file->mBlockNum;
    const JUTDataBlockHeader* block = &file->mFirstBlock;
    u32 i;

    for (i = 0; i < blockNum; i++) {
        switch (block->mType) {
            case 'ANK1':
                fn_800A55BC(self, (const J3DAnmTransformKeyData*)block);
                break;
            case 'PAK1':
                fn_800A5894(self, (const J3DAnmColorKeyData*)block);
                break;
            case 'TTK1':
                fn_800A5680(self, (const J3DAnmTransformKeyData*)block);
                break;
            case 'VCK1':
                fn_800A59A8(self, (const J3DAnmVtxColorKeyData*)block);
                break;
            case 'TRK1':
                fn_800A6018(self, (const J3DAnmTransformKeyData*)block);
                break;
        }
        block = (const JUTDataBlockHeader*)((const u8*)block + block->mSize);
    }
    return self->mAnm;
}

void fn_800A5468(J3DAnmKeyLoader* self, J3DAnmTransformKey* anm, const JUTDataFileHeader* file) {
    const JUTDataBlockHeader* block = &file->mFirstBlock;
    u32 i;
    u32 blockNum = file->mBlockNum;

    for (i = 0; i < blockNum; i++) {
        switch (block->mType) {
            case 'ANK1':
                if (anm->unk_0x0C == 0) {
                    fn_800A55E4(self, anm, (const J3DAnmTransformKeyData*)block);
                }
                break;
            case 'PAK1':
                if (anm->unk_0x0C == 1) {
                    fn_800A58BC(self, (J3DAnmColorKey*)anm, (const J3DAnmColorKeyData*)block);
                }
                break;
            case 'TTK1':
                if (anm->unk_0x0C == 4) {
                    fn_800A56A8(self, (J3DAnmTextureSRTKey*)anm, (const J3DAnmTextureSRTKeyData*)block);
                }
                break;
            case 'TRK1':
                if (anm->unk_0x0C == 5) {
                    fn_800A6040(self, (J3DAnmTevRegKey*)anm, (const J3DAnmTevRegKeyData*)block);
                }
                break;
            case 'VCK1':
                if (anm->unk_0x0C == 7) {
                    fn_800A59D0(self, (J3DAnmVtxColorKey*)anm, (const J3DAnmVtxColorKeyData*)block);
                }
                break;
        }
        block = (const JUTDataBlockHeader*)((const u8*)block + block->mSize);
    }
}

void fn_800A55BC(J3DAnmKeyLoader* self, const J3DAnmTransformKeyData* data) {
    fn_800A55E4(self, self->mAnm, data);
}

void fn_800A55E4(J3DAnmKeyLoader* self, J3DAnmTransformKey* anm, const J3DAnmTransformKeyData* data) {
    anm->mTrackNum = data->mTrackNum;
    anm->mFrameMax = data->mFrameMax;
    anm->mAttribute = data->mAttribute;
    anm->mDecShift = data->mDecShift;
    anm->mFrame = 0.0f;
    anm->mAnmTable = fn_800A6544(data, data->mTableOffset);
    anm->mScaleData = fn_800A652C(data, data->mScaleOffset);
    anm->mRotData = fn_800A6514(data, data->mRotOffset);
    anm->mTransData = fn_800A652C(data, data->mTransOffset);
}

void fn_800A5680(J3DAnmKeyLoader* self, const J3DAnmTransformKeyData* data) {
    fn_800A56A8(self, (J3DAnmTextureSRTKey*)self->mAnm, (const J3DAnmTextureSRTKeyData*)data);
}

void fn_800A56A8(J3DAnmKeyLoader* self, J3DAnmTextureSRTKey* __restrict anm, const J3DAnmTextureSRTKeyData* __restrict data) {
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
            anm->mTexMtxCalcType = 0;
            break;
        case 1:
            anm->mTexMtxCalcType = 1;
            break;
        default:
            anm->mTexMtxCalcType = 0;
            break;
    }
}

void fn_800A58BC(J3DAnmKeyLoader* self, J3DAnmColorKey* anm, const J3DAnmColorKeyData* data);
void fn_800A59D0(J3DAnmKeyLoader* self, J3DAnmVtxColorKey* __restrict anm, const J3DAnmVtxColorKeyData* __restrict data);
void fn_800A5DC4(J3DAnmKeyLoader* self, J3DAnmTransformFull* __restrict anm, const J3DAnmTransformFullData* __restrict data);
void fn_800A5E80(J3DAnmKeyLoader* self, J3DAnmColorFull* __restrict anm, const J3DAnmColorFullData* __restrict data);
void fn_800A5894(J3DAnmKeyLoader* self, const J3DAnmColorKeyData* data) {
    fn_800A58BC(self, (J3DAnmColorKey*)self->mAnm, data);
}

void fn_800A58BC(J3DAnmKeyLoader* self, J3DAnmColorKey* anm, const J3DAnmColorKeyData* data) {
    anm->mFrameMax = data->mFrameMax;
    anm->mAttribute = data->mAttribute;
    anm->mFrame = 0.0f;
    anm->mUpdateMaterialNum = data->mUpdateMaterialNum;
    anm->unk_0x10 = data->unk_0x10;
    anm->unk_0x12 = data->unk_0x12;
    anm->unk_0x14 = data->unk_0x14;
    anm->unk_0x16 = data->unk_0x16;
    anm->mAnmTable = fn_800A649C(data, data->mTableOffset);
    anm->mColorR = fn_800A6514(data, data->mROffset);
    anm->mColorG = fn_800A6514(data, data->mGOffset);
    anm->mColorB = fn_800A6514(data, data->mBOffset);
    anm->mColorA = fn_800A6514(data, data->mAOffset);
    anm->mUpdateMaterialID = fn_800A64FC(data, data->mUpdateMaterialIDOffset);
    fn_8008E9B8(anm->mUpdateMaterialName, fn_800A64E4(data, data->mNameTabOffset));
}

void fn_800A59A8(J3DAnmKeyLoader* self, const J3DAnmVtxColorKeyData* data) {
    fn_800A59D0(self, (J3DAnmVtxColorKey*)self->mAnm, data);
}

void fn_800A59D0(J3DAnmKeyLoader* self, J3DAnmVtxColorKey* __restrict anm, const J3DAnmVtxColorKeyData* __restrict data) {
    anm->mFrameMax = data->mFrameMax;
    anm->mAttribute = data->mAttribute;
    anm->mFrame = 0.0f;
    anm->mAnmTableNum[0] = data->mAnmTableNum[0];
    anm->mAnmTableNum[1] = data->mAnmTableNum[1];
    anm->mAnmTable[0] = fn_800A649C(data, data->mTableOffsets[0]);
    anm->mAnmTable[1] = fn_800A649C(data, data->mTableOffsets[1]);
    anm->mVtxColorIndexData[0] = fn_800A6484(data, data->mVtxColorIndexDataOffsets[0]);
    anm->mVtxColorIndexData[1] = fn_800A6484(data, data->mVtxColorIndexDataOffsets[1]);
    anm->mVtxColorIndexPointer[0] = fn_800A64FC(data, data->mVtxColorIndexPointerOffsets[0]);
    anm->mVtxColorIndexPointer[1] = fn_800A64FC(data, data->mVtxColorIndexPointerOffsets[1]);
    anm->mColorR = fn_800A6514(data, data->mROffset);
    anm->mColorG = fn_800A6514(data, data->mGOffset);
    anm->mColorB = fn_800A6514(data, data->mBOffset);
    anm->mColorA = fn_800A6514(data, data->mAOffset);
}

void fn_800A5D9C(J3DAnmKeyLoader* self, const J3DAnmTransformFullData* data);
void fn_800A5E58(J3DAnmKeyLoader* self, const J3DAnmColorFullData* data);
void fn_800A5F4C(J3DAnmKeyLoader* self, const J3DAnmTexPatternFullData* data);
void fn_800A61CC(J3DAnmKeyLoader* self, const J3DAnmVisibilityFullData* data);
void fn_800A6270(J3DAnmKeyLoader* self, const J3DAnmVtxColorFullData* data);
void fn_800A5F74(J3DAnmKeyLoader* self, J3DAnmTexPattern* __restrict anm, const J3DAnmTexPatternFullData* __restrict data);
void fn_800A61F4(J3DAnmKeyLoader* self, J3DAnmVisibilityFull* __restrict anm, const J3DAnmVisibilityFullData* __restrict data);
void fn_800A6298(J3DAnmKeyLoader* self, J3DAnmVtxColorFull* anm, const J3DAnmVtxColorFullData* data);
#pragma cplusplus on
extern "C" void* fn_800A5ACC(J3DAnmKeyLoader* self, const JUTDataFileHeader* file) {
    u32 blockNum = file->mBlockNum;
    const JUTDataBlockHeader* block = &file->mFirstBlock;
    u32 i;

    for (i = 0; i < blockNum; i++) {
        switch (block->mType) {
        case 'ANF1':
            fn_800A5D9C(self, (const J3DAnmTransformFullData*)block);
            break;
        case 'PAF1':
            fn_800A5E58(self, (const J3DAnmColorFullData*)block);
            break;
        case 'TPT1':
            fn_800A5F4C(self, (const J3DAnmTexPatternFullData*)block);
            break;
        case 'VAF1':
            fn_800A61CC(self, (const J3DAnmVisibilityFullData*)block);
            break;
        case 'VCF1':
            fn_800A6270(self, (const J3DAnmVtxColorFullData*)block);
            break;
        }
        block = (const JUTDataBlockHeader*)((const u8*)block + block->mSize);
    }
    return self->mAnm;
}

#pragma cplusplus on
extern "C" void fn_800A5BD0(J3DAnmKeyLoader* self, J2DAnmBase* anm, const JUTDataFileHeader* file) {
    const JUTDataBlockHeader* block = &file->mFirstBlock;
    u32 i;
    u32 blockNum = file->mBlockNum;

    for (i = 0; i < blockNum; i++) {
        switch (block->mType) {
        case 'ANF1':
            if (anm->getKind() == J2DAnmKind_Transform) {
                fn_800A5DC4(self, (J3DAnmTransformFull*)anm, (const J3DAnmTransformFullData*)block);
            }
            break;
        case 'PAF1':
            if (anm->getKind() == J2DAnmKind_Color) {
                fn_800A5E80(self, (J3DAnmColorFull*)anm, (const J3DAnmColorFullData*)block);
            }
            break;
        case 'TPT1':
            if (anm->getKind() == J2DAnmKind_TexPattern) {
                fn_800A5F74(self, (J3DAnmTexPattern*)anm, (const J3DAnmTexPatternFullData*)block);
            }
            break;
        case 'VAF1':
            if (anm->getKind() == J2DAnmKind_Visibility) {
                fn_800A61F4(self, (J3DAnmVisibilityFull*)anm, (const J3DAnmVisibilityFullData*)block);
            }
            break;
        case 'VCF1':
            if (anm->getKind() == J2DAnmKind_VtxColor) {
                fn_800A6298(self, (J3DAnmVtxColorFull*)anm, (const J3DAnmVtxColorFullData*)block);
            }
            break;
        }
        block = (const JUTDataBlockHeader*)((const u8*)block + block->mSize);
    }
}

#pragma cplusplus reset

#pragma cplusplus reset

/* constructor, with the base class's inlined */
J3DAnmKeyLoader* fn_800A5D24(J3DAnmKeyLoader* self) {
    self->vtable = lbl_80499B10;
    self->vtable = lbl_80499AE8;
    return self;
}

HandlerTable* fn_800A5D40(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_80499AE8;
        if (self != NULL) {
            self->vtable = lbl_80499B10;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_800A5D9C(J3DAnmKeyLoader* self, const J3DAnmTransformFullData* data) {
    fn_800A5DC4(self, (J3DAnmTransformFull*)self->mAnm, data);
}

void fn_800A5DC4(J3DAnmKeyLoader* self, J3DAnmTransformFull* __restrict anm, const J3DAnmTransformFullData* __restrict data) {
    anm->mTrackNum = data->mTrackNum;
    anm->mFrameMax = data->mFrameMax;
    anm->mAttribute = data->mAttribute;
    anm->mFrame = 0.0f;
    anm->mAnmTable = fn_800A646C(data, data->mTableOffset);
    anm->mScaleData = fn_800A652C(data, data->mScaleOffset);
    anm->mRotData = fn_800A6514(data, data->mRotOffset);
    anm->mTransData = fn_800A652C(data, data->mTransOffset);
}

void fn_800A5E58(J3DAnmKeyLoader* self, const J3DAnmColorFullData* data) {
    fn_800A5E80(self, (J3DAnmColorFull*)self->mAnm, data);
}

void fn_800A5E80(J3DAnmKeyLoader* self, J3DAnmColorFull* __restrict anm, const J3DAnmColorFullData* __restrict data) {
    anm->mFrameMax = data->mFrameMax;
    anm->mAttribute = data->mAttribute;
    anm->mFrame = 0.0f;
    anm->mUpdateMaterialNum = data->mUpdateMaterialNum;
    anm->mAnmTable = fn_800A6454(data, data->mTableOffset);
    anm->mColorR = fn_800A64CC(data, data->mROffset);
    anm->mColorG = fn_800A64CC(data, data->mGOffset);
    anm->mColorB = fn_800A64CC(data, data->mBOffset);
    anm->mColorA = fn_800A64CC(data, data->mAOffset);
    anm->mUpdateMaterialID = fn_800A64FC(data, data->mUpdateMaterialIDOffset);
    fn_8008E9B8(&anm->mUpdateMaterialName, fn_800A64E4(data, data->mNameTabOffset));
}

void fn_800A5F74(J3DAnmKeyLoader* self, J3DAnmTexPattern* __restrict anm, const J3DAnmTexPatternFullData* __restrict data);
void fn_800A5F4C(J3DAnmKeyLoader* self, const J3DAnmTexPatternFullData* data) {
    fn_800A5F74(self, (J3DAnmTexPattern*)self->mAnm, data);
}

void fn_800A5F74(J3DAnmKeyLoader* self, J3DAnmTexPattern* __restrict anm, const J3DAnmTexPatternFullData* __restrict data) {
    anm->mFrameMax = data->mFrameMax;
    anm->mAttribute = data->mAttribute;
    anm->mFrame = 0.0f;
    anm->unk_0x1A = data->unk_0x0C;
    anm->mUpdateMaterialNum = data->mUpdateMaterialNum;
    anm->mAnmTable = fn_800A643C(data, data->mTableOffset);
    anm->mTextureIndex = fn_800A64FC(data, data->mTextureIndexOffset);
    anm->mUpdateMaterialID = fn_800A64FC(data, data->mUpdateMaterialIDOffset);
    fn_8008E9B8(&anm->mUpdateMaterialName, fn_800A64E4(data, data->mNameTabOffset));
}

void fn_800A6018(J3DAnmKeyLoader* self, const J3DAnmTransformKeyData* data) {
    fn_800A6040(self, (J3DAnmTevRegKey*)self->mAnm, (const J3DAnmTevRegKeyData*)data);
}

void fn_800A6040(J3DAnmKeyLoader* self, J3DAnmTevRegKey* __restrict anm, const J3DAnmTevRegKeyData* __restrict data) {
    anm->mFrameMax = data->mFrameMax;
    anm->mAttribute = data->mAttribute;
    anm->mFrame = 0.0f;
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

void fn_800A61F4(J3DAnmKeyLoader* self, J3DAnmVisibilityFull* __restrict anm, const J3DAnmVisibilityFullData* __restrict data);
void fn_800A61CC(J3DAnmKeyLoader* self, const J3DAnmVisibilityFullData* data) {
    fn_800A61F4(self, (J3DAnmVisibilityFull*)self->mAnm, data);
}

#pragma cplusplus on
extern "C" void fn_800A61F4(J3DAnmKeyLoader* self, J3DAnmVisibilityFull* __restrict anm, const J3DAnmVisibilityFullData* __restrict data) {
    anm->mFrameMax = data->mFrameMax;
    anm->mAttribute = data->mAttribute;
    anm->mFrame = 0.0f;
    anm->unk_0x10 = data->unk_0x0C;
    anm->unk_0x12 = data->unk_0x0E;
    anm->mAnmTable = fn_800A63F4(data, data->mTableOffset);
    anm->mValues = fn_800A64CC(data, data->mValuesOffset);
}
#pragma cplusplus reset

void fn_800A6298(J3DAnmKeyLoader* self, J3DAnmVtxColorFull* anm, const J3DAnmVtxColorFullData* data);
void fn_800A6270(J3DAnmKeyLoader* self, const J3DAnmVtxColorFullData* data) {
    fn_800A6298(self, (J3DAnmVtxColorFull*)self->mAnm, data);
}

extern u8 lbl_80499B24[];
HandlerTable* fn_800A6394(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_80499B24;
        if (self != NULL) {
            self->vtable = lbl_80499B5C;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_800A63F0(void) {

}

void* fn_800A63F4(const void* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return (u8*)base + offset;
}

void* fn_800A640C(const void* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return (u8*)base + offset;
}

void* fn_800A6424(const void* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return (u8*)base + offset;
}

void* fn_800A643C(const void* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return (u8*)base + offset;
}

void* fn_800A6454(const void* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return (u8*)base + offset;
}

void* fn_800A646C(const void* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return (u8*)base + offset;
}

J3DAnmVtxColorIndexData* fn_800A6484(const void* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return (J3DAnmVtxColorIndexData*)((u8*)base + offset);
}

void* fn_800A649C(const void* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return (u8*)base + offset;
}

void* fn_800A64B4(const void* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return (u8*)base + offset;
}

void* fn_800A64CC(const void* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return (u8*)base + offset;
}

void* fn_800A64E4(const void* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return (u8*)base + offset;
}

u16* fn_800A64FC(const void* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return (u16*)((u8*)base + offset);
}

s16* fn_800A6514(const void* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return (s16*)((u8*)base + offset);
}

f32* fn_800A652C(const void* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return (f32*)((u8*)base + offset);
}

void* fn_800A6544(const void* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return (u8*)base + offset;
}

u32 fn_800A655C(void) {
    return 0xFFFF;
}

void fn_800A6568(void) {

}

s32 fn_800A656C(void) {
    return 0;
}

s32 fn_800A6574(void) {
    return 0;
}

s32 fn_800A657C(void) {
    return 0xFFFF;
}

s32 fn_800A6588(void) {
    return 0;
}

void fn_800A65E0(J2DDataManage* self);
/* J2DDataManage::~J2DDataManage */
J2DDataManage* fn_800A6590(J2DDataManage* self, s16 shouldDelete) {
    if (self != NULL) {
        fn_800A65E0(self);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_800A65E0(J2DDataManage* self) {
    J2DDataManageNode* node = self->mList;
    J2DDataManageNode* next;

    while (node != NULL) {
        next = node->mNext;
        if (node != NULL) {
            fn_800845A4(node->mName);
            dtor_80084580(node);
        }
        node = next;
    }
    self->mList = NULL;
}

J3DTevStage* fn_800A6650(J3DTevStage* self) {
    fn_800A66B8(self, &lbl_80463250);
    J3DTevStage_setTevSwapModeInfo(self, &lbl_8053BB10);
    return self;
}

#pragma cplusplus on
void fn_800A66B8(void *arg0, void *arg1) {
    u8 temp_r0;
    u8 temp_r6;
    u8 temp_r8;

    M2C_FIELD(arg0, s8 *, 2) = (s8) ((M2C_FIELD(arg1, u8 *, 1) * 0x10) | M2C_FIELD(arg1, u8 *, 2));
    temp_r6 = M2C_FIELD(arg1, u8 *, 5);
    M2C_FIELD(arg0, s8 *, 3) = (s8) (((M2C_FIELD(arg1, u8 *, 3) * 0x10) & 0xFF0) | M2C_FIELD(arg1, u8 *, 4));
    M2C_FIELD(arg0, u8 *, 1) = (u8) ((M2C_FIELD(arg0, u8 *, 1) & 0xFFFFFFFB) | ((temp_r6 * 4) & 0x3FC));
    if (temp_r6 <= 1U) {
        M2C_FIELD(arg0, u8 *, 1) = (u8) ((M2C_FIELD(arg0, u8 *, 1) & 0xFFFFFFCF) | ((M2C_FIELD(arg1, u8 *, 7) * 0x10) & 0xFF0));
        M2C_FIELD(arg0, u8 *, 1) = (u8) ((M2C_FIELD(arg0, u8 *, 1) & 0xFFFFFFFC) | M2C_FIELD(arg1, u8 *, 6));
    } else {
        M2C_FIELD(arg0, u8 *, 1) = (u8) ((M2C_FIELD(arg0, u8 *, 1) & ~0x30) | ((temp_r6 << 3) & 0x30));
        M2C_FIELD(arg0, u8 *, 1) = (u8) ((M2C_FIELD(arg0, u8 *, 1) & 0xFFFFFFFC) | 3);
    }
    temp_r8 = M2C_FIELD(arg1, u8 *, 0xC);
    temp_r0 = M2C_FIELD(arg1, u8 *, 0xE);
    M2C_FIELD(arg0, u8 *, 1) = (u8) ((M2C_FIELD(arg0, u8 *, 1) & 0xFFFFFFF7) | ((M2C_FIELD(arg1, u8 *, 8) * 8) & 0x7F8));
    M2C_FIELD(arg0, u8 *, 1) = (u8) (((M2C_FIELD(arg1, u8 *, 9) << 6) & 0x3FC0 & ~0x3F) | (M2C_FIELD(arg0, u8 *, 1) & 0x3F));
    M2C_FIELD(arg0, u8 *, 6) = (u8) (((M2C_FIELD(arg1, u8 *, 0xA) << 5) & ~0x1F) | (M2C_FIELD(arg0, u8 *, 6) & 0x1F));
    M2C_FIELD(arg0, u8 *, 6) = (u8) ((M2C_FIELD(arg0, u8 *, 6) & 0xFFFFFFE3) | ((M2C_FIELD(arg1, u8 *, 0xB) * 4) & 0x3FC));
    M2C_FIELD(arg0, u8 *, 6) = (u8) ((M2C_FIELD(arg0, u8 *, 6) & 0xFFFFFFFC) | ((temp_r8 >> 1U) & 0x7F));
    M2C_FIELD(arg0, u8 *, 7) = (u8) (((temp_r8 << 7) & 0x7F80 & ~0x7F) | (M2C_FIELD(arg0, u8 *, 7) & 0x7F));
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

