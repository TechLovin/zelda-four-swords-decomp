/* Functions from 0x800E2B40 to 0x800E64F8, found by decomp-toolkit. */
#include "common.h"

#pragma cplusplus on
typedef struct J3DModelHierarchy {
    u16 getValue() const { return mValue; }

    /* 0x0 */ u16 mType;
    /* 0x2 */ u16 mValue;
} J3DModelHierarchy;
#pragma cplusplus reset

typedef struct J3DDataBlock {
    /* 0x0 */ u32 mBlockType;
    /* 0x4 */ u32 mBlockSize;
} J3DDataBlock;

typedef struct J3DModelFileData {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ u32 mBlockNum;
    /* 0x10 */ u8 unk_0x10[0x10];
    /* 0x20 */ J3DDataBlock mBlocks[1];
} J3DModelFileData; /* blocks have variable sizes */

typedef struct J3DModelInfoBlock {
    /* 0x00 */ J3DDataBlock mHeader;
    /* 0x08 */ u16 mFlags;
    /* 0x0C */ u32 mPacketNum;
    /* 0x10 */ u32 mVtxNum;
    /* 0x14 */ u32 mHierarchyOffset;
} J3DModelInfoBlock;

typedef struct J3DMaterialDLBlock {
    /* 0x00 */ J3DDataBlock mHeader;
    /* 0x08 */ u16 mMaterialNum;
    /* 0x0C */ u8 unk_0x0C[0x14];
    /* 0x20 */ void* mpNameTable;
} J3DMaterialDLBlock;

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
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual u32 calcSizeMaterial(const struct J3DMaterialBlock* block, u32 flags);
    /* 0x40 */ virtual u32 calcSizeMaterialTable(const struct J3DMaterialBlock* block, u32 flags);

    /* 0x04 */ void* mpModelData;
    /* 0x08 */ void* mpMaterialTable;
    /* 0x0C */ void* mpShapeBlock;
    /* 0x10 */ void* mpMaterialBlock;
    /* 0x14 */ J3DModelHierarchy* mpModelHierarchy;
    /* 0x18 */ u8 unk_0x18;
    /* 0x1A */ u16 mEnvelopeSize;
} J3DModelLoader; /* the virtuals are known up to 0x40 */
#pragma cplusplus reset

typedef struct J3DEnvelopeBlock {
    /* 0x00 */ u8 unk_0x0[8];
    /* 0x08 */ u16 mWEvlpMtxNum;
} J3DEnvelopeBlock; /* only the start is known */

typedef struct J3DDrawBlock {
    /* 0x00 */ u8 unk_0x0[8];
    /* 0x08 */ u16 mMtxNum;
} J3DDrawBlock; /* only the start is known */

typedef struct J3DJointBlock {
    /* 0x00 */ u8 unk_0x0[8];
    /* 0x08 */ u16 mJointNum;
    /* 0x0C */ void* mpJointInitData;
    /* 0x10 */ void* mpIndexTable;
    /* 0x14 */ void* mpNameTable;
} J3DJointBlock;

#pragma cplusplus on
struct J3DMaterial;
#pragma cplusplus reset

typedef struct J3DJoint {
    /* 0x00 */ u8 unk_0x00[0x16];
    /* 0x16 */ u8 mKind;
    /* 0x17 */ u8 unk_0x17[0x41];
    /* 0x58 */ struct J3DMaterial* mMesh;
} J3DJoint; /* size = 0x5C */

static inline u8 J3DJoint_getMtxType(const J3DJoint* self) {
    return (self->mKind >> 4) & 0xF;
}

struct J3DNBTScaleInfo;

#pragma cplusplus on
struct J3DShape;

class J3DTexGenBlock {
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
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual void unkVirtual_0x50();
    /* 0x54 */ virtual void unkVirtual_0x54();
    /* 0x58 */ virtual void unkVirtual_0x58();
    /* 0x5C */ virtual struct J3DNBTScaleInfo* getNBTScale();
}; /* the names are inferred from J3D */
#pragma cplusplus reset

#pragma cplusplus on
typedef struct J3DMaterial {
    struct J3DShape* getShape() { return mShape; }
    struct J3DNBTScaleInfo* getNBTScale() { return mTexGenBlock->getNBTScale(); }

    /* 0x00 */ u8 unk_0x00[4];
    /* 0x04 */ struct J3DMaterial* mNext;
    /* 0x08 */ struct J3DShape* mShape;
    /* 0x0C */ struct J3DJoint* mJoint;
    /* 0x10 */ u8 unk_0x10[0x18];
    /* 0x28 */ struct J3DTexGenBlock* mTexGenBlock;
    /* 0x2C */ u8 unk_0x2C[0x20];
} J3DMaterial; /* size = 0x4C */
#pragma cplusplus reset

typedef struct J3DShapeBlock {
    /* 0x00 */ u8 unk_0x0[8];
    /* 0x08 */ u16 mShapeNum;
    /* 0x0C */ void* mpShapeInitData;
    /* 0x10 */ void* mpIndexTable;
    /* 0x14 */ void* mpNameTable;
} J3DShapeBlock;

typedef struct J3DMaterialBlock {
    /* 0x00 */ u8 unk_0x0[8];
    /* 0x08 */ u16 mMaterialNum;
    /* 0x0C */ void* mpMaterialInitData;
    /* 0x10 */ void* mpMaterialID;
    /* 0x14 */ void* mpNameTable;
} J3DMaterialBlock;

typedef struct J3DTextureBlock {
    /* 0x00 */ u8 unk_0x0[8];
    /* 0x08 */ u16 mTextureNum;
    /* 0x0C */ void* mpTextureRes;
    /* 0x10 */ void* mpNameTable;
} J3DTextureBlock;

typedef struct J3DShapeFactory {
    /* 0x00 */ void* unk_0x0[8];
} J3DShapeFactory; /* size = 0x20 */

typedef struct J3DMaterialFactory {
    /* 0x00 */ u16 mMaterialNum;
    /* 0x04 */ void* unk_0x4[0x21];
} J3DMaterialFactory; /* size = 0x88 */

typedef struct J3DShapeDraw {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u32 mDisplayListSize;
    /* 0x08 */ const u8* mpDisplayList;
} J3DShapeDraw; /* size = 0xC */

extern u8 lbl_8049BDF8[]; /* J3DShapeDraw vtable */

#pragma cplusplus on
class UnkClass_800E3920 {
public:
    /* 0x08 */ virtual void unkVirtual_0x08(void* arg1);
}; /* only the first virtual is known */
#pragma cplusplus reset

typedef struct UnkStruct_800E39DC {
    /* 0x00 */ void* unk_0x00;
    /* 0x04 */ void* unk_0x04;
    /* 0x08 */ void* unk_0x08;
    /* 0x0C */ void* unk_0x0C;
    /* 0x10 */ void* unk_0x10;
    /* 0x14 */ void* unk_0x14;
    /* 0x18 */ void* unk_0x18;
    /* 0x1C */ void* unk_0x1C;
    /* 0x20 */ void* unk_0x20;
    /* 0x24 */ void* unk_0x24;
    /* 0x28 */ void* unk_0x28;
    /* 0x2C */ s32 unk_0x2C;
    /* 0x30 */ void* unk_0x30;
    /* 0x34 */ void* unk_0x34;
} UnkStruct_800E39DC; /* size = 0x38 */

void fn_8005FC54(const void* list, u32 size); /* GXCallDisplayList */
typedef struct J3DGXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} J3DGXColor; /* size = 0x4 */

typedef struct J3DTexMtxInfo {
    /* 0x00 */ u8 mProjection;
    /* 0x01 */ u8 mInfo;
    /* 0x04 */ f32 mCenter[3];
    /* 0x10 */ f32 mScale[2];
    /* 0x18 */ s16 mRotation;
    /* 0x1C */ f32 mTranslation[2];
    /* 0x24 */ f32 mEffectMtx[4][4];
} J3DTexMtxInfo; /* size = 0x64 */

typedef struct J3DIndTexMtxInfo {
    /* 0x00 */ f32 mOffsetMtx[2][3];
    /* 0x18 */ s8 mScaleExp;
} J3DIndTexMtxInfo; /* size = 0x1C */

typedef struct J3DFogInfo {
    /* 0x00 */ u8 mType;
    /* 0x01 */ u8 mAdjEnable;
    /* 0x02 */ u16 mCenter;
    /* 0x04 */ f32 mStartZ;
    /* 0x08 */ f32 mEndZ;
    /* 0x0C */ f32 mNearZ;
    /* 0x10 */ f32 mFarZ;
    /* 0x14 */ J3DGXColor mColor;
    /* 0x18 */ u16 mFogAdjTable[10];
} J3DFogInfo; /* size = 0x2C */

typedef struct J3DNBTScaleInfo {
    /* 0x0 */ u8 mbHasScale;
    /* 0x4 */ f32 mScale[3];
} J3DNBTScaleInfo; /* size = 0x10 */

typedef f32 Mtx[3][4];
typedef f32 Mtx33[3][3];

typedef struct J3DDrawMtxData {
    /* 0x0 */ u16 mEntryNum;
    /* 0x2 */ u16 mDrawFullWgtMtxNum;
    /* 0x4 */ u8* mDrawMtxFlag;
    /* 0x8 */ u16* mDrawMtxIndex;
} J3DDrawMtxData; /* size = 0xC */

typedef struct Vec {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec;

struct J3DMtxBuffer;

#pragma cplusplus on
class J3DMtxCalc {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void init(const Vec& scale, const Mtx& mtx);
    /* 0x28 */ virtual void calc();
}; /* the names are inferred from J3D */
#pragma cplusplus reset

#pragma cplusplus on
typedef struct J3DJointTree {
    u32 getModelDataType() const { return mModelDataType; }
    u16 getDrawMtxNum() const { return mDrawMtxData.mEntryNum; }

    /* 0x00 */ void* vtable;
    /* 0x04 */ J3DModelHierarchy* mHierarchy;
    /* 0x08 */ u32 mFlags;
    /* 0x0C */ u32 mModelDataType;
    /* 0x10 */ J3DJoint* mRootNode;
    /* 0x14 */ struct J3DMtxCalc* mBasicMtxCalc;
    /* 0x18 */ J3DJoint** mJointNodePointer;
    /* 0x1C */ u16 mJointNum;
    /* 0x1E */ u16 mWEvlpMtxNum;
    /* 0x20 */ u8* mWEvlpMixMtxNum;
    /* 0x24 */ u16* mWEvlpMixMtxIndex;
    /* 0x28 */ f32* mWEvlpMixWeight;
    /* 0x2C */ Mtx* mInvJointMtx;
    /* 0x30 */ u16* mWEvlpImportantMtxIdx;
    /* 0x34 */ J3DDrawMtxData mDrawMtxData;
    /* 0x40 */ u32 unk_0x40;
    /* 0x44 */ void* mJointName;
} J3DJointTree; /* size = 0x48 */
#pragma cplusplus reset

static inline u16 J3DJointTree_getWEvlpMtxNum(const J3DJointTree* self) {
    return self->mWEvlpMtxNum;
}

static inline u8 J3DJointTree_getWEvlpMixMtxNum(const J3DJointTree* self, u16 idx) {
    return self->mWEvlpMixMtxNum[idx];
}

static inline u16* J3DJointTree_getWEvlpMixMtxIndex(const J3DJointTree* self) {
    return self->mWEvlpMixMtxIndex;
}

static inline f32* J3DJointTree_getWEvlpMixWeight(const J3DJointTree* self) {
    return self->mWEvlpMixWeight;
}

static inline u16* J3DJointTree_getWEvlpImportantMtxIdx(const J3DJointTree* self) {
    return self->mWEvlpImportantMtxIdx;
}

static inline u16 J3DJointTree_getDrawFullWgtMtxNum(const J3DJointTree* self) {
    return self->mDrawMtxData.mDrawFullWgtMtxNum;
}

static inline u16 J3DJointTree_getDrawMtxNum(const J3DJointTree* self) {
    return self->mDrawMtxData.mEntryNum;
}

static inline u8 J3DJointTree_getDrawMtxFlag(const J3DJointTree* self, u16 idx) {
    return self->mDrawMtxData.mDrawMtxFlag[idx];
}

static inline u16 J3DJointTree_getDrawMtxIndex(const J3DJointTree* self, u16 idx) {
    return self->mDrawMtxData.mDrawMtxIndex[idx];
}

extern u8 lbl_8049BDE4[];                /* J3DJointTree's vtable */
extern struct J3DMtxCalc* lbl_8053A9F0;  /* J3DJoint::mCurrentMtxCalc */
void fn_800BB798(J3DDrawMtxData* self);  /* J3DDrawMtxData::J3DDrawMtxData */
void fn_800C8DAC(J3DJoint* self);        /* J3DJoint::recursiveCalc */
void fn_800468F8(const Mtx a, const Mtx b, Mtx ab); /* PSMTXConcat */
void fn_800E3890(u32 arg0);              /* J3DMtxCalc::setMtxBuffer */
void fn_800BB7E8(f32 (*mtx)[4]);                      /* J3DCalcBBoardMtx */
void fn_800BB8D8(f32 (*mtx)[4]);                      /* J3DCalcYBBoardMtx */
void fn_800BBA14(const f32 (*src)[4], f32 (*dst)[3]); /* J3DPSCalcInverseTranspose */

typedef struct J3DVertexBuffer {
    /* 0x00 */ void* mVtxData;
} J3DVertexBuffer; /* only the start is known */

typedef struct J3DModel {
    /* 0x00 */ void* vtable;
    /* 0x04 */ void* mModelData;
    /* 0x08 */ u32 mFlags;
    /* 0x0C */ u8 unk_0x0C[0x78];
    /* 0x84 */ struct J3DMtxBuffer* mMtxBuffer;
    /* 0x88 */ J3DVertexBuffer mVertexBuffer;
} J3DModel; /* the rest isn't known yet */

#pragma cplusplus on
class J3DSkinDeform {
public:
    /* 0x08 */ virtual void deform(J3DVertexBuffer* vertexBuffer, struct J3DMtxBuffer* mtxBuffer);

    void onFlag(u32 flag) { mFlags |= flag; }
    void offFlag(u32 flag) { mFlags &= ~flag; }

    /* 0x04 */ u8 unk_0x04[0x10];
    /* 0x14 */ u32 mFlags;
}; /* only the start is known; the names are inferred from J3D */
#pragma cplusplus reset

#pragma cplusplus on
typedef struct J3DMaterialTable {
    u16 getMaterialNum() const { return mMaterialNum; }
    J3DMaterial* getMaterialNodePointer(u16 idx) const { return mMaterialNodePointer[idx]; }

    /* 0x0 */ void* vtable;
    /* 0x4 */ u16 mMaterialNum;
    /* 0x8 */ J3DMaterial** mMaterialNodePointer;
} J3DMaterialTable; /* only the start is known */

typedef struct J3DModelData {
    u32 getModelDataType() const { return mJointTree.getModelDataType(); }
    u16 getDrawMtxNum() const { return mJointTree.getDrawMtxNum(); }
    u16 getMaterialNum() const { return mMaterialTable.getMaterialNum(); }
    J3DMaterial* getMaterialNodePointer(u16 idx) const { return mMaterialTable.getMaterialNodePointer(idx); }
    void setBumpFlag(u32 flag) { mbHasBumpArray = flag; }

    /* 0x00 */ u8 unk_0x00[8];
    /* 0x08 */ u32 mFlags;
    /* 0x0C */ u16 mbHasBumpArray;
    /* 0x10 */ J3DJointTree mJointTree;
    /* 0x58 */ J3DMaterialTable mMaterialTable;
} J3DModelData; /* the rest isn't known yet */
#pragma cplusplus reset

typedef struct J3DMtxBuffer {
    /* 0x00 */ J3DJointTree* mJointTree;
    /* 0x04 */ u8* mpScaleFlagArr;
    /* 0x08 */ u8* mpEvlpScaleFlagArr;
    /* 0x0C */ Mtx* mpAnmMtx;
    /* 0x10 */ Mtx* mpWeightEvlpMtx;
    /* 0x14 */ Mtx** mpDrawMtxArr[2];
    /* 0x1C */ Mtx33** mpNrmMtxArr[2];
    /* 0x24 */ Mtx33*** mpBumpMtxArr[2];
    /* 0x2C */ u32 unk_0x2C;
    /* 0x30 */ u32 mCurrentViewNo;
    /* 0x34 */ Mtx* mpUserAnmMtx;
} J3DMtxBuffer; /* size = 0x38 */

static inline Mtx* J3DMtxBuffer_getDrawMtx(const J3DMtxBuffer* self, int idx) {
    return &self->mpDrawMtxArr[1][self->mCurrentViewNo][idx];
}

static inline Mtx* J3DMtxBuffer_getWeightAnmMtx(const J3DMtxBuffer* self, int idx) {
    return &self->mpWeightEvlpMtx[idx];
}

static inline Mtx33* J3DMtxBuffer_getNrmMtx(const J3DMtxBuffer* self, int idx) {
    return &self->mpNrmMtxArr[1][self->mCurrentViewNo][idx];
}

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

extern Mtx* lbl_80539E20;   /* J3DMtxBuffer::sNoUseDrawMtxPtr */
extern Mtx33* lbl_80539E24; /* J3DMtxBuffer::sNoUseNrmMtxPtr */

void* fn_80084478(u32 size);                /* operator new[] */
void* fn_800844C4(u32 size, s32 alignment); /* operator new[] */
typedef struct OSThread OSThread;
typedef struct OSContext OSContext;
typedef struct OSAlarm OSAlarm;
typedef void (*OSAlarmHandler)(OSAlarm* alarm, OSContext* context);

struct OSAlarm {
    /* 0x00 */ OSAlarmHandler handler;
    /* 0x04 */ u32 tag;
    /* 0x08 */ s64 fire;
    /* 0x10 */ OSAlarm* prev;
    /* 0x14 */ OSAlarm* next;
    /* 0x18 */ s64 period;
    /* 0x20 */ s64 start;
}; // size 0x28

typedef struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} GXColor; // size 0x4

typedef struct GXTexObj {
    /* 0x00 */ u32 dummy[8];
} GXTexObj; // size 0x20

typedef struct JSUPtrList JSUPtrList;

typedef struct JSUPtrLink {
    /* 0x00 */ void* mObject;
    /* 0x04 */ JSUPtrList* mList;
    /* 0x08 */ struct JSUPtrLink* mPrev;
    /* 0x0C */ struct JSUPtrLink* mNext;
} JSUPtrLink; // size 0x10

struct JSUPtrList {
    /* 0x00 */ JSUPtrLink* mHead;
    /* 0x04 */ JSUPtrLink* mTail;
    /* 0x08 */ u32 mLength;
}; // size 0xC

typedef struct JFWAlarm {
    /* 0x00 */ OSAlarm mAlarm;
    /* 0x28 */ OSThread* mThread;
    /* 0x2C */ JSUPtrLink mLink;
} JFWAlarm;

typedef struct JFWDisplay {
    /* 0x00 */ void* vtable;
    /* 0x04 */ void* mFader;
    /* 0x08 */ GXColor mClearColor;
    /* 0x0C */ u32 mZClear;
    /* 0x10 */ void* mXfbManager;
    /* 0x14 */ u16 mGamma;
    /* 0x18 */ s32 mDrawDoneMethod;
    /* 0x1C */ u16 mFrameRate;
    /* 0x20 */ u32 mTickRate;
    /* 0x24 */ u8 mEnableAlpha;
    /* 0x26 */ u16 mClamp;
    /* 0x28 */ f32 mCombinationRatio;
    /* 0x2C */ u32 unk_0x2C;
    /* 0x30 */ u32 unk_0x30;
    /* 0x34 */ s32 unk_0x34;
    /* 0x38 */ s32 unk_0x38;
    /* 0x3C */ s32 unk_0x3C;
    /* 0x40 */ u8 unk_0x40;
    /* 0x44 */ void (*unk_0x44)(void); /* called before the copy to the XFB */
    /* 0x48 */ s16 unk_0x48;
    /* 0x4A */ u8 unk_0x4A;
} JFWDisplay; /* size = 0x4C; the names are inferred from JFramework */

typedef struct GXRenderModeObj {
    /* 0x0 */ s32 viTVmode;
    /* 0x4 */ u16 fbWidth;
    /* 0x6 */ u16 efbHeight;
    /* 0x8 */ u16 xfbHeight;
    /* 0xA */ u16 viXOrigin;
    /* 0xC */ u16 viYOrigin;
    /* 0xE */ u16 viWidth;
    /* 0x10 */ u16 viHeight;
    /* 0x14 */ s32 xFBmode;
    /* 0x18 */ u8 field_rendering;
    /* 0x19 */ u8 aa;
    /* 0x1A */ u8 sample_pattern[12][2];
    /* 0x32 */ u8 vfilter[7];
} GXRenderModeObj; // size 0x3C

typedef void* OSMessage;

typedef struct OSMessageQueue {
    /* 0x00 */ u8 unk_0x00[0x20];
} OSMessageQueue; // size 0x20

typedef struct JUTVideo {
    /* 0x00 */ void* vtable;
    /* 0x04 */ GXRenderModeObj* mRenderMode;
    /* 0x08 */ u8 unk_0x08[0x30];
    /* 0x38 */ OSMessageQueue mMessageQueue;
} JUTVideo; /* only the start is known */

s64 OSGetTime(void);
s32 fn_80042FE4(OSMessageQueue* queue, OSMessage* message, s32 flags); /* OSReceiveMessage */
u32 fn_8004D140(void);                                                 /* VIGetRetraceCount */
void fn_800E5AB4(JFWDisplay* self, s64 time);                          /* JFWDisplay::threadSleep */

extern JFWDisplay* lbl_8053AA48; /* JFWDisplay::sManager */
extern s64 lbl_8053AA58;         /* waitForTick: nextTick */
extern s8 lbl_8053AA60;          /* its guard */
extern u32 lbl_8053AA64;         /* waitForTick: nextCount */
extern s8 lbl_8053AA68;          /* its guard */

extern JSUPtrList lbl_80539BA0; /* JFWAlarm::sList */
extern GXTexObj lbl_804BA5D4;   /* clear_z_tobj */
extern u8 lbl_8049BE60[];       /* clear_z_TX */

BOOL OSDisableInterrupts(void);
BOOL OSRestoreInterrupts(BOOL level);
void OSCreateAlarm(OSAlarm* alarm);
void OSSetAlarm(OSAlarm* alarm, s64 tick, OSAlarmHandler handler);
OSThread* fn_80045214(void);                                   /* OSGetCurrentThread */
s32 fn_80045D44(OSThread* thread);                             /* OSResumeThread */
s32 fn_80045FCC(OSThread* thread);                             /* OSSuspendThread */
JSUPtrLink* fn_80086E2C(JSUPtrLink* self, void* object);       /* JSUPtrLink::JSUPtrLink */
JSUPtrLink* fn_80086E44(JSUPtrLink* self, s16 flag);           /* JSUPtrLink::~JSUPtrLink */
u8 fn_80086F58(JSUPtrList* self, JSUPtrLink* link);            /* JSUPtrList::append */
u8 fn_80087298(JSUPtrList* self, JSUPtrLink* link);            /* JSUPtrList::remove */
/* GXInitTexObj */
void fn_8005D6E0(GXTexObj* obj, void* image, u16 width, u16 height, s32 format, s32 wrapS, s32 wrapT, u8 mipmap);
/* GXInitTexObjLOD */
void fn_8005D974(GXTexObj* obj, s32 minFilter, s32 magFilter, f32 minLod, f32 maxLod, f32 lodBias, u8 biasClamp,
                 u8 edgeLod, s32 maxAniso);
void fn_800E5C10(JFWDisplay* self, GXColor color); /* JFWDisplay::clearEfb */

extern u8 lbl_8049BEA0[];   /* JFWDisplay vtable */
extern JUTVideo* lbl_8053A980; /* JUTVideo::sManager */
extern s32 lbl_8053A988;       /* JUTVideo::sVideoInterval */

#define OS_BUS_CLOCK (*(u32*)0x800000F8)
#define OS_TIMER_CLOCK (OS_BUS_CLOCK / 4)

#define OSTicksToMicroseconds(ticks) (((ticks) * 8) / (OS_TIMER_CLOCK / 125000))

/* JUTProcBar::CTime */
typedef struct JUTProcBarTime {
    /* 0x00 */ u32 mTick;
    /* 0x04 */ u32 mCost;
    /* 0x08 */ u32 mMaxCost;
    /* 0x0C */ u32 unk_0x0C;
    /* 0x10 */ u8 mR;
    /* 0x11 */ u8 mG;
    /* 0x12 */ u8 mB;
} JUTProcBarTime; // size 0x14

typedef struct JUTProcBar {
    /* 0x000 */ JUTProcBarTime mIdle;
    /* 0x014 */ JUTProcBarTime mGp;
    /* 0x028 */ JUTProcBarTime mCpu;
    /* 0x03C */ JUTProcBarTime mGpWait;
    /* 0x050 */ JUTProcBarTime mWholeLoop;
    /* 0x064 */ JUTProcBarTime mUsers[8];
    /* 0x104 */ s32 mCostFrame;
} JUTProcBar; /* the rest is in text_8008E6A4.c */

typedef struct JUTXfb {
    /* 0x00 */ void* mBuffer[3];
    /* 0x0C */ u8 mXfbAllocated[3];
    /* 0x10 */ s32 mBufferNum;
    /* 0x14 */ s16 mDrawingXfbIndex;
    /* 0x16 */ s16 mDrawnXfbIndex;
    /* 0x18 */ s16 mDisplayingXfbIndex;
    /* 0x1C */ s32 mSDrawingFlag;
} JUTXfb; // size 0x20

extern JUTProcBar* lbl_8053A968; /* JUTProcBar::sManager */
extern JUTXfb* lbl_8053A998;     /* JUTXfb::sManager */
extern u32 lbl_8053AA4C;         /* JFWDisplay::endRender: prevFrame */
extern s8 lbl_8053AA50;          /* its guard */

u32 OSGetTick(void);
void fn_8005BA0C(void); /* GXFlush */
void fn_800E6224(void); /* JFWDrawDoneAlarm */

static inline void JUTProcBarTime_start(JUTProcBarTime* self, u8 r, u8 g, u8 b) {
    self->mR = r;
    self->mG = g;
    self->mB = b;
    self->mTick = OSGetTick();
}

static inline void JUTProcBarTime_end(JUTProcBarTime* self) {
    self->mCost = OSTicksToMicroseconds(OSGetTick() - self->mTick);
    if (self->mCost == 0) {
        self->mCost = 1;
    }
}

static inline void JUTProcBar_cpuEnd(JUTProcBar* self) {
    JUTProcBarTime_end(&self->mCpu);
}

static inline void JUTProcBar_gpWaitStart(JUTProcBar* self) {
    JUTProcBarTime_start(&self->mGpWait, 255, 129, 30);
}

static inline void JUTProcBar_gpWaitEnd(JUTProcBar* self) {
    JUTProcBarTime_end(&self->mGpWait);
}

static inline void JUTProcBar_gpEnd(JUTProcBar* self) {
    JUTProcBarTime_end(&self->mGp);
}

static inline void JUTProcBar_setCostFrame(JUTProcBar* self, s32 frame) {
    self->mCostFrame = frame;
}

void fn_8004061C(OSAlarm* alarm); /* OSCancelAlarm */
void fn_8005BBD4(void);           /* GXAbortFrame */
void fn_8005BD44(void);           /* GXSetDrawDone */
void fn_8005BDDC(void);           /* GXDrawDone */
s64 fn_80067944(f64 value);       /* runtime f64 to s64 conversion */
void fn_800E5C54(JFWDisplay* self, s32 x, s32 y, s32 width, s32 height, GXColor color); /* JFWDisplay::clearEfb */
void fn_800E6314(OSAlarm* alarm, OSContext* context); /* JFWGXAbortAlarmHandler */
void fn_800E633C(void);           /* diagnoseGpHang */
void OSReport(const char* msg, ...);
void fn_80060AC4(u32* xfWaitIn, u32* xfWaitOut, u32* rasBusy, u32* clocks);                   /* GXReadXfRasMetric */
void fn_8005A144(u8* overhi, u8* underlow, u8* readIdle, u8* cmdIdle, u8* brkpt);             /* GXGetGPStatus */

static inline int getFbWidth(const JUTVideo* video) {
    return video->mRenderMode->fbWidth;
}

static inline int getEfbHeight(const JUTVideo* video) {
    return video->mRenderMode->efbHeight;
}

static inline void destroyLink(JSUPtrLink* link) {
    if (link != NULL) {
        fn_80086E44(link, 0);
    }
}

void fn_800E5B70(JFWDisplay* self); /* JFWDisplay::clearEfb_init */
void fn_8008ED94(void);
void fn_80093108(void);
void fn_800E5904(JFWDisplay* self, s32 count);          /* JFWDisplay::waitBlanking */
void fn_800E5954(u32 tickRate, u16 frameRate);          /* waitForTick */

/* What JFWSystem uses; the names are inferred from JSystem */
#pragma cplusplus on
struct JKRHeap;
struct JKRAram;
struct JUTDbPrint;
struct JUTDirectPrint;
struct JUTException;
struct JUTConsoleManager;

struct JKRThread {
    /* 0x00 */ u8 unk_0x00[0x7C];
}; // size 0x7C

struct JUTGraphFifo {
    /* 0x00 */ u8 unk_0x00[0x1C];
}; // size 0x1C

struct JUTFont {
    /* 0x08 */ virtual ~JUTFont();
    /* 0x0C */ virtual void setGX();
    /* 0x10 */ virtual void setGX(const void* color1, const void* color2);
    /* 0x14 */ virtual f32 drawChar_scale(f32 x, f32 y, f32 width, f32 height, int chr, bool flag);
    /* 0x18 */ virtual int getLeading() const;
    /* 0x1C */ virtual int getAscent() const;
    /* 0x20 */ virtual int getDescent() const;
    /* 0x24 */ virtual int getHeight() const;
    /* 0x28 */ virtual int getWidth() const;

    /* 0x04 */ u8 unk_0x04[0x6C];
}; // size 0x70 as JUTResFont; the rest of the virtuals isn't needed here

struct JUTConsole {
    void setFontSize(f32 x, f32 y) {
        mFontSizeX = x;
        mFontSizeY = y;
    }
    void setFont(JUTFont* font) {
        mFont = font;
        setFontSize(font->getWidth(), font->getHeight());
    }
    void setPosition(s32 x, s32 y) {
        mPositionX = x;
        mPositionY = y;
    }
    void setHeight(u32 height) {
        mHeight = height;
        if (mHeight > mMaxLines) {
            mHeight = mMaxLines;
        }
    }
    void setVisible(bool visible) { mVisible = visible; }
    void setOutput(u32 output) { mOutput = output; }

    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ u32 mMaxLines;
    /* 0x28 */ u8 unk_0x28[0x18];
    /* 0x40 */ s32 mPositionX;
    /* 0x44 */ s32 mPositionY;
    /* 0x48 */ u32 mHeight;
    /* 0x4C */ JUTFont* mFont;
    /* 0x50 */ f32 mFontSizeX;
    /* 0x54 */ f32 mFontSizeY;
    /* 0x58 */ u32 mOutput;
    /* 0x5C */ u8 unk_0x5C[0xC];
    /* 0x68 */ bool mVisible;
}; // size 0x6C

extern "C" {
/* JFWSystem::CSetUpParam */
extern s32 lbl_80539E30;                    /* maxStdHeaps */
extern u32 lbl_80539E34;                    /* sysHeapSize */
extern u32 lbl_80539E38;                    /* fifoBufSize */
extern u32 lbl_80539E3C;                    /* aramAudioBufSize */
extern u32 lbl_80539E40;                    /* aramGraphBufSize */
extern s32 lbl_80539E44;                    /* streamPriority */
extern s32 lbl_80539E48;                    /* decompPriority */
extern s32 lbl_80539E4C;                    /* aPiecePriority */
extern const void* lbl_80539E50;            /* systemFontRes */
extern const GXRenderModeObj* lbl_80539E54; /* renderMode */
extern u32 lbl_80539E58;                    /* exConsoleBufferSize */

/* JFWSystem */
extern JKRHeap* lbl_8053AA28;           /* rootHeap */
extern JKRHeap* lbl_8053AA2C;           /* systemHeap */
extern JKRThread* lbl_8053AA30;         /* mainThread */
extern JUTDbPrint* lbl_8053AA34;        /* debugPrint */
extern JUTFont* lbl_8053AA38;           /* systemFont */
extern JUTConsoleManager* lbl_8053AA3C; /* systemConsoleManager */
extern JUTConsole* lbl_8053AA40;        /* systemConsole */
extern bool lbl_8053AA44;               /* sInitCalled */

void OSInit(void);
void DVDInit(void);
void* fn_80084370(u32 size);                                                     /* operator new */
JKRHeap* fn_80081454(int maxHeaps, bool errorFlag);                              /* JKRExpHeap::createRoot */
JKRHeap* fn_800814D4(u32 size, JKRHeap* parent, bool errorFlag);                 /* JKRExpHeap::create */
void* fn_800838C8(JKRHeap* heap, u32 size, int alignment);                       /* JKRHeap::alloc */
JKRThread* fn_800855CC(JKRThread* self, OSThread* threadRecord, s32 messageCount); /* JKRThread::JKRThread */
/* JKRAram::create */
JKRAram* fn_800790A8(u32 audioSize, u32 graphSize, s32 streamPriority, s32 decompPriority, s32 aramPriority);
JUTVideo* fn_80092A98(const GXRenderModeObj* mode);                              /* JUTVideo::createManager */
JUTGraphFifo* fn_8008E7A4(JUTGraphFifo* self, u32 size);                         /* JUTGraphFifo::JUTGraphFifo */
BOOL fn_8008D110(void);                                                          /* JUTGamePad::init */
JUTDirectPrint* fn_800898B0(void);                                               /* JUTDirectPrint::start */
void fn_80087ABC(void);                                                          /* JUTAssertion::create */
JUTException* fn_80089FF0(JUTDirectPrint* directPrint);                          /* JUTException::create */
void fn_8008C944(void* buffer, u32 bufferSize);                                  /* JUTException::createConsole */
JUTFont* fn_80090DF0(JUTFont* self, const void* resFont, JKRHeap* heap);         /* JUTResFont::JUTResFont */
JUTDbPrint* fn_800891B8(JUTFont* font, JKRHeap* heap);                           /* JUTDbPrint::start */
JUTFont* fn_80089264(JUTDbPrint* self, JUTFont* font);                           /* JUTDbPrint::changeFont */
JUTConsoleManager* fn_80088B7C(JKRHeap* heap);                                   /* JUTConsoleManager::createManager */
JUTConsole* fn_80087DC0(u32 columns, u32 maxLines, JKRHeap* heap);               /* JUTConsole::create */
void fn_80088F88(JUTConsole* console);                                           /* JUTSetReportConsole */
void fn_80088F98(JUTConsole* console);                                           /* JUTSetWarningConsole */
}

static inline void JUTCreateFifo(u32 size) {
    JUTGraphFifo* fifo = (JUTGraphFifo*)fn_80084370(sizeof(JUTGraphFifo));

    if (fifo != NULL) {
        fn_8008E7A4(fifo, size);
    }
}

/* JFWSystem::firstInit */
static inline void JFWSystem_firstInit() {
    OSInit();
    DVDInit();
    lbl_8053AA28 = fn_80081454(lbl_80539E30, false);
    lbl_8053AA2C = fn_800814D4(lbl_80539E34, lbl_8053AA28, false);
}
#pragma cplusplus reset

typedef struct J3DVertexData J3DVertexData;

#pragma cplusplus on
extern "C" u32 fn_800BCE64(const J3DShape* self); /* J3DShape::countBumpMtxNum */

typedef struct J3DShape {
    u32 countBumpMtxNum() const { return fn_800BCE64(this); }
    void setBumpMtxOffset(u32 offset) { mBumpMtxOffset = offset; }

    /* 0x00 */ u8 unk_0x00[4];
    /* 0x04 */ J3DMaterial* mMaterial;
    /* 0x08 */ u8 unk_0x08[0x24];
    /* 0x2C */ void* mVcdVatCmd;
    /* 0x30 */ u8 unk_0x30[0x1C];
    /* 0x4C */ J3DVertexData* mVertexData;
    /* 0x50 */ J3DDrawMtxData* mDrawMtxData;
    /* 0x54 */ u8 unk_0x54[0x10];
    /* 0x64 */ u32 mBumpMtxOffset;
} J3DShape; /* the rest isn't known here */
#pragma cplusplus reset

s32 fn_800E3B3C(J3DMtxBuffer* self, J3DModelData* modelData);              /* J3DMtxBuffer::createAnmMtx */
s32 fn_800E3BA0(J3DMtxBuffer* self, J3DModelData* modelData);              /* createWeightEnvelopeMtx */
s32 fn_800E3BFC(J3DMtxBuffer* self);                                       /* setNoUseDrawMtx */
s32 fn_800E3C28(J3DMtxBuffer* self, J3DModelData* modelData, u32 viewNum); /* createDoubleDrawMtx */
s32 fn_800E3D08(J3DMtxBuffer* self, J3DModelData* modelData, u32 viewNum); /* createBumpMtxArray */

#pragma cplusplus on
typedef struct J3DShapeTable {
    J3DShape* getShapeNodePointer(u16 idx) const { return mShapeNodePointer[idx]; }

    /* 0x0 */ void* vtable;
    /* 0x4 */ u16 mShapeNum;
    /* 0x8 */ J3DShape** mShapeNodePointer;
    /* 0xC */ void* mShapeName;
} J3DShapeTable; /* size = 0x10 */
#pragma cplusplus reset

static inline void J3DJoint_addMesh(J3DJoint* self, J3DMaterial* mesh) {
    if (self->mMesh != NULL) {
        mesh->mNext = self->mMesh;
    }
    self->mMesh = mesh;
}

static inline void J3DMaterial_addShape(J3DMaterial* self, J3DShape* shape) {
    self->mShape = shape;
}

void fn_800C8AE0(J3DJoint* self, J3DJoint* child); /* J3DJoint::appendChild */

u8 fn_800BCEE4(J3DShape* self, J3DShape* other); /* J3DShape::isSameVcdVatCmd */
void fn_800BD2CC(J3DShape* self);                /* J3DShape::makeVcdVatCmd */

J3DMaterialFactory* fn_800C8F54(J3DMaterialFactory* factory, const J3DMaterialBlock* block);
J3DMaterialFactory* fn_800C919C(J3DMaterialFactory* factory, const J3DMaterialDLBlock* block);
u8* fn_800CE21C(const void* base, u32 offset); /* JSUConvertOffsetToPtr */
s32 fn_800E300C(J3DModelLoader* self, const J3DModelInfoBlock* block, u32 flags);  /* calcSizeInformation */
u32 fn_800E309C(J3DModelLoader* self, const J3DJointBlock* block);                 /* calcSizeJoint */
u32 fn_800E30C8(J3DModelLoader* self, const J3DEnvelopeBlock* block);              /* calcSizeEnvelope */
u32 fn_800E30D8(J3DModelLoader* self, const J3DDrawBlock* block);                  /* calcSizeDraw */
u32 fn_800E31D0(J3DModelLoader* self, const J3DShapeBlock* block, u32 flags);      /* calcSizeShape */
u32 fn_800E3284(J3DModelLoader* self, const J3DTextureBlock* block);               /* calcSizeTexture */
u32 fn_800E3340(J3DModelLoader* self, const J3DTextureBlock* block);               /* calcSizeTextureTable */
u32 fn_800E335C(J3DModelLoader* self, const J3DMaterialBlock* block, u32 flags);   /* calcSizePatchedMaterial */
u32 fn_800E33FC(J3DModelLoader* self, const J3DMaterialDLBlock* block, u32 flags); /* calcSizeMaterialDL */
s32 fn_800C9224(const J3DMaterialFactory* factory); /* countUniqueMaterials */
s32 fn_800CAAB4(J3DMaterialFactory* factory, void* material, s32 type, s32 idx, u32 flags);
J3DShapeFactory* fn_800CE43C(J3DShapeFactory* factory, const J3DShapeBlock* block);
s32 fn_800CEB28(J3DShapeFactory* factory, s32 idx, u32 flags);
s32 fn_800CEBB4(J3DShapeFactory* factory, u32 count);

u16 fn_800E2B40(J3DModelLoader* self, const J3DModelFileData* data) {
    const J3DDataBlock* block = data->mBlocks;
    u32 i;

    for (i = 0; i < data->mBlockNum; i++) {
        if (block->mBlockType == 'MAT3') {
            return ((const J3DMaterialBlock*)block)->mMaterialNum;
        }
        block = (const J3DDataBlock*)((const u8*)block + block->mBlockSize);
    }
    return 0;
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" u32 fn_800E2B80(J3DModelLoader* self, const J3DModelFileData* data, u32 flags) {
    s32 size = 0;
    const J3DDataBlock* block;
    u32 i;
    u32 blockNum = data->mBlockNum;

    size += 0xE4; /* sizeof(J3DModelData) */
    block = data->mBlocks;
    for (i = 0; i < blockNum; i++) {
        switch (block->mBlockType) {
        case 'INF1':
            size += fn_800E300C(self, (const J3DModelInfoBlock*)block, flags);
            break;
        case 'JNT1':
            size += fn_800E309C(self, (const J3DJointBlock*)block);
            break;
        case 'MAT3':
            size += self->calcSizeMaterial((const J3DMaterialBlock*)block, flags);
            break;
        case 'SHP1':
            size += fn_800E31D0(self, (const J3DShapeBlock*)block, flags);
            break;
        case 'TEX1':
            size += fn_800E3284(self, (const J3DTextureBlock*)block);
            break;
        case 'EVP1':
            size += fn_800E30C8(self, (const J3DEnvelopeBlock*)block);
            break;
        case 'DRW1':
            size += fn_800E30D8(self, (const J3DDrawBlock*)block);
            break;
        case 'VTX1':
        case 'MAT2':
        default:
            break;
        }
        block = (const J3DDataBlock*)((const u8*)block + block->mBlockSize);
    }
    return size;
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" u32 fn_800E2D30(J3DModelLoader* self, const J3DModelFileData* data) {
    u32 blockNum = data->mBlockNum;
    s32 size = 0x20;
    const J3DDataBlock* block = data->mBlocks;
    bool hasTexture = false;
    u32 i;

    for (i = 0; i < blockNum; i++) {
        switch (block->mBlockType) {
        case 'MAT3':
            size += self->calcSizeMaterialTable((const J3DMaterialBlock*)block, 0x51100000);
            break;
        case 'TEX1':
            size += fn_800E3340(self, (const J3DTextureBlock*)block);
            hasTexture = true;
            break;
        case 'MAT2':
        default:
            break;
        }
        block = (const J3DDataBlock*)((const u8*)block + block->mBlockSize);
    }
    if (!hasTexture) {
        size += 0xC;
    }
    return size;
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" u32 fn_800E2DFC(J3DModelLoader* self, const J3DModelFileData* data, u32 flags) {
    s32 size = 0;
    const J3DDataBlock* block;
    u32 i;
    u32 blockNum = data->mBlockNum;

    size += 0xE4; /* sizeof(J3DModelData) */
    block = data->mBlocks;
    for (i = 0; i < blockNum; i++) {
        switch (block->mBlockType) {
        case 'INF1':
            size += fn_800E300C(self, (const J3DModelInfoBlock*)block, flags);
            break;
        case 'JNT1':
            size += fn_800E309C(self, (const J3DJointBlock*)block);
            break;
        case 'SHP1':
            size += fn_800E31D0(self, (const J3DShapeBlock*)block, flags);
            break;
        case 'TEX1':
            size += fn_800E3284(self, (const J3DTextureBlock*)block);
            break;
        case 'MDL3':
            size += fn_800E33FC(self, (const J3DMaterialDLBlock*)block, flags);
            break;
        case 'MAT3': {
            u32 materialFlags = 0x50100000;
            u32 materialType;

            materialFlags |= flags & 0x3000000;
            self->mpMaterialBlock = (void*)block;
            materialType = flags & 0x3000;
            if (materialType == 0) {
                self->unk_0x18 = 1;
                size += self->calcSizeMaterial((const J3DMaterialBlock*)block, materialFlags);
            } else if (materialType == 0x2000) {
                self->unk_0x18 = 1;
                size += fn_800E335C(self, (const J3DMaterialBlock*)block, materialFlags);
            }
            break;
        }
        case 'EVP1':
            size += fn_800E30C8(self, (const J3DEnvelopeBlock*)block);
            break;
        case 'DRW1':
            size += fn_800E30D8(self, (const J3DDrawBlock*)block);
            break;
        case 'VTX1':
        case 'MAT2':
        default:
            break;
        }
        block = (const J3DDataBlock*)((const u8*)block + block->mBlockSize);
    }
    return size;
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma use_lmw_stmw reset
#pragma cplusplus reset
s32 fn_800E300C(J3DModelLoader* self, const J3DModelInfoBlock* block, u32 flags) {
    s32 size = 0;
    u32 type = (flags | block->mFlags) & 0xF;

    switch (type) {
    case 0:
        size += 4;
        break;
    case 1:
        size += 4;
        break;
    case 2:
        size += 4;
        break;
    }
    self->mpModelHierarchy = (J3DModelHierarchy*)fn_800CE21C(block, block->mHierarchyOffset);
    return size;
}

#pragma use_lmw_stmw reset

u32 fn_800E309C(J3DModelLoader* self, const J3DJointBlock* block) {
    u32 size = 0;
    u32 count;

    if (block->mpNameTable != NULL) {
        size = 0x10;
    }
    count = block->mJointNum;
    size += count * sizeof(J3DJoint*);
    size += count * sizeof(J3DJoint);
    return size;
}

u32 fn_800E30C8(J3DModelLoader* self, const J3DEnvelopeBlock* block) {
    self->mEnvelopeSize = block->mWEvlpMtxNum;
    return 0;
}

u32 fn_800E30D8(J3DModelLoader* self, const J3DDrawBlock* block) {
    return (block->mMtxNum - self->mEnvelopeSize) * sizeof(u16);
}

#pragma use_lmw_stmw on
u32 fn_800E30EC(J3DModelLoader* self, const J3DMaterialBlock* block, u32 flags) {
    s32 size = 0;
    J3DMaterialFactory factory;
    u32 count;
    u16 uniqueCount;

    fn_800C8F54(&factory, block);
    count = block->mMaterialNum;
    uniqueCount = fn_800C9224(&factory);
    if (block->mpNameTable != NULL) {
        size = 0x10;
    }
    size += count * sizeof(J3DMaterial*);
    if (flags & 0x200000) {
        size += (uniqueCount * sizeof(J3DMaterial) + 0x1F) & ~0x1F;
    }
    if (flags & 0x200000) {
        u32 i;
        for (i = 0; i < uniqueCount; i++) {
            size += fn_800CAAB4(&factory, NULL, 0, i, flags);
        }
    }
    {
        u32 i;
        for (i = 0; i < count; i++) {
            size += fn_800CAAB4(&factory, NULL, 0, i, flags);
        }
    }
    return size;
}
#pragma use_lmw_stmw reset
u32 fn_800E31D0(J3DModelLoader* self, const J3DShapeBlock* block, u32 flags) {
    s32 size = 0;
    J3DShapeFactory factory;
    u32 count;
    J3DModelHierarchy* hierarchy;

    fn_800CE43C(&factory, block);
    count = block->mShapeNum;
    if (block->mpNameTable != NULL) {
        size = 0x10;
    }
    size += count * sizeof(void*);
    size += fn_800CEBB4(&factory, count);
    for (hierarchy = self->mpModelHierarchy; hierarchy->mType != 0; hierarchy++) {
        if (hierarchy->mType == 0x12) {
            size += fn_800CEB28(&factory, hierarchy->mValue, flags);
        }
    }
    return size;
}

u32 fn_800E3284(J3DModelLoader* self, const J3DTextureBlock* block) {
    u32 size = 0;

    if (block->mpNameTable != NULL) {
        size = 0x10;
    }
    size += 0xC;
    return size;
}

u32 fn_800E32A0(J3DModelLoader* self, J3DMaterialBlock* block, u32 flags) {
    s32 size = 0;
    J3DMaterialFactory factory;
    u32 count = block->mMaterialNum;
    u32 idx;
    u16 i;

    fn_800C8F54(&factory, block);
    if (block->mpNameTable != NULL) {
        size = 0x10;
    }
    size += count * sizeof(void*);
    for (i = 0; (idx = i) < count; i++) {
        size += fn_800CAAB4(&factory, NULL, 0, idx, flags);
    }
    return size;
}

u32 fn_800E3340(J3DModelLoader* self, const J3DTextureBlock* block) {
    u32 size = 0;

    if (block->mpNameTable != NULL) {
        size = 0x10;
    }
    size += 0xC;
    return size;
}

u32 fn_800E335C(J3DModelLoader* self, const J3DMaterialBlock* block, u32 flags) {
    s32 size = 0;
    s32 count = block->mMaterialNum;
    J3DMaterialFactory factory;
    u32 idx;
    u16 i;

    fn_800C8F54(&factory, block);
    if (block->mpNameTable != NULL) {
        size = 0x10;
    }
    size += count * sizeof(void*);
    for (i = 0; (idx = i) < count; i++) {
        size += fn_800CAAB4(&factory, NULL, 2, idx, flags);
    }
    return size;
}

#pragma use_lmw_stmw on
u32 fn_800E33FC(J3DModelLoader* self, const J3DMaterialDLBlock* block, u32 flags) {
    s32 size = 0;
    J3DMaterialFactory factory;

    fn_800C919C(&factory, block);
    if (self->unk_0x18 == 0) {
        s32 count = block->mMaterialNum;
        u32 idx;
        u16 i;

        if (block->mpNameTable != NULL) {
            size = 0x10;
        }
        size += count * sizeof(void*);
        for (i = 0; (idx = i) < count; i++) {
            size += fn_800CAAB4(&factory, NULL, 1, idx, flags);
        }
    } else {
        u32 count = block->mMaterialNum;
        u32 idx;
        u16 i;

        for (i = 0; (idx = i) < count; i++) {
            size += fn_800CAAB4(&factory, self, 1, idx, flags);
        }
    }
    return size;
}

J3DJointTree* fn_800E34CC(J3DJointTree* self) {
    self->vtable = lbl_8049BDE4;
    self->mHierarchy = NULL;
    self->mFlags = 0;
    self->mModelDataType = 0;
    self->mRootNode = NULL;
    self->mBasicMtxCalc = NULL;
    self->mJointNodePointer = NULL;
    self->mJointNum = 0;
    self->mWEvlpMtxNum = 0;
    self->mWEvlpMixMtxNum = NULL;
    self->mWEvlpMixMtxIndex = NULL;
    self->mWEvlpMixWeight = NULL;
    self->mInvJointMtx = NULL;
    self->mWEvlpImportantMtxIdx = NULL;
    fn_800BB798(&self->mDrawMtxData);
    self->unk_0x40 = 0;
    self->mJointName = NULL;
    return self;
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_800E3550(J3DJointTree* self, J3DJoint* joint, const J3DModelHierarchy** hierarchy,
                            J3DMaterialTable* materialTable, J3DShapeTable* shapeTable) {
    J3DJoint* curJoint = joint;

    while (true) {
        J3DJoint* newJoint = 0;
        J3DMaterial* newMaterial = 0;
        J3DShape* newShape = 0;

        switch ((*hierarchy)->mType) {
        case 1:
            (*hierarchy)++;
            fn_800E3550(self, curJoint, hierarchy, materialTable, shapeTable);
            break;
        case 2:
            (*hierarchy)++;
            return;
        case 0:
            return;
        case 0x10:
            newJoint = self->mJointNodePointer[(*hierarchy)++->mValue];
            break;
        case 0x11:
            newMaterial = materialTable->getMaterialNodePointer((*hierarchy)++->getValue());
            break;
        case 0x12:
            newShape = shapeTable->getShapeNodePointer((*hierarchy)++->getValue());
            break;
        }

        if (newJoint != 0) {
            curJoint = newJoint;
            if (joint == 0) {
                self->mRootNode = newJoint;
            } else {
                fn_800C8AE0(joint, newJoint);
            }
        } else if (newMaterial != 0) {
            J3DJoint_addMesh(joint, newMaterial);
            newMaterial->mJoint = joint;
        } else if (newShape != 0) {
            J3DMaterial* mesh = joint->mMesh;
            J3DMaterial_addShape(mesh, newShape);
            newShape->mMaterial = mesh;
        }
    }
}
#pragma use_lmw_stmw reset

/* J3DJointTree::findImportantMtxIndex */
void fn_800E36AC(J3DJointTree* self) {
    s32 wEvlpMtxNum = J3DJointTree_getWEvlpMtxNum(self);
    u16* mixMtxIndex = J3DJointTree_getWEvlpMixMtxIndex(self);
    f32* mixWeight = J3DJointTree_getWEvlpMixWeight(self);
    u16* importantMtxIdx = J3DJointTree_getWEvlpImportantMtxIdx(self);
    u16 drawFullWgtMtxNum = self->mDrawMtxData.mDrawFullWgtMtxNum;
    s32 mixIdx;
    u16 i;
    s32 j;
    s32 k;

    for (i = 0; i < drawFullWgtMtxNum; i++) {
        importantMtxIdx[i] = self->mDrawMtxData.mDrawMtxIndex[i];
    }

    mixIdx = 0;
    for (j = 0; j < wEvlpMtxNum; j++) {
        s32 mixNum = J3DJointTree_getWEvlpMixMtxNum(self, j);
        u16 idx = 0;
        f32 weight = -0.1f;

        for (k = 0; k < mixNum; k++, mixIdx++) {
            if (weight < mixWeight[mixIdx]) {
                weight = mixWeight[mixIdx];
                idx = mixMtxIndex[mixIdx];
            }
        }

        importantMtxIdx[j + self->mDrawMtxData.mDrawFullWgtMtxNum] = idx;
    }
}

extern "C" void fn_800E3820(J3DJointTree* self, struct J3DMtxBuffer* mtxBuffer, const Vec& scale, const Mtx& mtx) {
    J3DJoint* root;

    self->mBasicMtxCalc->init(scale, mtx);
    fn_800E3890((u32)mtxBuffer);
    root = self->mRootNode;
    if (root != NULL) {
        lbl_8053A9F0 = self->mBasicMtxCalc;
        fn_800C8DAC(root);
    }
}
#pragma cplusplus reset

#pragma use_lmw_stmw reset

extern u32 lbl_8053A9E8;
void fn_800E3890(u32 arg0) {
    lbl_8053A9E8 = arg0;
}

#pragma cplusplus on
extern "C" void fn_800E3898(J3DSkinDeform* self, J3DModel* model) {
    if (model->mFlags & 4) {
        self->onFlag(2);
    } else {
        self->offFlag(2);
    }
    if (model->mFlags & 8) {
        self->onFlag(1);
    } else {
        self->offFlag(1);
    }
    self->deform(&model->mVertexBuffer, model->mMtxBuffer);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800E3920(UnkClass_800E3920* self, u8* arg1) {
    self->unkVirtual_0x08(arg1 + 0x88);
}

extern "C" J3DShapeDraw* fn_800E3950(J3DShapeDraw* self, const u8* displayList, u32 displayListSize) {
    self->vtable = lbl_8049BDF8;
    self->mpDisplayList = displayList;
    self->mDisplayListSize = displayListSize;
    return self;
}

extern "C" void fn_800E3968(const J3DShapeDraw* self) {
    fn_8005FC54(self->mpDisplayList, self->mDisplayListSize);
}
#pragma cplusplus reset

void dtor_80084580(void* ptr);
void* fn_800E3994(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_8049BDF8;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

UnkStruct_800E39DC* fn_800E39DC(UnkStruct_800E39DC* self) {
    self->unk_0x00 = NULL;
    self->unk_0x04 = NULL;
    self->unk_0x08 = NULL;
    self->unk_0x0C = NULL;
    self->unk_0x10 = NULL;
    self->unk_0x14 = NULL;
    self->unk_0x18 = NULL;
    self->unk_0x1C = NULL;
    self->unk_0x20 = NULL;
    self->unk_0x24 = NULL;
    self->unk_0x28 = NULL;
    self->unk_0x2C = 1;
    self->unk_0x30 = NULL;
    self->unk_0x34 = NULL;
    return self;
}

s32 fn_800E3A20(J3DMtxBuffer* self, J3DModelData* modelData, u32 viewNum) {
    s32 ret;

    self->unk_0x2C = viewNum;
    self->mJointTree = &modelData->mJointTree;
    ret = fn_800E3B3C(self, modelData);
    if (ret != 0) {
        return ret;
    }
    ret = fn_800E3BA0(self, modelData);
    if (ret != 0) {
        return ret;
    }
    if ((modelData->mFlags >> 8) & 1) {
        fn_800E3BFC(self);
    } else {
        switch (modelData->mFlags & 0x10) {
        case 0x10:
            ret = fn_800E3BFC(self);
            break;
        case 0:
        default:
            ret = fn_800E3C28(self, modelData, viewNum);
            break;
        }
    }
    if (ret != 0) {
        return ret;
    }
    if (modelData->mFlags & 0x10) {
        modelData->mbHasBumpArray = 0;
    } else {
        ret = fn_800E3D08(self, modelData, viewNum);
        if (ret != 0) {
            return ret;
        }
    }
    return ret;
}

s32 fn_800E3B3C(J3DMtxBuffer* self, J3DModelData* modelData) {
    if (modelData->mJointTree.mJointNum != 0) {
        self->mpScaleFlagArr = fn_80084478(modelData->mJointTree.mJointNum);
        self->mpAnmMtx = fn_80084478(modelData->mJointTree.mJointNum * sizeof(Mtx));
        self->mpUserAnmMtx = self->mpAnmMtx;
    }
    return 0;
}

s32 fn_800E3BA0(J3DMtxBuffer* self, J3DModelData* modelData) {
    if (modelData->mJointTree.mWEvlpMtxNum != 0) {
        self->mpEvlpScaleFlagArr = fn_80084478(modelData->mJointTree.mWEvlpMtxNum);
        self->mpWeightEvlpMtx = fn_80084478(modelData->mJointTree.mWEvlpMtxNum * sizeof(Mtx));
    }
    return 0;
}

s32 fn_800E3BFC(J3DMtxBuffer* self) {
    self->mpDrawMtxArr[0] = self->mpDrawMtxArr[1] = &lbl_80539E20;
    self->mpNrmMtxArr[0] = self->mpNrmMtxArr[1] = &lbl_80539E24;
    self->mpBumpMtxArr[0] = self->mpBumpMtxArr[1] = NULL;
    return 0;
}

#pragma use_lmw_stmw on
s32 fn_800E3C28(J3DMtxBuffer* self, J3DModelData* modelData, u32 viewNum) {
    if (viewNum != 0) {
        s32 i;
        for (i = 0; i < 2; i++) {
            self->mpDrawMtxArr[i] = fn_80084478(viewNum * sizeof(Mtx*));
            self->mpNrmMtxArr[i] = fn_80084478(viewNum * sizeof(Mtx33*));
            self->mpBumpMtxArr[i] = NULL;
        }
    }
    {
        s32 i;
        u32 j;
        for (i = 0; i < 2; i++) {
            for (j = 0; j < viewNum; j++) {
                if (modelData->mJointTree.mDrawMtxData.mEntryNum != 0) {
                    self->mpDrawMtxArr[i][j] = fn_800844C4(modelData->mJointTree.mDrawMtxData.mEntryNum * sizeof(Mtx), 0x20);
                    self->mpNrmMtxArr[i][j] = fn_800844C4(modelData->mJointTree.mDrawMtxData.mEntryNum * sizeof(Mtx33), 0x20);
                }
            }
        }
    }
    return 0;
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" s32 fn_800E3D08(J3DMtxBuffer* self, J3DModelData* modelData, u32 viewNum) {
    if (modelData->getModelDataType() == 0) {
        u32 bumpMtxNum = 0;
        u16 bumpMaterialNum = 0;
        u16 materialNum = modelData->mMaterialTable.mMaterialNum;

        for (u16 i = 0; i < materialNum; i++) {
            J3DMaterial* material = modelData->getMaterialNodePointer(i);
            if (material->getNBTScale()->mbHasScale == 1) {
                bumpMtxNum += material->getShape()->countBumpMtxNum();
                bumpMaterialNum++;
            }
        }
        if ((u16)bumpMtxNum != 0 && viewNum != 0) {
            for (s32 i = 0; i < 2; i++) {
                self->mpBumpMtxArr[i] = (Mtx33***)fn_80084478(bumpMaterialNum * sizeof(Mtx33**));
            }
        }
        for (s32 i = 0; i < 2; i++) {
            u16 materialNum = modelData->mMaterialTable.mMaterialNum;
            u32 offset = 0;

            for (u16 j = 0; j < materialNum; j++) {
                J3DMaterial* material = modelData->getMaterialNodePointer(j);
                if (material->getNBTScale()->mbHasScale == 1) {
                    self->mpBumpMtxArr[i][offset] = (Mtx33**)fn_80084478(viewNum * sizeof(Mtx33*));
                    material->getShape()->setBumpMtxOffset(offset);
                    offset++;
                }
            }
        }
        for (s32 i = 0; i < 2; i++) {
            u16 materialNum = modelData->mMaterialTable.mMaterialNum;
            u32 offset = 0;

            for (u16 j = 0; j < materialNum; j++) {
                J3DMaterial* material = modelData->getMaterialNodePointer(j);
                if (material->getNBTScale()->mbHasScale == 1) {
                    for (u32 k = 0; k < viewNum; k++) {
                        self->mpBumpMtxArr[i][offset][k] =
                            (Mtx33*)fn_800844C4(modelData->getDrawMtxNum() * sizeof(Mtx33), 0x20);
                    }
                    offset++;
                }
            }
        }
        if (bumpMaterialNum != 0) {
            modelData->setBumpFlag(1);
        }
    }
    return 0;
}

/* J3DMtxBuffer::calcWeightEnvelopeMtx (name inferred from J3D) */
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_800E3F1C(J3DMtxBuffer* self) {
    s32 wEvlpMtxNum = self->mJointTree->mWEvlpMtxNum;
    const u16* index = self->mJointTree->mWEvlpMixMtxIndex;
    const f32* weight = self->mJointTree->mWEvlpMixWeight;

    for (s32 i = 0; i < wEvlpMtxNum; i++) {
        f32(*weightMtx)[4] = self->mpWeightEvlpMtx[i];
        u8* scaleFlag = &self->mpEvlpScaleFlagArr[i];
        s32 mixNum = J3DJointTree_getWEvlpMixMtxNum(self->mJointTree, i);
        s32 j = 0;

        for (s32 row = 0; row < 3; row++) {
            for (s32 col = 0; col < 4; col++) {
                weightMtx[row][col] = 0.0f;
            }
        }
        *scaleFlag = 1;
        do {
            u16 idx = *index++;
            f32 mixWeight = *weight++;
            const f32(*invMtx)[4] = self->mJointTree->mInvJointMtx[idx];
            const f32(*anmMtx)[4] = self->mpAnmMtx[idx];

            for (s32 row = 0; row < 3; row++) {
                for (s32 col = 0; col < 4; col++) {
                    f32 value = anmMtx[row][0] * invMtx[0][col] + anmMtx[row][1] * invMtx[1][col] +
                                anmMtx[row][2] * invMtx[2][col];
                    if (col == 3) {
                        value += anmMtx[row][3];
                    }
                    weightMtx[row][col] += value * mixWeight;
                }
            }
            *scaleFlag &= self->mpScaleFlagArr[idx];
            j++;
        } while (j < mixNum);
    }
}
#pragma pop

typedef struct J3DSys {
    f32 (*getViewMtx())[4] { return mViewMtx; }

    /* 0x00 */ Mtx mViewMtx;
} J3DSys; /* only the start is declared */

extern "C" {
extern J3DSys lbl_80536C50;                                                            /* j3dSys */
void fn_800468C4(const Mtx src, Mtx dst);                                              /* PSMTXCopy */
void fn_800BC0C0(const Mtx a, const Mtx* b, Mtx* ab, u32 count);                       /* J3DPSMtxArrayConcat */
void fn_800E46C0(const Mtx a, const Vec* __restrict scale, const f32 (*__restrict b)[4], Mtx ab);
}

/* J3DMtxBuffer::calcDrawMtx (name inferred from J3D) */
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_800E413C(J3DMtxBuffer* self, s32 mode, const Vec* scale, const Mtx* baseMtx) {
    switch (mode) {
        case 0: {
            u16 fullWgtMtxNum;
            Mtx* viewMtx = &lbl_80536C50.mViewMtx;

            fullWgtMtxNum = self->mJointTree->mDrawMtxData.mDrawFullWgtMtxNum;
            for (u16 i = 0; i < fullWgtMtxNum; i++) {
                fn_800468F8(*viewMtx, self->mpAnmMtx[J3DJointTree_getDrawMtxIndex(self->mJointTree, i)],
                            *J3DMtxBuffer_getDrawMtx(self, i));
            }
            if (self->mJointTree->mDrawMtxData.mEntryNum > fullWgtMtxNum) {
                fn_800BC0C0(*viewMtx, self->mpWeightEvlpMtx, J3DMtxBuffer_getDrawMtx(self, fullWgtMtxNum),
                            self->mJointTree->mWEvlpMtxNum);
            }
            break;
        }
        case 1: {
            u16 fullWgtMtxNum = self->mJointTree->mDrawMtxData.mDrawFullWgtMtxNum;
            for (u16 i = 0; i < fullWgtMtxNum; i++) {
                fn_800468C4(self->mpAnmMtx[J3DJointTree_getDrawMtxIndex(self->mJointTree, i)],
                            *J3DMtxBuffer_getDrawMtx(self, i));
            }

            fullWgtMtxNum = self->mJointTree->mDrawMtxData.mDrawFullWgtMtxNum;
            for (u16 i = 0; i < fullWgtMtxNum; i++) {
                fn_800468C4(*J3DMtxBuffer_getWeightAnmMtx(self, i),
                            *J3DMtxBuffer_getDrawMtx(self, i + self->mJointTree->mDrawMtxData.mDrawFullWgtMtxNum));
            }
            break;
        }
        case 2: {
            Mtx mtx;
            fn_800E46C0(lbl_80536C50.mViewMtx, scale, *baseMtx, mtx);

            u16 fullWgtMtxNum = self->mJointTree->mDrawMtxData.mDrawFullWgtMtxNum;
            for (u16 i = 0; i < fullWgtMtxNum; i++) {
                fn_800468F8(mtx, self->mpAnmMtx[J3DJointTree_getDrawMtxIndex(self->mJointTree, i)],
                            *J3DMtxBuffer_getDrawMtx(self, i));
            }

            fullWgtMtxNum = self->mJointTree->mDrawMtxData.mDrawFullWgtMtxNum;
            if (self->mJointTree->mDrawMtxData.mEntryNum > fullWgtMtxNum) {
                fn_800BC0C0(mtx, self->mpWeightEvlpMtx, J3DMtxBuffer_getDrawMtx(self, fullWgtMtxNum),
                            self->mJointTree->mWEvlpMtxNum);
            }
            break;
        }
    }
}
#pragma pop

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_800E43B4(J3DMtxBuffer* self) {
    u16 drawMtxNum = self->mJointTree->mDrawMtxData.mEntryNum;

    for (u16 i = 0; i < drawMtxNum; i++) {
        if (J3DJointTree_getDrawMtxFlag(self->mJointTree, i) == 0) {
            if (self->mpScaleFlagArr[J3DJointTree_getDrawMtxIndex(self->mJointTree, i)] == 1) {
                Mtx34_copyTo33(*J3DMtxBuffer_getDrawMtx(self, i), *J3DMtxBuffer_getNrmMtx(self, i));
            } else {
                fn_800BBA14(*J3DMtxBuffer_getDrawMtx(self, i), *J3DMtxBuffer_getNrmMtx(self, i));
            }
        } else {
            if (self->mpEvlpScaleFlagArr[J3DJointTree_getDrawMtxIndex(self->mJointTree, i)] == 1) {
                Mtx34_copyTo33(*J3DMtxBuffer_getDrawMtx(self, i), *J3DMtxBuffer_getNrmMtx(self, i));
            } else {
                fn_800BBA14(*J3DMtxBuffer_getDrawMtx(self, i), *J3DMtxBuffer_getNrmMtx(self, i));
            }
        }
    }
}
#pragma pop

#pragma use_lmw_stmw reset
#pragma cplusplus reset
/* J3DMtxBuffer::calcBBoardMtx (name inferred from J3D) */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_800E4570(J3DMtxBuffer* self) {
    u16 drawMtxNum = self->mJointTree->mDrawMtxData.mEntryNum;

    for (u16 i = 0; i < drawMtxNum; i++) {
        J3DJointTree* jointTree = self->mJointTree;

        if (jointTree->mDrawMtxData.mDrawMtxFlag[i] == 0) {
            J3DJoint* joint = jointTree->mJointNodePointer[jointTree->mDrawMtxData.mDrawMtxIndex[i]];

            if (J3DJoint_getMtxType(joint) == 1) {
                Mtx* drawMtx = J3DMtxBuffer_getDrawMtx(self, i);
                fn_800BB7E8(*drawMtx);

                Mtx33* nrmMtx = J3DMtxBuffer_getNrmMtx(self, i);
                (*nrmMtx)[0][0] = 1.0f / (*drawMtx)[0][0];
                (*nrmMtx)[0][1] = 0.0f;
                (*nrmMtx)[0][2] = 0.0f;
                (*nrmMtx)[1][0] = 0.0f;
                (*nrmMtx)[1][1] = 1.0f / (*drawMtx)[1][1];
                (*nrmMtx)[1][2] = 0.0f;
                (*nrmMtx)[2][0] = 0.0f;
                (*nrmMtx)[2][1] = 0.0f;
                (*nrmMtx)[2][2] = 1.0f / (*drawMtx)[2][2];
            } else if (J3DJoint_getMtxType(joint) == 2) {
                Mtx* drawMtx = J3DMtxBuffer_getDrawMtx(self, i);

                fn_800BB8D8(*drawMtx);
                fn_800BBA14(*drawMtx, *J3DMtxBuffer_getNrmMtx(self, i));
            }
        }
    }
}
#pragma pop

void fn_800E46C0(const Mtx a, const Vec* __restrict scale, const f32 (*__restrict b)[4], Mtx ab) {
    Mtx mtx;

    mtx[0][0] = b[0][0] * scale->x;
    mtx[0][1] = b[0][1] * scale->y;
    mtx[0][2] = b[0][2] * scale->z;
    mtx[0][3] = b[0][3];
    mtx[1][0] = b[1][0] * scale->x;
    mtx[1][1] = b[1][1] * scale->y;
    mtx[1][2] = b[1][2] * scale->z;
    mtx[1][3] = b[1][3];
    mtx[2][0] = b[2][0] * scale->x;
    mtx[2][1] = b[2][1] * scale->y;
    mtx[2][2] = b[2][2] * scale->z;
    mtx[2][3] = b[2][3];
    fn_800468F8(a, mtx, ab);
}

#pragma use_lmw_stmw on
void fn_800E4778(J3DShapeTable* self, J3DDrawMtxData* drawMtxData, J3DVertexData* vertexData) {
    u16 shapeNum = self->mShapeNum;
    u16 i;

    for (i = 0; i < shapeNum; i++) {
        J3DShape* shape = self->mShapeNodePointer[i];
        shape->mDrawMtxData = drawMtxData;
        shape->mVertexData = vertexData;
        fn_800BD2CC(shape);
    }
}

#pragma use_lmw_stmw on
void fn_800E47DC(J3DShapeTable* self) {
    u16 shapeNum = self->mShapeNum;
    u16 i;
    u16 j;

    for (i = 0; i < shapeNum; i++) {
        for (j = 0; j < i; j++) {
            if (fn_800BCEE4(self->mShapeNodePointer[i], self->mShapeNodePointer[j])) {
                self->mShapeNodePointer[i]->mVcdVatCmd = self->mShapeNodePointer[j]->mVcdVatCmd;
            }
        }
    }
}
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset

void fn_800E4870(J3DTexMtxInfo* __restrict dst, const J3DTexMtxInfo* __restrict src) {
    dst->mProjection = src->mProjection;
    dst->mInfo = src->mInfo;
    *(__vec2x32float__*)&dst->mCenter[0] = *(const __vec2x32float__*)&src->mCenter[0];
    dst->mCenter[2] = src->mCenter[2];
    *(__vec2x32float__*)&dst->mScale[0] = *(const __vec2x32float__*)&src->mScale[0];
    *(s32*)&dst->mRotation = *(const s32*)&src->mRotation;
    *(__vec2x32float__*)&dst->mTranslation[0] = *(const __vec2x32float__*)&src->mTranslation[0];
    *(__vec2x32float__*)&dst->mEffectMtx[0][0] = *(const __vec2x32float__*)&src->mEffectMtx[0][0];
    *(__vec2x32float__*)&dst->mEffectMtx[0][2] = *(const __vec2x32float__*)&src->mEffectMtx[0][2];
    *(__vec2x32float__*)&dst->mEffectMtx[1][0] = *(const __vec2x32float__*)&src->mEffectMtx[1][0];
    *(__vec2x32float__*)&dst->mEffectMtx[1][2] = *(const __vec2x32float__*)&src->mEffectMtx[1][2];
    *(__vec2x32float__*)&dst->mEffectMtx[2][0] = *(const __vec2x32float__*)&src->mEffectMtx[2][0];
    *(__vec2x32float__*)&dst->mEffectMtx[2][2] = *(const __vec2x32float__*)&src->mEffectMtx[2][2];
    *(__vec2x32float__*)&dst->mEffectMtx[3][0] = *(const __vec2x32float__*)&src->mEffectMtx[3][0];
    *(__vec2x32float__*)&dst->mEffectMtx[3][2] = *(const __vec2x32float__*)&src->mEffectMtx[3][2];
}

void fn_800E48EC(J3DIndTexMtxInfo* __restrict dst, const J3DIndTexMtxInfo* __restrict src) {
    *(__vec2x32float__*)&dst->mOffsetMtx[0][0] = *(const __vec2x32float__*)&src->mOffsetMtx[0][0];
    *(__vec2x32float__*)&dst->mOffsetMtx[0][2] = *(const __vec2x32float__*)&src->mOffsetMtx[0][2];
    *(__vec2x32float__*)&dst->mOffsetMtx[1][1] = *(const __vec2x32float__*)&src->mOffsetMtx[1][1];
    dst->mScaleExp = src->mScaleExp;
}

void fn_800E4910(J3DFogInfo* __restrict dst, const J3DFogInfo* __restrict src) {
    int i;

    dst->mType = src->mType;
    dst->mAdjEnable = src->mAdjEnable;
    dst->mCenter = src->mCenter;
    dst->mStartZ = src->mStartZ;
    dst->mEndZ = src->mEndZ;
    dst->mNearZ = src->mNearZ;
    dst->mFarZ = src->mFarZ;
    dst->mColor.r = src->mColor.r;
    dst->mColor.g = src->mColor.g;
    dst->mColor.b = src->mColor.b;
    dst->mColor.a = src->mColor.a;
    for (i = 0; i < 10; i++) {
        dst->mFogAdjTable[i] = src->mFogAdjTable[i];
    }
}

void fn_800E49BC(J3DNBTScaleInfo* __restrict dst, const J3DNBTScaleInfo* __restrict src) {
    dst->mbHasScale = src->mbHasScale;
    dst->mScale[0] = src->mScale[0];
    dst->mScale[1] = src->mScale[1];
    dst->mScale[2] = src->mScale[2];
}

#pragma cplusplus on
extern "C" void fn_800E49E0(void) {
    if (lbl_8053AA28 == NULL) {
        JFWSystem_firstInit();
    }
    lbl_8053AA44 = true;
    fn_800790A8(lbl_80539E3C, lbl_80539E40, lbl_80539E44, lbl_80539E48, lbl_80539E4C);

    JKRThread* thread = (JKRThread*)fn_80084370(sizeof(JKRThread));
    if (thread != NULL) {
        thread = fn_800855CC(thread, fn_80045214(), 4);
    }
    lbl_8053AA30 = thread;

    fn_80092A98(lbl_80539E54);
    JUTCreateFifo(lbl_80539E38);
    fn_8008D110();

    JUTDirectPrint* directPrint = fn_800898B0();
    fn_80087ABC();
    fn_80089FF0(directPrint);

    JUTFont* font = (JUTFont*)fn_80084370(sizeof(JUTFont));
    if (font != NULL) {
        font = fn_80090DF0(font, lbl_80539E50, 0);
    }
    lbl_8053AA38 = font;

    lbl_8053AA34 = fn_800891B8(0, 0);
    fn_80089264(lbl_8053AA34, lbl_8053AA38);

    lbl_8053AA3C = fn_80088B7C(0);
    lbl_8053AA40 = fn_80087DC0(60, 200, 0);
    lbl_8053AA40->setFont(lbl_8053AA38);
    if (lbl_80539E54->efbHeight < 300) {
        lbl_8053AA40->setFontSize(lbl_8053AA38->getWidth() * 0.85f, lbl_8053AA38->getHeight() * 0.5f);
        lbl_8053AA40->setPosition(20, 25);
    } else {
        lbl_8053AA40->setFontSize(lbl_8053AA38->getWidth(), lbl_8053AA38->getHeight());
        lbl_8053AA40->setPosition(20, 50);
    }
    lbl_8053AA40->setHeight(25);
    lbl_8053AA40->setVisible(false);
    lbl_8053AA40->setOutput(3);
    fn_80088F88(lbl_8053AA40);
    fn_80088F98(lbl_8053AA40);

    void* buffer = fn_800838C8(lbl_8053AA2C, lbl_80539E58, 4);
    fn_8008C944(buffer, lbl_80539E58);
}
#pragma cplusplus reset

JFWDisplay* fn_800E4D30(JFWDisplay* self, s16 flag) {
    if (self != NULL) {
        self->vtable = lbl_8049BEA0;
        if (lbl_8053A980 != NULL) {
            fn_800E5904(self, 2);
        }
        fn_8008ED94();
        fn_80093108();
        self->mXfbManager = NULL;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void* fn_80084370(u32 size);                                        /* operator new */
u32 OSGetTick(void);
void* fn_8008EC64(void);                                            /* JUTProcBar::create */
void fn_8008EDD4(void);                                             /* JUTProcBar::clear */
void fn_80092FD0(JUTVideo* self, const GXRenderModeObj* mode);      /* JUTVideo::setRenderMode */
void* fn_80093060(void* heap, s32 bufferNum);                       /* JUTXfb::createManager */

/* JFWDisplay::createManager */
JFWDisplay* fn_800E4DAC(const GXRenderModeObj* mode, void* heap, s32 bufferNum, u8 enableAlpha) {
    if (mode != NULL) {
        fn_80092FD0(lbl_8053A980, mode);
    }
    if (lbl_8053AA48 == NULL) {
        JFWDisplay* display = (JFWDisplay*)fn_80084370(sizeof(JFWDisplay));
        if (display != NULL) {
            display->vtable = lbl_8049BEA0;
            *(u32*)&display->mClearColor = 0xFFFFFFFF;
            display->mEnableAlpha = enableAlpha;
            display->mClamp = 3;
            display->mClearColor.r = 0;
            display->mClearColor.g = 0;
            display->mClearColor.b = 0;
            display->mClearColor.a = 0;
            display->mZClear = 0xFFFFFF;
            display->mGamma = 0;
            display->mFader = NULL;
            display->mFrameRate = 1;
            display->mTickRate = 0;
            display->mCombinationRatio = 0.0f;
            display->unk_0x30 = 0;
            display->unk_0x2C = OSGetTick();
            display->unk_0x34 = 0;
            display->unk_0x48 = 0;
            display->unk_0x4A = 0;
            display->mDrawDoneMethod = 0;
            fn_800E5B70(display);
            fn_8008EC64();
            fn_8008EDD4();
            display->unk_0x38 = 1;
            display->unk_0x3C = 0;
            display->unk_0x40 = 0;
            display->unk_0x44 = 0;
            display->mXfbManager = fn_80093060(heap, bufferNum);
        }
        lbl_8053AA48 = display;
    }
    return lbl_8053AA48;
}

void fn_8004CF18(void);                                          /* VIFlush */
void fn_8005BE5C(void);                                          /* GXPixModeSync */
void fn_8005C508(u16 left, u16 top, u16 wd, u16 ht);             /* GXSetDispCopySrc */
void fn_8005C600(u16 width, u16 height);                         /* GXSetDispCopyDst */
void fn_8005C788(u32 clamp);                                     /* GXSetCopyClamp */
u16 fn_8005C7E0(u16 efbHeight, f32 yScale);                      /* GXGetNumXfbLines */
f32 fn_8005C870(u16 efbHeight, u16 xfbHeight);                   /* GXGetYScaleFactor */
u32 fn_8005CAA8(f32 vscale);                                     /* GXSetDispCopyYScale */
void fn_8005CB74(GXColor color, u32 z);                          /* GXSetCopyClear */
void fn_8005CBEC(u8 aa, const u8 samplePattern[12][2], u8 vf, const u8 vfilter[7]); /* GXSetCopyFilter */
void fn_8005CDF4(s32 gamma);                                     /* GXSetDispCopyGamma */
void fn_8005CE08(void* dest, u8 clear);                          /* GXCopyDisp */
void fn_8005F50C(u8 updateEnable);                               /* GXSetAlphaUpdate */
void fn_8005F538(u32 compareEnable, s32 func, u32 updateEnable); /* GXSetZMode */

static inline u16 JUTVideo_getFbWidth(const JUTVideo* video) {
    return video->mRenderMode->fbWidth;
}

static inline u16 JUTVideo_getEfbHeight(const JUTVideo* video) {
    return video->mRenderMode->efbHeight;
}

static inline u16 getXfbHeight(const JUTVideo* video) {
    return video->mRenderMode->xfbHeight;
}

static inline u8 isAntiAliasing(const JUTVideo* video) {
    return video->mRenderMode->aa;
}

static inline u8 (*getSamplePattern(const JUTVideo* video))[2] {
    return video->mRenderMode->sample_pattern;
}

static inline u8* getVFilter(const JUTVideo* video) {
    return video->mRenderMode->vfilter;
}

static inline s32 JUTXfb_getBufferNum(const JUTXfb* self) {
    return self->mBufferNum;
}

static inline void* JUTXfb_getXfb(const JUTXfb* self, s32 index) {
    return self->mBuffer[index];
}

static inline s16 JUTXfb_getDrawingXfbIndex(const JUTXfb* self) {
    return self->mDrawingXfbIndex;
}

static inline void* JUTXfb_getDrawingXfb(const JUTXfb* self) {
    if (self->mDrawingXfbIndex >= 0) {
        return self->mBuffer[self->mDrawingXfbIndex];
    }
    return NULL;
}

static inline void JUTXfb_setDrawnXfbIndex(JUTXfb* self, s16 index) {
    self->mDrawnXfbIndex = index;
}

static inline void JUTProcBar_cpuStart(JUTProcBar* self) {
    JUTProcBarTime_start(&self->mCpu, 255, 129, 30);
}

static inline void JFWDisplay_prepareCopyDisp(JFWDisplay* self) {
    u16 width = JUTVideo_getFbWidth(lbl_8053A980);
    u16 height = JUTVideo_getEfbHeight(lbl_8053A980);
    f32 yScale = fn_8005C870(height, getXfbHeight(lbl_8053A980));
    u16 lines = fn_8005C7E0(height, yScale);

    fn_8005CB74(self->mClearColor, self->mZClear);
    fn_8005C508(0, 0, width, height);
    fn_8005C600(width, lines);
    fn_8005CAA8(yScale);
    fn_8004CF18();
    fn_8005CBEC(isAntiAliasing(lbl_8053A980), getSamplePattern(lbl_8053A980), 1, getVFilter(lbl_8053A980));
    fn_8005C788(self->mClamp);
    fn_8005CDF4(self->mGamma);
    fn_8005F538(1, 3, 1); /* GX_LEQUAL */
    if (self->mEnableAlpha) {
        fn_8005F50C(1);
    }
}

typedef struct JUTDbPrint JUTDbPrint;
typedef struct JUTConsoleManager JUTConsoleManager;

extern u8 lbl_80499520[];               /* J2DOrthoGraph vtable */
extern u8 lbl_80499548[];               /* J2DGrafContext vtable */
extern JUTConsoleManager* lbl_8053A8E0; /* JUTConsoleManager::sManager */
extern JUTDbPrint* lbl_8053A8F0;        /* JUTDbPrint::sDebugPrint */

void fn_80087BAC(void);                          /* JUTAssertion::flushMessage_dbPrint */
void fn_80088D1C(const JUTConsoleManager* self); /* JUTConsoleManager::draw */
void fn_8008927C(JUTDbPrint* self);              /* JUTDbPrint::flush */
void fn_8008CB40(void* self);                    /* JUTFader::control */
void fn_8008EEA4(JUTProcBar* self);              /* JUTProcBar::draw */
void* fn_800937B0(void* self, f32 x, f32 y, f32 width, f32 height, f32 far, f32 near); /* J2DOrthoGraph::J2DOrthoGraph */
void fn_80093894(void* self);                    /* J2DOrthoGraph::setPort */
void fn_800E6198(JFWDisplay* self);              /* JFWDisplay::calcCombinationRatio */

#pragma cplusplus on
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

    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[0xD0];
}; // size 0xD4

static inline void JFWDisplay_endGX(JFWDisplay* self) {
    u16 width = lbl_8053A980->mRenderMode->fbWidth;
    u16 height = lbl_8053A980->mRenderMode->efbHeight;
    J2DStackOrthoGraph graph(0.0f, 0.0f, width, height, -1.0f, 1.0f);

    if (self->mFader != 0) {
        graph.setPort();
        fn_8008CB40(self->mFader);
    }
    graph.setPort();
    fn_8008927C(lbl_8053A8F0);
    if (lbl_8053A8E0 != 0) {
        graph.setPort();
        fn_80088D1C(lbl_8053A8E0);
    }
    graph.setPort();
    fn_8008EEA4(lbl_8053A968);
    if (self->mDrawDoneMethod != 0 || JUTXfb_getBufferNum(lbl_8053A998) == 1) {
        fn_80087BAC();
    }
    fn_8005BA0C();
}

static inline void JFWDisplay_copyXfb(JFWDisplay* self, JUTXfb* xfb) {
    JFWDisplay_prepareCopyDisp(self);
    fn_8005CE08(JUTXfb_getDrawingXfb(xfb), 1);
    fn_8005BE5C();
}
#pragma cplusplus reset

/* JFWDisplay::endRender (name inferred from JFramework) */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_800E53E8(JFWDisplay* self) {
    JFWDisplay_endGX(self);

    if (self->unk_0x40) {
        JUTXfb* xfb = lbl_8053A998;

        switch (xfb->mBufferNum) {
            case 1:
                if (xfb->mDrawingXfbIndex >= 0) {
                    JFWDisplay_prepareCopyDisp(self);
                    fn_800E6224();
                    fn_8005BA0C();
                    xfb->mDrawnXfbIndex = xfb->mDrawingXfbIndex;
                }
                break;
            case 2:
                break;
            case 3:
                if (xfb->mDrawingXfbIndex >= 0) {
                    if (self->unk_0x44 != 0) {
                        self->unk_0x44();
                    }
                    JFWDisplay_prepareCopyDisp(self);
                    fn_8005CE08(JUTXfb_getDrawingXfb(xfb), 1);
                    fn_8005BE5C();
                }
                break;
            default:
                break;
        }
    }

    JUTProcBarTime_start(&lbl_8053A968->mCpu, 255, 129, 30);
    fn_800E6198(self);
}
#pragma pop

void fn_800E5748(JFWDisplay* self) {
    JUTProcBar_cpuEnd(lbl_8053A968);

    if (self->unk_0x40) {
        JUTProcBar_gpWaitStart(lbl_8053A968);
        switch (lbl_8053A998->mBufferNum) {
            case 1:
                break;
            case 2:
                fn_800E6224();
                fn_8005BA0C();
                break;
            case 3:
                fn_800E6224();
                fn_8005BA0C();
                break;
            default:
                break;
        }
        JUTProcBar_gpWaitEnd(lbl_8053A968);
        JUTProcBar_gpEnd(lbl_8053A968);
    }

    if (self->unk_0x40) {
        u32 frame;

        if (!lbl_8053AA50) {
            lbl_8053AA4C = fn_8004D140();
            lbl_8053AA50 = 1;
        }
        frame = fn_8004D140();
        JUTProcBar_setCostFrame(lbl_8053A968, frame - lbl_8053AA4C);
        lbl_8053AA4C = frame;
    }
}

void fn_800E5904(JFWDisplay* self, s32 count) {
    while (count-- > 0) {
        fn_800E5954(self->mTickRate, self->mFrameRate);
    }
}

void fn_800E5954(u32 tickRate, u16 frameRate) {
    if (tickRate != 0) {
        s64 time;

        if (!lbl_8053AA60) {
            lbl_8053AA58 = OSGetTime();
            lbl_8053AA60 = 1;
        }
        time = OSGetTime();
        while (time < lbl_8053AA58) {
            fn_800E5AB4(lbl_8053AA48, lbl_8053AA58 - time);
            time = OSGetTime();
        }
        lbl_8053AA58 = time + tickRate;
    } else {
        u32 interval;
        OSMessage message;

        if (!lbl_8053AA68) {
            lbl_8053AA64 = fn_8004D140();
            lbl_8053AA68 = 1;
        }
        interval = frameRate != 0 ? frameRate : 1;
        do {
            if (!fn_80042FE4(&lbl_8053A980->mMessageQueue, &message, 1)) {
                message = NULL;
            }
        } while ((s32)message - (s32)lbl_8053AA64 < 0);
        lbl_8053AA64 = (s32)message + interval;
    }
}

void fn_800E5A74(OSAlarm* alarm, OSContext* context) {
    JFWAlarm* self = (JFWAlarm*)alarm;

    fn_80087298(&lbl_80539BA0, &self->mLink);
    fn_80045D44(self->mThread);
}

void fn_800E5AB4(JFWDisplay* self, s64 time) {
    JFWAlarm alarm;
    JSUPtrLink* link = &alarm.mLink;
    BOOL level;

    fn_80086E2C(link, &alarm);
    OSCreateAlarm(&alarm.mAlarm);
    alarm.mThread = fn_80045214();
    level = OSDisableInterrupts();
    fn_80086F58(&lbl_80539BA0, link);
    OSSetAlarm(&alarm.mAlarm, time, fn_800E5A74);
    fn_80045FCC(alarm.mThread);
    OSRestoreInterrupts(level);
    if (link != NULL) {
        fn_80086E44(link, 0);
    }
}

/* JFWDisplay::clearEfb_init */
void fn_800E5B70(JFWDisplay* self) {
    fn_8005D6E0(&lbl_804BA5D4, lbl_8049BE60, 4, 4, 0x16, 1, 1, 0);
    fn_8005D974(&lbl_804BA5D4, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
}

typedef f32 Mtx44[4][4];

typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
    f32 f32;
} PPCWGPipe;

#define GXWGFifo (*(volatile PPCWGPipe*)0xCC008000)

static inline void GXPosition2u16(const u16 x, const u16 y) {
    GXWGFifo.u16 = x;
    GXWGFifo.u16 = y;
}

static inline void GXTexCoord2u8(const u8 s, const u8 t) {
    GXWGFifo.u8 = s;
    GXWGFifo.u8 = t;
}

extern const Mtx lbl_8049BE20; /* e_mtx, the identity matrix */

void fn_80046FB4(Mtx44 m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);                /* C_MTXOrtho */
void fn_8005A464(s32 attr, s32 type);                                               /* GXSetVtxDesc */
void fn_8005AD7C(void);                                                             /* GXClearVtxDesc */
void fn_8005ADB4(s32 fmt, s32 attr, s32 count, s32 type, u8 frac);                  /* GXSetVtxAttrFmt */
void fn_8005B6BC(s32 dst, s32 func, s32 src, u32 mtx, u8 normalize, u32 postMtx);   /* GXSetTexCoordGen2 */
void fn_8005B93C(u8 numTexGens);                                                    /* GXSetNumTexGens */
void fn_8005C24C(s32 type, s32 fmt, u16 count);                                     /* GXBegin */
void fn_8005C46C(s32 cullMode);                                                     /* GXSetCullMode */
void fn_8005D3C8(u8 numChans);                                                      /* GXSetNumChans */
void fn_8005D404(s32 chan, u8 enable, s32 ambSrc, s32 matSrc, u32 lightMask, s32 diffFn, s32 attnFn); /* GXSetChanCtrl */
void fn_8005DC74(GXTexObj* obj, s32 mapID);                                         /* GXLoadTexObj */
void fn_8005EA6C(s32 stage, s32 a, s32 b, s32 c, s32 d);                            /* GXSetTevColorIn */
void fn_8005EAB0(s32 stage, s32 a, s32 b, s32 c, s32 d);                            /* GXSetTevAlphaIn */
void fn_8005EAF4(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 outReg);     /* GXSetTevColorOp */
void fn_8005EB5C(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 outReg);     /* GXSetTevAlphaOp */
void fn_8005EBC4(s32 reg, GXColor color);                                           /* GXSetTevColor */
void fn_8005EEB0(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);                   /* GXSetAlphaCompare */
void fn_8005EEF4(s32 op, s32 fmt, u32 bias);                                        /* GXSetZTexture */
void fn_8005EF80(s32 stage, s32 coord, u32 map, s32 color);                         /* GXSetTevOrder */
void fn_8005F11C(u8 numStages);                                                     /* GXSetNumTevStages */
void fn_8005F48C(s32 type, s32 srcFactor, s32 dstFactor, s32 op);                   /* GXSetBlendMode */
void fn_8005F50C(u8 updateEnable);                                                  /* GXSetAlphaUpdate */
void fn_8005F538(u32 compareEnable, s32 func, u32 updateEnable);                    /* GXSetZMode */
void fn_8005F56C(u8 beforeTex);                                                     /* GXSetZCompLoc */
void fn_8005F6A0(u8 enable, u8 alpha);                                              /* GXSetDstAlpha */
void fn_8005FCC4(const Mtx44 mtx, s32 type);                                        /* GXSetProjection */
void fn_8005FDF4(const Mtx mtx, u32 id);                                            /* GXLoadPosMtxImm */
void fn_8005FE94(u32 id);                                                           /* GXSetCurrentMtx */
void fn_8006000C(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz);           /* GXSetViewport */
void fn_800600C0(u32 left, u32 top, u32 wd, u32 ht);                                /* GXSetScissor */

/* JFWDisplay::clearEfb */
void fn_800E5BE4(JFWDisplay* self) {
    fn_800E5C10(self, self->mClearColor);
}

#pragma cplusplus on
void fn_800E5C10(JFWDisplay* self, GXColor color) {
    u16 width = lbl_8053A980->mRenderMode->fbWidth;
    u16 height = lbl_8053A980->mRenderMode->efbHeight;
    fn_800E5C54(self, 0, 0, width, height, color);
}

#pragma use_lmw_stmw on
void fn_800E5C54(JFWDisplay* self, s32 x, s32 y, s32 width, s32 height, GXColor color) {
    Mtx44 mtx;
    u16 fbWidth = lbl_8053A980->mRenderMode->fbWidth;
    u16 efbHeight = lbl_8053A980->mRenderMode->efbHeight;

    fn_80046FB4(mtx, 0.0f, efbHeight, 0.0f, fbWidth, 0.0f, 1.0f);
    fn_8005FCC4(mtx, 1); /* GX_ORTHOGRAPHIC */
    fn_8006000C(0.0f, 0.0f, fbWidth, efbHeight, 0.0f, 1.0f);
    fn_800600C0(0, 0, fbWidth, efbHeight);

    fn_8005FDF4(lbl_8049BE20, 0);
    fn_8005FE94(0);
    fn_8005AD7C();
    fn_8005A464(9, 1);           /* GX_VA_POS, GX_DIRECT */
    fn_8005A464(13, 1);          /* GX_VA_TEX0, GX_DIRECT */
    fn_8005ADB4(0, 9, 0, 2, 0);  /* GX_POS_XY, GX_U16 */
    fn_8005ADB4(0, 13, 1, 0, 0); /* GX_TEX_ST, GX_U8 */
    fn_8005D3C8(0);
    fn_8005D404(4, 0, 0, 0, 0, 0, 2); /* GX_COLOR0A0 */
    fn_8005D404(5, 0, 0, 0, 0, 0, 2); /* GX_COLOR1A1 */
    fn_8005B93C(1);
    fn_8005B6BC(0, 1, 4, 60, 0, 125); /* GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_PTIDENTITY */
    fn_8005DC74(&lbl_804BA5D4, 0);
    fn_8005F11C(1);
    fn_8005EBC4(1, color);            /* GX_TEVREG0 */
    fn_8005EF80(0, 0, 0, 0xFF);       /* GX_COLOR_NULL */
    fn_8005EA6C(0, 15, 15, 15, 2);    /* GX_CC_ZERO x3, GX_CC_C0 */
    fn_8005EAF4(0, 0, 0, 0, 1, 0);
    fn_8005EAB0(0, 7, 7, 7, 1);       /* GX_CA_ZERO x3, GX_CA_A0 */
    fn_8005EB5C(0, 0, 0, 0, 1, 0);
    fn_8005EEB0(7, 0, 1, 7, 0);       /* GX_ALWAYS, GX_AOP_OR, GX_ALWAYS */
    fn_8005EEF4(2, 0x16, 0);          /* GX_ZT_REPLACE, GX_TF_Z24X8 */
    fn_8005F56C(0);
    fn_8005F48C(0, 0, 0, 5);          /* GX_BM_NONE, GX_LO_NOOP */
    if (self->mEnableAlpha) {
        fn_8005F50C(1);
        fn_8005F6A0(1, color.a);
    }
    fn_8005F538(1, 7, 1); /* GX_ALWAYS */
    fn_8005C46C(2);       /* GX_CULL_BACK */

    fn_8005C24C(0x80, 0, 4); /* GX_QUADS, GX_VTXFMT0 */
    GXPosition2u16(x, y);
    GXTexCoord2u8(0, 0);
    GXPosition2u16(x + width, y);
    GXTexCoord2u8(1, 0);
    GXPosition2u16(x + width, y + height);
    GXTexCoord2u8(1, 1);
    GXPosition2u16(x, y + height);
    GXTexCoord2u8(0, 1);

    fn_8005EEF4(0, 0x16, 0); /* GX_ZT_DISABLE */
    fn_8005F56C(1);
    if (self->mEnableAlpha) {
        fn_8005F6A0(0, color.a);
    }
}
#pragma use_lmw_stmw reset

#pragma cplusplus reset

void fn_8004CF18(void);                                          /* VIFlush */
void fn_8005B6AC(void);                                          /* GXInvalidateVtxCache */
void fn_8005C508(u16 left, u16 top, u16 wd, u16 ht);             /* GXSetDispCopySrc */
void fn_8005C600(u16 width, u16 height);                         /* GXSetDispCopyDst */
void fn_8005C788(u32 clamp);                                     /* GXSetCopyClamp */
u16 fn_8005C7E0(u16 efbHeight, f32 yScale);                      /* GXGetNumXfbLines */
f32 fn_8005C870(u16 efbHeight, u16 xfbHeight);                   /* GXGetYScaleFactor */
u32 fn_8005CAA8(f32 vscale);                                     /* GXSetDispCopyYScale */
void fn_8005CB74(GXColor color, u32 z);                          /* GXSetCopyClear */
void fn_8005CBEC(u8 aa, const u8 samplePattern[12][2], u8 vf, const u8 vfilter[7]); /* GXSetCopyFilter */
void fn_8005CDF4(s32 gamma);                                     /* GXSetDispCopyGamma */
void fn_8005CE08(void* dest, u8 clear);                          /* GXCopyDisp */
void fn_8005DEC4(void);                                          /* GXInvalidateTexAll */
void fn_8005F50C(u8 updateEnable);                               /* GXSetAlphaUpdate */
void fn_8005F538(u32 compareEnable, s32 func, u32 updateEnable); /* GXSetZMode */
void fn_8005F5A0(s32 pixFmt, s32 zFmt);                          /* GXSetPixelFmt */
void fn_8005F674(u8 dither);                                     /* GXSetDither */


static inline void JFWDisplay_preGX(JFWDisplay* self) {
    fn_8005DEC4();
    fn_8005B6AC();
    if (isAntiAliasing(lbl_8053A980)) {
        fn_8005F5A0(2, 0); /* GX_PF_RGB565_Z16 */
        fn_8005F674(1);
    } else if (self->mEnableAlpha) {
        fn_8005F5A0(1, 0); /* GX_PF_RGBA6_Z24 */
        fn_8005F674(1);
    } else {
        fn_8005F5A0(0, 0); /* GX_PF_RGB8_Z24 */
        fn_8005F674(0);
    }
}

void fn_800E5FC4(JFWDisplay* self) {
    s32 bufferNum;
    s32 i;

    JFWDisplay_prepareCopyDisp(self);
    fn_800E5BE4(self);
    JFWDisplay_preGX(self);

    bufferNum = JUTXfb_getBufferNum(lbl_8053A998);
    for (i = 0; i < bufferNum; i++) {
        fn_8005CE08(JUTXfb_getXfb(lbl_8053A998, i), 1);
        fn_800E6224();
    }
}


void fn_800E6198(JFWDisplay* self) {
    s32 interval = lbl_8053A988;
    s32 frameTime = self->unk_0x30 * 2;
    s32 i = interval;
    s32 rest;

    for (; i < frameTime; i += interval) {
    }
    rest = (i - frameTime) - self->unk_0x34;
    if (rest < 0) {
        rest += interval;
    }
    self->mCombinationRatio = (f32)rest / (f32)self->unk_0x30;
    if (self->mCombinationRatio > 1.0f) {
        self->mCombinationRatio = 1.0f;
    }
}

void fn_800E6224(void) {
    JFWAlarm alarm;
    BOOL level;

    fn_80086E2C(&alarm.mLink, &alarm);
    level = OSDisableInterrupts();
    OSCreateAlarm(&alarm.mAlarm);
    fn_80086F58(&lbl_80539BA0, &alarm.mLink);
    OSRestoreInterrupts(level);
    OSSetAlarm(&alarm.mAlarm, fn_80067944(0.5 * OS_TIMER_CLOCK), fn_800E6314);
    fn_8005BDDC();
    level = OSDisableInterrupts();
    fn_8004061C(&alarm.mAlarm);
    fn_80087298(&lbl_80539BA0, &alarm.mLink);
    OSRestoreInterrupts(level);
    destroyLink(&alarm.mLink);
}

void fn_800E6314(OSAlarm* alarm, OSContext* context) {
    fn_800E633C();
    fn_8005BBD4();
    fn_8005BD44();
}

#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma readonly_strings on
extern "C" void fn_800E633C(void) {
    u32 xfTop0, xfBot0, suRdy0, r0Rdy0;
    u32 xfTop1, xfBot1, suRdy1, r0Rdy1;
    u32 xfTopD, xfBotD, suRdyD, r0RdyD;
    u8 readIdle, cmdIdle, junk;

    fn_80060AC4(&xfBot0, &xfTop0, &r0Rdy0, &suRdy0);
    fn_80060AC4(&xfBot1, &xfTop1, &r0Rdy1, &suRdy1);

    xfTopD = (xfTop1 - xfTop0) == 0;
    xfBotD = (xfBot1 - xfBot0) == 0;
    suRdyD = (suRdy1 - suRdy0) > 0;
    r0RdyD = (r0Rdy1 - r0Rdy0) > 0;

    fn_8005A144(&junk, &junk, &readIdle, &cmdIdle, &junk);
    OSReport("GP status %d%d%d%d%d%d --> ", readIdle, cmdIdle, xfTopD, xfBotD, suRdyD, r0RdyD);

    if (!xfBotD && suRdyD) {
        OSReport("GP hang due to XF stall bug.\n");
    } else if (!xfTopD && xfBotD && suRdyD) {
        OSReport("GP hang due to unterminated primitive.\n");
    } else if (!cmdIdle && xfTopD && xfBotD && suRdyD) {
        OSReport("GP hang due to illegal instruction.\n");
    } else if (readIdle && cmdIdle && xfTopD && xfBotD && suRdyD && r0RdyD) {
        OSReport("GP appears to be not hung (waiting for input).\n");
    } else {
        OSReport("GP is in unknown state.\n");
    }
}
#pragma readonly_strings reset
#pragma use_lmw_stmw reset
#pragma cplusplus reset

