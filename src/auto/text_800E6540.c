/* Functions from 0x800E6540 to 0x800F39EC, found by decomp-toolkit. */
#include "common.h"
typedef void* OSMessage;
typedef struct OSMessageQueue {
    /* 0x00 */ u8 unk_0x0[0x20];
} OSMessageQueue;
typedef struct JKRDecompCommand {
    /* 0x00 */ u32 unk_0x0;
    /* 0x04 */ u8* mSrcBuffer;
    /* 0x08 */ u8* mDstBuffer;
    /* 0x0C */ u32 mSrcLength;
    /* 0x10 */ u32 mDstLength;
    /* 0x14 */ void (*mCallback)(u32);
    /* 0x18 */ struct JKRDecompCommand* mThis;
    /* 0x1C */ OSMessageQueue* unk_0x1C;
    /* 0x20 */ s32 unk_0x20;
    /* 0x24 */ void* mAMCommand;
    /* 0x28 */ OSMessageQueue mMessageQueue;
    /* 0x48 */ OSMessage mMessage;
} JKRDecompCommand;

typedef struct UnkStruct_8002C54C {
    /* 0x0 */ u32 unk_0x0;
    /* 0x4 */ u32 unk_0x4;
} UnkStruct_8002C54C;

typedef struct Handler {
    /* 0x00 */ void* vtable;
} Handler;
typedef struct HandlerTable {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 unk_0x04;
    /* 0x008 */ Handler* handlers[240];
} HandlerTable;

typedef struct GlobalObject {
    u8 unk_0x0[0x10];
} GlobalObject;


#pragma use_lmw_stmw on

/* JSystem's JParticle code, written in C: the class layouts below are its members. */
typedef struct JSUPtrLink {
    /* 0x00 */ void* mObject;
    /* 0x04 */ struct JSUPtrList* mList;
    /* 0x08 */ struct JSUPtrLink* mPrev;
    /* 0x0C */ struct JSUPtrLink* mNext;
} JSUPtrLink; // size 0x10

typedef struct JSUPtrList {
    /* 0x00 */ JSUPtrLink* mHead;
    /* 0x04 */ JSUPtrLink* mTail;
    /* 0x08 */ u32 mLength;
} JSUPtrList; // size 0xC

typedef struct TVec3f {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} TVec3f; // size 0xC

typedef struct TVec3s {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} TVec3s; // size 0x6

typedef struct GXColor {
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ u8 a;
} GXColor; // size 0x4

#define COLOR_MULTI(a, b) ((u8)(((a) * ((b) + 1U)) >> 8))

typedef struct JPANode JPANode;
typedef struct JPAResource JPAResource;
typedef struct JPAResourceManager JPAResourceManager;

typedef struct JPAList {
    /* 0x00 */ JPANode* mFirst;
    /* 0x04 */ JPANode* mLast;
    /* 0x08 */ u32 mNum;
} JPAList; // size 0xC

typedef struct JPAEmitterManager {
    /* 0x00 */ JSUPtrList* mUseLists; /* one per group */
    /* 0x04 */ JSUPtrList mFreeList;
    /* 0x10 */ JPAList mPtclFreeList;
    /* 0x1C */ JPAResourceManager** mResMgrs;
    /* 0x20 */ struct JPAEmitterWorkData* mWorkData;
    /* 0x24 */ u32 mEmitterMaxNum;
    /* 0x28 */ u32 mPtclMaxNum;
    /* 0x2C */ u8 mGroupNum;
    /* 0x2D */ u8 mResMgrNum;
} JPAEmitterManager; // size 0x30

typedef f32 Mtx[3][4];

struct JPABaseEmitter;
struct JPABaseParticle;

#pragma cplusplus on
struct JPAEmitterCallBack {
    /* 0x08 */ virtual ~JPAEmitterCallBack();
    /* 0x0C */ virtual void execute(JPABaseEmitter* emitter);
    /* 0x10 */ virtual void executeAfter(JPABaseEmitter* emitter);
    /* 0x14 */ virtual void draw(JPABaseEmitter* emitter);
    /* 0x18 */ virtual void drawAfter(JPABaseEmitter* emitter);
};

struct JPAParticleCallBack {
    /* 0x08 */ virtual ~JPAParticleCallBack();
    /* 0x0C */ virtual void execute(JPABaseEmitter* emitter, JPABaseParticle* ptcl);
    /* 0x10 */ virtual void draw(JPABaseEmitter* emitter, JPABaseParticle* ptcl);
};
#pragma cplusplus reset

typedef struct JPAEmitterCallBack JPAEmitterCallBack;
typedef struct JPAParticleCallBack JPAParticleCallBack;

typedef struct JPABaseEmitter {
    /* 0x000 */ TVec3f mLocalScl;
    /* 0x00C */ TVec3f mLocalTrans;
    /* 0x018 */ TVec3f mLocalDir;
    /* 0x024 */ s32 mMaxFrame; // 0: endless, negative: ends at once
    /* 0x028 */ f32 mRate;
    /* 0x02C */ f32 mVolumeSweep;
    /* 0x030 */ f32 mVolumeMinRad;
    /* 0x034 */ f32 mAwayFromCenterSpeed;
    /* 0x038 */ f32 mAwayFromAxisSpeed;
    /* 0x03C */ f32 mDirSpeed;
    /* 0x040 */ f32 mSpread;
    /* 0x044 */ f32 mRndmDirSpeed;
    /* 0x048 */ f32 mAirResist;
    /* 0x04C */ TVec3s mLocalRot; // degrees
    /* 0x052 */ s16 mLifeTime;
    /* 0x054 */ u16 mVolumeSize;
    /* 0x056 */ u8 mRateStep; // frames skipped between two creations
    /* 0x057 */ u8 unk_0x57[0x1];
    /* 0x058 */ JSUPtrLink mLink;
    /* 0x068 */ Mtx mGlobalRot;
    /* 0x098 */ TVec3f mGlobalScl;
    /* 0x0A4 */ TVec3f mGlobalTrans;
    /* 0x0B0 */ f32 mGlobalPtclSclX;
    /* 0x0B4 */ f32 mGlobalPtclSclY;
    /* 0x0B8 */ GXColor mGlobalPrmClr;
    /* 0x0BC */ GXColor mGlobalEnvClr;
    /* 0x0C0 */ u32 mUserWork;
    /* 0x0C4 */ u32 mRandomSeed;
    /* 0x0C8 */ JPAList mAlivePtclBase;
    /* 0x0D4 */ JPAList mAlivePtclChild;
    /* 0x0E0 */ JPAList* mPtclFreeList;
    /* 0x0E4 */ JPAEmitterManager* mManager;
    /* 0x0E8 */ JPAResource* mResource;
    /* 0x0EC */ JPAEmitterCallBack* mEmitterCallBack;
    /* 0x0F0 */ JPAParticleCallBack* mParticleCallBack;
    /* 0x0F4 */ u32 mStatus;
    /* 0x0F8 */ f32 mEmitCount; // particles still to create, with the fraction left over
    /* 0x0FC */ f32 mScaleOut;
    /* 0x100 */ u32 mTick;
    /* 0x104 */ s16 mWaitTime;
    /* 0x106 */ s16 mRateStepTimer;
    /* 0x108 */ GXColor mPrmClr;
    /* 0x10C */ GXColor mEnvClr;
    /* 0x110 */ u8 mDrawTimes;
    /* 0x111 */ u8 mTexAnmIdx;
    /* 0x112 */ u8 mGroupID;
    /* 0x113 */ u8 mResMgrID;
} JPABaseEmitter; // size 0x114

typedef struct JPABaseShapeData {
    /* 0x00 */ u8 unk_0x0[0x8];
    /* 0x08 */ u32 mFlags; // 0x400000: children are drawn before their parents, 0x1000000: texture coordinate animation
    /* 0x0C */ s16 mPrmClrAnmOffset;
    /* 0x0E */ s16 mEnvClrAnmOffset;
    /* 0x10 */ f32 mBaseSizeX;
    /* 0x14 */ f32 mBaseSizeY;
    /* 0x18 */ u16 mBlendModeCfg; // type: 2 bits, source: 4, destination: 4, logic op: 4
    /* 0x1A */ u8 mAlphaCompareCfg; // compare 0: 3 bits, op: 2, compare 1: 3
    /* 0x1B */ u8 mAlphaRef0;
    /* 0x1C */ u8 mAlphaRef1;
    /* 0x1D */ u8 mZModeCfg; // enable: 1 bit, compare: 3, update: 1, compare before texturing: 1
    /* 0x1E */ u8 mTexFlags; // 0x1: texture index animation
    /* 0x1F */ u8 mTexAnmNum;
    /* 0x20 */ u8 mTexIdx;
    /* 0x21 */ u8 mClrFlags; // 0x2: prm color animation, 0x8: env color animation
    /* 0x22 */ u8 mPrmClrKeyNum;
    /* 0x23 */ u8 mEnvClrKeyNum;
    /* 0x24 */ s16 mClrAnmMaxFrm;
    /* 0x26 */ GXColor mPrmClr;
    /* 0x2A */ GXColor mEnvClr;
    /* 0x2E */ u8 unk_0x2E;
    /* 0x2F */ u8 mClrAnmRndmMask;
    /* 0x30 */ u8 mTexAnmRndmMask;
    /* 0x31 */ u8 unk_0x31[0x3];
} JPABaseShapeData; // size 0x34

typedef struct JPAClrAnmKeyData {
    /* 0x00 */ s16 mFrame;
    /* 0x02 */ GXColor mColor;
} JPAClrAnmKeyData; // size 0x6

/* Texture coordinate animation: value at frame 0 and increase per frame */
typedef struct JPATexCrdMtxAnmData {
    /* 0x00 */ f32 mInitTransX;
    /* 0x04 */ f32 mInitTransY;
    /* 0x08 */ f32 mInitScaleX;
    /* 0x0C */ f32 mInitScaleY;
    /* 0x10 */ f32 mInitRot;
    /* 0x14 */ f32 mIncTransX;
    /* 0x18 */ f32 mIncTransY;
    /* 0x1C */ f32 mIncScaleX;
    /* 0x20 */ f32 mIncScaleY;
    /* 0x24 */ f32 mIncRot;
} JPATexCrdMtxAnmData; // size 0x28

typedef struct JPABaseShape {
    /* 0x00 */ const JPABaseShapeData* mData;
    /* 0x04 */ const JPATexCrdMtxAnmData* mTexCrdMtxAnm;
    /* 0x08 */ const u8* mTexIdxAnimTbl;
    /* 0x0C */ GXColor* mPrmClrAnmTbl;
    /* 0x10 */ GXColor* mEnvClrAnmTbl;
} JPABaseShape;

typedef struct JPAExtraShapeData {
    /* 0x00 */ u8 unk_0x0[0x8];
    /* 0x08 */ u32 mFlags; // 0x3000: scale center x, 0xC000: scale center y
    /* 0x0C */ f32 mScaleInTiming;
    /* 0x10 */ f32 mScaleOutTiming;
    /* 0x14 */ f32 mScaleInValueX;
    /* 0x18 */ f32 mScaleOutValueX;
    /* 0x1C */ f32 mScaleInValueY;
    /* 0x20 */ f32 mScaleOutValueY;
    /* 0x24 */ f32 mScaleOutRandom;
    /* 0x28 */ s16 mScaleAnmCycleX;
    /* 0x2A */ s16 mScaleAnmCycleY;
    /* 0x2C */ f32 mAlphaInTiming;
    /* 0x30 */ f32 mAlphaOutTiming;
    /* 0x34 */ f32 mAlphaInValue;
    /* 0x38 */ f32 mAlphaBaseValue;
    /* 0x3C */ f32 mAlphaOutValue;
    /* 0x40 */ f32 mAlphaWaveParam1;
    /* 0x44 */ f32 mAlphaWaveParam2;
    /* 0x48 */ f32 mAlphaWaveParam3;
} JPAExtraShapeData;

typedef struct JPAExtraShape {
    /* 0x00 */ const JPAExtraShapeData* mData;
    /* 0x04 */ f32 mAlphaIncRate;
    /* 0x08 */ f32 mAlphaDecRate;
    /* 0x0C */ f32 mScaleIncRateX;
    /* 0x10 */ f32 mScaleIncRateY;
    /* 0x14 */ f32 mScaleDecRateX;
    /* 0x18 */ f32 mScaleDecRateY;
} JPAExtraShape; // size 0x1C

typedef struct JPAChildShapeData {
    /* 0x00 */ u8 unk_0x0[0x8];
    /* 0x08 */ u32 mFlags; // shape type in the low 4 bits, 0x400: base plane, 0x100000: clipping
    /* 0x0C */ u8 unk_0xC[0x10];
    /* 0x1C */ f32 mGravity;
    /* 0x20 */ f32 mScaleX;
    /* 0x24 */ f32 mScaleY;
    /* 0x28 */ u8 unk_0x28[0xC];
    /* 0x34 */ GXColor mPrmClr;
    /* 0x38 */ GXColor mEnvClr;
    /* 0x3C */ f32 mTiming; // part of the parent's life after which it creates children
    /* 0x40 */ u8 unk_0x40[0x2];
    /* 0x42 */ s16 mRate; // children created at a time
    /* 0x44 */ u8 mStep;
    /* 0x45 */ u8 mTexIdx;
} JPAChildShapeData;

typedef struct JPAChildShape {
    /* 0x00 */ const JPAChildShapeData* mData;
} JPAChildShape;

static inline u32 JPAChildShape_getType(const JPAChildShape* self) {
    return self->mData->mFlags & 0xF;
}

static inline u32 JPAChildShape_getDirType(const JPAChildShape* self) {
    return (self->mData->mFlags >> 4) & 7;
}

static inline u32 JPAChildShape_getRotType(const JPAChildShape* self) {
    return (self->mData->mFlags >> 7) & 7;
}

static inline f32 JPAChildShape_getScaleX(const JPAChildShape* self) {
    return self->mData->mScaleX;
}

static inline f32 JPAChildShape_getScaleY(const JPAChildShape* self) {
    return self->mData->mScaleY;
}

static inline BOOL JPAChildShape_isInheritedScale(const JPAChildShape* self) {
    return self->mData->mFlags & 0x10000;
}

static inline u32 JPAChildShape_getBasePlaneType(const JPAChildShape* self) {
    return (self->mData->mFlags >> 10) & 1;
}

static inline BOOL JPAChildShape_isClipOn(const JPAChildShape* self) {
    return self->mData->mFlags & 0x100000;
}

static inline u32 JPAChildShape_getTexIdx(const JPAChildShape* self) {
    return self->mData->mTexIdx;
}

typedef struct JPAExTexShapeData {
    /* 0x00 */ u8 unk_0x0[0x8];
    /* 0x08 */ u32 mFlags; // 0x1: indirect texture, 0x100: second texture
    /* 0x0C */ f32 mIndTexMtx[2][3];
    /* 0x24 */ s8 mIndTexMtxExp;
    /* 0x25 */ u8 mIndTexIdx;
    /* 0x26 */ u8 mSecondTexIdx;
} JPAExTexShapeData;

typedef struct JPAExTexShape {
    /* 0x00 */ JPAExTexShapeData* mData;
} JPAExTexShape;

static inline u32 JPAExTexShape_getIndTexIdx(const JPAExTexShape* self) {
    return self->mData->mIndTexIdx;
}

static inline u32 JPAExTexShape_getSecondTexIdx(const JPAExTexShape* self) {
    return self->mData->mSecondTexIdx;
}

typedef void (*JPAEmitterFunc)(struct JPAEmitterWorkData* work);
typedef void (*JPAParticleFunc)(struct JPAEmitterWorkData* work, struct JPABaseParticle* ptcl);

struct JPAResource {
    /* 0x00 */ JPAEmitterFunc* mCalcEmitterFuncs;
    /* 0x04 */ JPAEmitterFunc* mDrawEmitterFuncs;
    /* 0x08 */ JPAEmitterFunc* mDrawEmitterChildFuncs;
    /* 0x0C */ JPAParticleFunc* mCalcParticleFuncs;
    /* 0x10 */ JPAParticleFunc* mDrawParticleFuncs;
    /* 0x14 */ JPAParticleFunc* mCalcParticleChildFuncs;
    /* 0x18 */ JPAParticleFunc* mDrawParticleChildFuncs;
    /* 0x1C */ JPABaseShape* mBaseShape;
    /* 0x20 */ JPAExtraShape* mExtraShape;
    /* 0x24 */ JPAChildShape* mChildShape;
    /* 0x28 */ JPAExTexShape* mExTexShape;
    /* 0x2C */ struct JPADynamicsBlock* mDynamicsBlock;
    /* 0x30 */ struct JPAFieldBlock** mFieldBlocks;
    /* 0x34 */ struct JPAKeyBlock** mKeyBlocks;
    /* 0x38 */ const u16* mTexIdxTbl; // texture index in the resource -> in the manager
    /* 0x3C */ u16 mUsrIdx;
    /* 0x3E */ u8 mFieldNum;
    /* 0x3F */ u8 mKeyNum;
    /* 0x40 */ u8 mTexNum;
    /* 0x41 */ u8 mCalcEmitterFuncNum;
    /* 0x42 */ u8 mDrawEmitterFuncNum;
    /* 0x43 */ u8 mDrawEmitterChildFuncNum;
    /* 0x44 */ u8 mCalcParticleFuncNum;
    /* 0x45 */ u8 mDrawParticleFuncNum;
    /* 0x46 */ u8 mCalcParticleChildFuncNum;
    /* 0x47 */ u8 mDrawParticleChildFuncNum;
}; // size 0x48

typedef struct ResTIMG ResTIMG;

typedef struct JUTTexture {
    /* 0x00 */ u8 mTexObj[0x20]; /* GXTexObj */
    /* 0x20 */ const ResTIMG* mTexInfo;
    /* 0x24 */ void* mTexData;
    /* 0x28 */ void* mEmbPalette;
    /* 0x2C */ u8 unk_0x2C[0xF];
    /* 0x3B */ u8 mFlags;
    /* 0x3C */ ResTIMG* mOwnTexInfo;
} JUTTexture; // size 0x40

#define JUTTEXTURE_OWNS_PALETTE 0x2

/* JUTTexture::JUTTexture() */
static inline void JUTTexture_init(JUTTexture* self) {
    self->mFlags &= JUTTEXTURE_OWNS_PALETTE;
    self->mEmbPalette = NULL;
    self->mTexInfo = NULL;
}

typedef struct JPATextureData {
    /* 0x00 */ u8 unk_0x0[0xC];
    /* 0x0C */ char mName[0x14];
    /* 0x20 */ u8 mImg[0x20]; /* ResTIMG */
} JPATextureData;

typedef struct JPATexture {
    /* 0x00 */ void* vtable;
    /* 0x04 */ JUTTexture mTexture;
    /* 0x44 */ const JPATextureData* mData;
} JPATexture; // size 0x48

struct JPAResourceManager {
    /* 0x00 */ void* mHeap;
    /* 0x04 */ JPAResource** mResources;
    /* 0x08 */ JPATexture** mTextures;
    /* 0x0C */ u16 mResMaxNum;
    /* 0x0E */ u16 mResRegNum;
    /* 0x10 */ u16 mTexMaxNum;
    /* 0x12 */ u16 mTexRegNum;
};

/* Has no members; the constructor does the loading. */
typedef struct JPAResourceLoader {
    /* 0x00 */ u8 unk_0x0;
} JPAResourceLoader;

typedef struct JPAResourceFileHeader {
    /* 0x00 */ u32 mMagic;
    /* 0x04 */ u32 mVersion;
    /* 0x08 */ u16 mResNum;
    /* 0x0A */ u16 mTexNum;
    /* 0x0C */ u32 mTexOffset;
} JPAResourceFileHeader; // size 0x10

/* A resource in the file: this header, then mBlockNum blocks */
typedef struct JPAResourceHeader {
    /* 0x0 */ u16 mUsrIdx;
    /* 0x2 */ u16 mBlockNum;
    /* 0x4 */ u8 mFieldNum;
    /* 0x5 */ u8 mKeyNum;
    /* 0x6 */ u8 mTexNum;
    /* 0x7 */ u8 unk_0x7;
} JPAResourceHeader; // size 0x8

/* Start of every block of a resource, and of every texture */
typedef struct JPABlockHeader {
    /* 0x0 */ s32 mMagic;
    /* 0x4 */ s32 mSize; // to the next block
} JPABlockHeader; // size 0x8

void fn_800F3884(JPAResourceManager* self, JPAResource* resource);      // JPAResourceManager::registRes
void fn_800F38A4(JPAResourceManager* self, JPATexture* texture);        // JPAResourceManager::registTex
JPATexture* fn_800F3920(JPATexture* self, const JPATextureData* data);  // JPATexture::JPATexture
void fn_800F08EC(JPAResource* self, struct JKRHeap* heap);              // JPAResource::init

JPAResourceLoader* fn_800F3358(JPAResourceLoader* self, const JPAResourceFileHeader* data, JPAResourceManager* resMgr);
void fn_800F3398(JPAResourceLoader* self, const JPAResourceFileHeader* data, JPAResourceManager* resMgr); // load_jpc

s32 fn_8006D828(const char* a, const char* b);                       // strcmp
extern u8 lbl_8049C3A8[]; // JPATexture's vtable
void dtor_80092364(JUTTexture* self, s16 shouldDelete);              // JUTTexture::~JUTTexture
void fn_800923D8(JUTTexture* self, const ResTIMG* img, u8 tlutName); // JUTTexture::storeTIMG
void fn_80092984(JUTTexture* self, s32 mapID);                       // JUTTexture::load

typedef struct JPABaseParticle {
    /* 0x00 */ TVec3f mPosition;
    /* 0x0C */ TVec3f mLocalPosition;
    /* 0x18 */ TVec3f mOffsetPosition;
    /* 0x24 */ TVec3f mVelocity;
    /* 0x30 */ TVec3f mVelType1; // sums of the fields' accelerations, by JPAFieldBlock_getAddType
    /* 0x3C */ TVec3f mVelType0;
    /* 0x48 */ TVec3f mVelType2;
    /* 0x54 */ TVec3f mAxis; // kept perpendicular to the direction the particle is drawn in
    /* 0x60 */ f32 mParticleScaleX;
    /* 0x64 */ f32 mParticleScaleY;
    /* 0x68 */ f32 mScaleOut;
    /* 0x6C */ f32 unk_0x6C;
    /* 0x70 */ f32 mMoment;
    /* 0x74 */ f32 mDrag;
    /* 0x78 */ u8 unk_0x78[0x4];
    /* 0x7C */ u32 mStatus;
    /* 0x80 */ s16 mAge;
    /* 0x82 */ s16 mLifeTime;
    /* 0x84 */ f32 mTime;
    /* 0x88 */ u16 mRotateAngle;
    /* 0x8A */ s16 mRotateSpeed;
    /* 0x8C */ GXColor mPrmClr;
    /* 0x90 */ GXColor mEnvClr;
    /* 0x94 */ u8 mTexAnmIdx;
    /* 0x95 */ u8 mAnmRandom;
    /* 0x96 */ u8 mPrmColorAlphaAnm;
} JPABaseParticle;

struct JPANode {
    /* 0x00 */ JPANode* mPrev;
    /* 0x04 */ JPANode* mNext;
    /* 0x08 */ JPABaseParticle mObject;
};

typedef struct JPAEmitterWorkData {
    /* 0x000 */ JPABaseEmitter* mEmitter;
    /* 0x004 */ JPAResource* mResource;
    /* 0x008 */ JPAResourceManager* mResMgr;
    /* 0x00C */ u32 mRandomSeed;
    /* 0x010 */ TVec3f mVolumePos;
    /* 0x01C */ TVec3f mVelOmni;
    /* 0x028 */ TVec3f mVelAxis;
    /* 0x034 */ f32 mVolumeSize;
    /* 0x038 */ f32 mVolumeMinRad;
    /* 0x03C */ f32 mVolumeSweep;
    /* 0x040 */ s32 mCreateNumber;
    /* 0x044 */ s32 mVolumeEmitIdx;
    /* 0x048 */ Mtx mDirectionMtx;
    /* 0x078 */ Mtx mGlobalSR;
    /* 0x0A8 */ Mtx mGlobalRot;
    /* 0x0D8 */ Mtx mEmitterMtx; // mGlobalRot with the emitter's own scale
    /* 0x108 */ TVec3f mEmitterPos;
    /* 0x114 */ TVec3f mPublicScale;
    /* 0x120 */ TVec3f mGlobalEmtrDir;
    /* 0x12C */ TVec3f mGlobalScl;
    /* 0x138 */ TVec3f mGlobalPos;
    /* 0x144 */ f32 mGlobalPtclSclX;
    /* 0x148 */ f32 mGlobalPtclSclY;
    /* 0x14C */ f32 mPivotX;
    /* 0x150 */ f32 mPivotY;
    /* 0x154 */ Mtx mYBBCamMtx;
    /* 0x184 */ Mtx mPosCamMtx;
    /* 0x1B4 */ Mtx mPrjMtx;
    /* 0x1E4 */ JPAList* mAlivePtcls; // the list being drawn
    /* 0x1E8 */ JPANode* mCurNode;
    /* 0x1EC */ s32 mVolumeEmitAngleCount;
    /* 0x1F0 */ s32 mVolumeEmitAngleMax;
    /* 0x1F4 */ s32 mDivNumCount;
    /* 0x1F8 */ s32 mDivNum;
    /* 0x1FC */ f32 mScaleAnm;
    /* 0x200 */ u32 mDirType;
    /* 0x204 */ u32 mRotType;
    /* 0x208 */ u32 mPlaneType;
    /* 0x20C */ u32 mDLType;
    /* 0x210 */ u32 mPrjType;
    /* 0x214 */ s16 mClrKeyFrame;
    /* 0x216 */ u8 mDrawCount;
} JPAEmitterWorkData;

typedef struct JPADrawInfo {
    /* 0x00 */ Mtx mCamMtx;
    /* 0x30 */ Mtx mPrjMtx;
} JPADrawInfo; // size 0x60

typedef void (*JPAProjectionFunc)(JPAEmitterWorkData* work, const Mtx mtx);
typedef void (*JPADirTypeFunc)(JPAEmitterWorkData* work, JPABaseParticle* ptcl, TVec3f* dir);
typedef void (*JPARotTypeFunc)(Mtx dst, f32 sin, f32 cos);
typedef void (*JPAPlaneFunc)(Mtx mtx, f32 scaleX, f32 scaleY);

void fn_800E77A0(void);
void fn_800E77A4(JPAEmitterWorkData* work, const Mtx mtx);
void fn_800E77DC(JPAEmitterWorkData* work, const Mtx mtx);
void fn_800E7DB4(JPAEmitterWorkData* work, JPABaseParticle* __restrict ptcl, TVec3f* __restrict dir);
void fn_800E7DD0(JPAEmitterWorkData* work, JPABaseParticle* __restrict ptcl, TVec3f* __restrict dir);
void fn_800E7DEC(JPAEmitterWorkData* work, JPABaseParticle* __restrict ptcl, TVec3f* __restrict dir);
void fn_800E7E20(JPAEmitterWorkData* __restrict work, JPABaseParticle* ptcl, TVec3f* __restrict dir);
void fn_800E7E3C(JPAEmitterWorkData* work, JPABaseParticle* ptcl, TVec3f* dir);
void fn_800E7ED4(Mtx dst, f32 sin, f32 cos);
void fn_800E7F14(Mtx dst, f32 sin, f32 cos);
void fn_800E7F54(Mtx dst, f32 sin, f32 cos);
void fn_800E7F94(Mtx dst, f32 sin, f32 cos);
void fn_800E7FF0(Mtx mtx, f32 scaleX, f32 scaleY);
void fn_800E803C(Mtx mtx, f32 scaleX, f32 scaleY);
void fn_800E8088(Mtx mtx, f32 scaleX, f32 scaleY);

/* Display list of a particle's quad */
u8 lbl_8049BEC0[0x20] __attribute__((aligned(32))) = {
    0x80, 0x00, 0x04, 0x00, 0x00, 0x01, 0x01, 0x02, 0x02, 0x03, 0x03,
};

/* Display list of two crossed quads */
u8 lbl_8049BEE0[0x20] __attribute__((aligned(32))) = {
    0x80, 0x00, 0x08, 0x00, 0x00, 0x01, 0x01, 0x02, 0x02, 0x03, 0x03,
    0x48, 0x00, 0x49, 0x01, 0x4A, 0x02, 0x4B, 0x03,
};

/* Loads the projection texture matrix, by mPrjType */
JPAProjectionFunc lbl_8049BF00[3] = {
    (JPAProjectionFunc)fn_800E77A0,
    fn_800E77A4,
    fn_800E77DC,
};

/* Direction of a particle, by mDirType */
JPADirTypeFunc lbl_8049BF0C[5] = {
    fn_800E7DB4, fn_800E7DD0, fn_800E7DEC, fn_800E7E20, fn_800E7E3C,
};

/* Rotation matrix, by mRotType */
JPARotTypeFunc lbl_8049BF20[5] = {
    fn_800E7ED4, fn_800E7F14, fn_800E7F54, fn_800E7F94, fn_800E7ED4,
};

/* Scales the plane a particle is drawn in, by mPlaneType */
JPAPlaneFunc lbl_8049BF34[3] = {
    fn_800E7FF0,
    fn_800E803C,
    fn_800E8088,
};

/* GX values the settings in JPABaseShapeData are indices into. Blend mode: GX_BM_* */
s32 lbl_8049BF40[3] = { 0, 1, 2 };

/* Blend factors: GX_BL_* */
s32 lbl_8049BF4C[10] = { 0, 1, 2, 3, 2, 3, 4, 5, 6, 7 };

/* Logic operations: GX_LO_* */
s32 lbl_8049BF74[16] = { 0, 15, 3, 12, 5, 10, 1, 14, 7, 8, 6, 9, 2, 4, 11, 13 };

/* Depth and alpha comparisons: GX_NEVER, GX_LESS, GX_LEQUAL, ... */
s32 lbl_8049BFB4[8] = { 0, 1, 3, 2, 5, 6, 4, 7 };

/* Alpha compare operations: GX_AOP_* */
s32 lbl_8049BFD4[4] = { 0, 1, 2, 3 };

/* TEV color inputs a, b, c, d: GX_CC_* */
s32 lbl_8049BFE4[6][4] = {
    { 15, 8, 12, 15 }, { 15, 2, 8, 15 }, { 2, 12, 8, 15 }, { 4, 2, 8, 15 }, { 15, 8, 2, 4 }, { 15, 15, 15, 2 },
};

/* TEV alpha inputs a, b, c, d: GX_CA_* */
s32 lbl_8049C044[2][4] = {
    { 7, 4, 1, 7 },
    { 7, 7, 7, 1 },
};

/* Display lists, by mDLType */
u8* lbl_80539E60[2] = { lbl_8049BEC0, lbl_8049BEE0 };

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

void fn_8005A464(s32 attr, s32 type);           /* GXSetVtxDesc */
void fn_8005C24C(s32 type, s32 fmt, u16 count); /* GXBegin */
void fn_8005FC54(void* list, u32 size);         /* GXCallDisplayList */

typedef void (*JPACalcVolumeFunc)(JPAEmitterWorkData* work);

typedef struct JPADynamicsBlockData {
    /* 0x00 */ u8 unk_0x0[0x8];
    /* 0x08 */ u32 mFlags;
    /* 0x0C */ u32 mResUserWork;
    /* 0x10 */ TVec3f mEmitterScl;
    /* 0x1C */ TVec3f mEmitterTrs;
    /* 0x28 */ TVec3f mEmitterDir;
    /* 0x34 */ f32 mInitialVelOmni;
    /* 0x38 */ f32 mInitialVelAxis;
    /* 0x3C */ f32 mInitialVelRndm;
    /* 0x40 */ f32 mInitialVelDir;
    /* 0x44 */ f32 mSpread;
    /* 0x48 */ u8 unk_0x48[0x4];
    /* 0x4C */ f32 mRate;
    /* 0x50 */ f32 mRateRndm;
    /* 0x54 */ u8 unk_0x54[0x4];
    /* 0x58 */ f32 mVolumeSweep;
    /* 0x5C */ f32 mVolumeMinRad;
    /* 0x60 */ f32 mAirResist;
    /* 0x64 */ u8 unk_0x64[0x4];
    /* 0x68 */ TVec3s mEmitterRot;
    /* 0x6E */ s16 mMaxFrame;
    /* 0x70 */ s16 mStartFrame;
    /* 0x72 */ s16 mLifeTime;
    /* 0x74 */ u16 mVolumeSize;
    /* 0x76 */ u16 mDivNumber;
    /* 0x78 */ u8 mRateStep;
} JPADynamicsBlockData;

typedef struct JPADynamicsBlock {
    /* 0x00 */ const JPADynamicsBlockData* mData;
    /* 0x04 */ JPACalcVolumeFunc mCalcVolumeFunc;
} JPADynamicsBlock; // size 0x8

typedef struct JPAFieldBlockData {
    /* 0x00 */ u8 unk_0x0[0x8];
    /* 0x08 */ u32 mFlags; // field type in the low 4 bits, status in the high half
    /* 0x0C */ TVec3f mPos;
    /* 0x18 */ TVec3f mDir;
    /* 0x24 */ f32 mMag;
    /* 0x28 */ f32 mMagRndm; // air field: largest speed
    /* 0x2C */ f32 mVal1; // meaning depends on the field type
    /* 0x30 */ f32 mFadeInTime;
    /* 0x34 */ f32 mFadeOutTime;
    /* 0x38 */ f32 mEnTime;
    /* 0x3C */ f32 mDisTime;
    /* 0x40 */ u8 mCycle; // random field: frames between two changes of direction, 0: never changes
} JPAFieldBlockData;

struct JPAFieldBlock;

#pragma cplusplus on
struct JPAFieldBase {
    /* 0x08 */ virtual ~JPAFieldBase();
    /* 0x0C */ virtual void prepare(JPAEmitterWorkData* work, JPAFieldBlock* block);
    /* 0x10 */ virtual void calc(JPAEmitterWorkData* work, JPAFieldBlock* block, JPABaseParticle* ptcl);

    /* 0x04 */ TVec3f mAccel;
}; // size 0x10
#pragma cplusplus reset

typedef struct JPAFieldBase JPAFieldBase;

/* Fields that act around a point */
typedef struct JPAFieldPoint {
    /* 0x00 */ JPAFieldBase base;
    /* 0x10 */ TVec3f mCenter; // relative to the emitter
    /* 0x1C */ f32 mSqDist;
} JPAFieldPoint;

typedef struct JPAFieldVortex {
    /* 0x00 */ JPAFieldBase base;
    /* 0x10 */ TVec3f mAxis;
    /* 0x1C */ f32 mSqRadius;
    /* 0x20 */ f32 mInvSqRadius;
} JPAFieldVortex; // size 0x24

typedef struct JPAFieldSpin {
    /* 0x00 */ JPAFieldBase base;
    /* 0x10 */ TVec3f mAxisX; // columns of the rotation applied every frame
    /* 0x1C */ TVec3f mAxisY;
    /* 0x28 */ TVec3f mAxisZ;
} JPAFieldSpin; // size 0x34

typedef struct JPAFieldConvection {
    /* 0x00 */ JPAFieldBase base;
    /* 0x10 */ TVec3f mAxisX;
    /* 0x1C */ TVec3f mAxisY;
    /* 0x28 */ TVec3f mAxisZ;
} JPAFieldConvection;

typedef struct JPAFieldBlock {
    /* 0x00 */ const JPAFieldBlockData* mData;
    /* 0x04 */ JPAFieldBase* mField;
    /* 0x08 */ f32 mFadeInRate;
    /* 0x0C */ f32 mFadeOutRate;
    /* 0x10 */ TVec3f mPos;
    /* 0x1C */ TVec3f mDir;
    /* 0x28 */ f32 mMag;
} JPAFieldBlock; // size 0x2C

struct JKRHeap;
void fn_800EE748(JPAFieldBlock* self, struct JKRHeap* heap);            // JPAFieldBlock::init
void fn_800EF0CC(const Mtx src, Mtx dst, TVec3f* scale, TVec3f* trans); // splits a matrix into rotation, scale, translation

static inline u32 JPAFieldBlock_getStatus(const JPAFieldBlock* self) {
    return self->mData->mFlags >> 16;
}

/* Which of a particle's velocities the field adds to */
static inline u32 JPAFieldBlock_getAddType(const JPAFieldBlock* self) {
    return (self->mData->mFlags >> 8) & 3;
}

static inline f32 JPAFieldBlock_getEnTime(const JPAFieldBlock* self) {
    return self->mData->mEnTime;
}

static inline f32 JPAFieldBlock_getDisTime(const JPAFieldBlock* self) {
    return self->mData->mDisTime;
}

static inline f32 JPAFieldBlock_getFadeInRate(const JPAFieldBlock* self) {
    return self->mFadeInRate;
}

static inline f32 JPAFieldBlock_getFadeOutRate(const JPAFieldBlock* self) {
    return self->mFadeOutRate;
}

/* JPAFieldBase::calcFadeAffect */
static inline f32 JPAFieldBlock_calcFadeAffect(const JPAFieldBlock* self, f32 time) {
    u32 status = JPAFieldBlock_getStatus(self);
    f32 affect = 1.0f;

    if (((status & 0x08) && time < self->mData->mEnTime) || ((status & 0x10) && time >= self->mData->mDisTime)) {
        affect = 0.0f;
    } else if ((status & 0x40) && time >= self->mData->mFadeOutTime) {
        affect = (JPAFieldBlock_getDisTime(self) - time) * JPAFieldBlock_getFadeOutRate(self);
    } else if ((status & 0x20) && time < self->mData->mFadeInTime) {
        affect = (time - JPAFieldBlock_getEnTime(self)) * JPAFieldBlock_getFadeInRate(self);
    }
    return affect;
}

/* Cubic between two keys: (time, value, tangent) */
static inline f32 JMAHermiteInterpolation(f32 frame, f32 time0, f32 value0, f32 tangent0, f32 time1, f32 value1,
                                          f32 tangent1) {
    f32 elapsed = frame - time0;
    f32 t = elapsed / (time1 - time0);
    f32 t2 = t * t;
    f32 t2MinusT = t2 - t;
    f32 value = (t + t) * t2MinusT - t2;
    f32 slope = tangent0 * t2MinusT + tangent0;

    value = value * (value0 - value1) + value0;
    slope = tangent1 * t2MinusT + slope;
    slope = t * tangent0 - slope;
    return value - elapsed * slope;
}

typedef struct JPAKeyBlockData {
    /* 0x0 */ u8 unk_0x0[0x8];
    /* 0x8 */ u8 mID; // which emitter parameter the keys animate
    /* 0x9 */ u8 mKeyNum;
    /* 0xA */ u8 unk_0xA;
    /* 0xB */ u8 mLoopEnable;
    /* 0xC */ f32 mKeyFrames[4]; // mKeyNum times { time, value, tangent in, tangent out }
} JPAKeyBlockData;

typedef struct JPAKeyBlock {
    /* 0x0 */ const JPAKeyBlockData* mData;
    /* 0x4 */ const f32* mKeyFrames;
} JPAKeyBlock; // size 0x8

static inline s32 JPAKeyBlock_isLoopEnable(const JPAKeyBlock* self) {
    return self->mData->mLoopEnable;
}

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry; // size 0x8

extern SinCosEntry lbl_8052EBC0[]; // JMath sin/cos table, 2048 entries

static inline f32 JMASSin(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 JMASCos(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

f32 fn_800EF258(f32 time, u16 keyNum, const f32* keyFrames); // JPACalcKeyAnmValue

enum JPAVolumeType {
    VOL_Cube,
    VOL_Sphere,
    VOL_Cylinder,
    VOL_Torus,
    VOL_Point,
    VOL_Circle,
    VOL_Line
};

static inline u32 JPADynamicsBlock_getVolumeType(const JPADynamicsBlock* self) {
    return (self->mData->mFlags >> 8) & 7;
}

static inline u32 JPADynamicsBlock_getDivNumber(const JPADynamicsBlock* self) {
    return self->mData->mDivNumber;
}

static inline u32 JPADynamicsBlock_getResUserWork(const JPADynamicsBlock* self) {
    return self->mData->mResUserWork;
}

static inline JPADynamicsBlock* JPAResource_getDyn(const JPAResource* self) {
    return self->mDynamicsBlock;
}

static inline JPANode* JPAList_pop_front(JPAList* self) {
    JPANode* node = NULL;

    if (self->mNum == 1) {
        node = self->mFirst;
        self->mLast = NULL;
        self->mFirst = NULL;
        self->mNum--;
    } else if (self->mNum != 0) {
        node = self->mFirst;
        node->mNext->mPrev = NULL;
        self->mFirst = node->mNext;
        self->mNum--;
    }
    return node;
}

static inline JPANode* JPAList_pop_back(JPAList* self) {
    JPANode* node = NULL;

    if (self->mNum == 1) {
        node = self->mLast;
        self->mLast = NULL;
        self->mFirst = NULL;
        self->mNum--;
    } else if (self->mNum != 0) {
        node = self->mLast;
        node->mPrev->mNext = NULL;
        self->mLast = node->mPrev;
        self->mNum--;
    }
    return node;
}

static inline void JPAList_push_front(JPAList* self, JPANode* node) {
    if (self->mFirst != NULL) {
        node->mPrev = NULL;
        node->mNext = self->mFirst;
        self->mFirst->mPrev = node;
        self->mFirst = node;
    } else {
        self->mLast = node;
        self->mFirst = node;
        node->mPrev = NULL;
        node->mNext = NULL;
    }
    self->mNum++;
}

static inline void JPAList_push_back(JPAList* self, JPANode* node) {
    if (self->mLast != NULL) {
        node->mPrev = self->mLast;
        node->mNext = NULL;
        self->mLast->mNext = node;
        self->mLast = node;
    } else {
        self->mFirst = node;
        self->mLast = node;
        node->mPrev = NULL;
        node->mNext = NULL;
    }
    self->mNum++;
}

void* fn_8008440C(u32 size, struct JKRHeap* heap, s32 alignment);            /* operator new */
void* fn_80084514(u32 size, struct JKRHeap* heap, s32 alignment);            /* operator new[] */

typedef struct JPAFieldMagnet {
    /* 0x00 */ JPAFieldBase base;
    /* 0x10 */ TVec3f mCenter; // relative to the emitter
} JPAFieldMagnet; // size 0x1C

enum JPAFieldType {
    FIELD_Gravity,
    FIELD_Air,
    FIELD_Magnet,
    FIELD_Newton,
    FIELD_Vortex,
    FIELD_Random,
    FIELD_Drag,
    FIELD_Convection,
    FIELD_Spin
};

/* The field classes' vtables */
extern u8 lbl_8049C0AC[]; // JPAFieldBase
extern u8 lbl_8049C0C0[]; // spin
extern u8 lbl_8049C0D4[]; // drag
extern u8 lbl_8049C0E8[]; // random
extern u8 lbl_8049C0FC[]; // convection
extern u8 lbl_8049C110[]; // vortex
extern u8 lbl_8049C124[]; // newton
extern u8 lbl_8049C138[]; // magnet
extern u8 lbl_8049C14C[]; // air
extern u8 lbl_8049C160[]; // gravity

static inline u32 JPAFieldBlock_getType(const JPAFieldBlock* self) {
    return self->mData->mFlags & 0xF;
}

/* new (heap, 0) of a field: the constructors only set the base class's vtable, then their own */
static inline JPAFieldBase* JPAFieldBase_create(u32 size, struct JKRHeap* heap, void* vtable) {
    void* field = fn_8008440C(size, heap, 0);

    if (field != NULL) {
        *(void**)field = lbl_8049C0AC;
        *(void**)field = vtable;
    }
    return (JPAFieldBase*)field;
}

static inline void TVec3f_copy(TVec3f* dst, const TVec3f* src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void* fn_800671B0(void* block, void* ctor, void* dtor, u32 size, u32 count); /* __construct_new_array */
JSUPtrList* fn_800EBC94(JSUPtrList* self);
JKRDecompCommand* fn_800EBCC4(JKRDecompCommand* self, s16 shouldDelete);
void fn_800EBD00(UnkStruct_8002C54C* self);
JPABaseEmitter* fn_800EBD10(JPABaseEmitter* self, s16 shouldDelete);
JPABaseEmitter* fn_800EBD70(JPABaseEmitter* self);
void* fn_800EBDC8(GlobalObject* object, s16 flag);

void fn_800EC1E0(JPAEmitterManager* self, u8 groupID); // JPAEmitterManager::forceDeleteGroupEmitter

void fn_800EA2C0(JPABaseShape* self, JPAEmitterWorkData* work); // JPABaseShape::setGX
void fn_800F2478(JPAResource* self, JPAEmitterWorkData* work);  // JPAResource::drawP
void fn_800F27AC(JPAResource* self, JPAEmitterWorkData* work);  // JPAResource::drawC
void fn_800F2A9C(JPAResource* self);                            // JPAResource::setPTev
void fn_800F2D14(JPAResource* self, JPAEmitterWorkData* work);  // JPAResource::setCTev
void fn_800F32D8(JPAResource* self, JPAEmitterWorkData* work);  // JPAResource::calcWorkData_d

static inline BOOL JPABaseShape_isDrawParentAhead(const JPABaseShape* self) {
    return self->mData->mFlags & 0x400000;
}

/* The settings, as indices into the GX value tables */
static inline f32 JPABaseShape_getBaseSizeX(const JPABaseShape* self) {
    return self->mData->mBaseSizeX;
}

static inline f32 JPABaseShape_getBaseSizeY(const JPABaseShape* self) {
    return self->mData->mBaseSizeY;
}

/* draws the particles from the end of the list */
static inline BOOL JPABaseShape_isDrawFwdAhead(const JPABaseShape* self) {
    return self->mData->mFlags & 0x200000;
}

static inline u32 JPABaseShape_getBlendModeIdx(const JPABaseShape* self) {
    return self->mData->mBlendModeCfg & 3;
}

static inline u32 JPABaseShape_getBlendSrcIdx(const JPABaseShape* self) {
    return (self->mData->mBlendModeCfg >> 2) & 0xF;
}

static inline u32 JPABaseShape_getBlendDstIdx(const JPABaseShape* self) {
    return (self->mData->mBlendModeCfg >> 6) & 0xF;
}

static inline u32 JPABaseShape_getLogicOpIdx(const JPABaseShape* self) {
    return (self->mData->mBlendModeCfg >> 10) & 0xF;
}

static inline u32 JPABaseShape_getTevColorArgIdx(const JPABaseShape* self) {
    return (self->mData->mFlags >> 15) & 7;
}

static inline u32 JPABaseShape_getTevAlphaArgIdx(const JPABaseShape* self) {
    return (self->mData->mFlags >> 18) & 1;
}

static inline s32 JPABaseShape_getBlendMode(const JPABaseShape* self) {
    u32 idx = JPABaseShape_getBlendModeIdx(self);
    return lbl_8049BF40[idx];
}

static inline s32 JPABaseShape_getBlendSrc(const JPABaseShape* self) {
    u32 idx = JPABaseShape_getBlendSrcIdx(self);
    return lbl_8049BF4C[idx];
}

static inline s32 JPABaseShape_getBlendDst(const JPABaseShape* self) {
    u32 idx = JPABaseShape_getBlendDstIdx(self);
    return lbl_8049BF4C[idx];
}

static inline s32 JPABaseShape_getLogicOp(const JPABaseShape* self) {
    u32 idx = JPABaseShape_getLogicOpIdx(self);
    return lbl_8049BF74[idx];
}

static inline u8 JPABaseShape_getZEnable(const JPABaseShape* self) {
    return self->mData->mZModeCfg & 1;
}

static inline s32 JPABaseShape_getZCmp(const JPABaseShape* self) {
    return lbl_8049BFB4[(self->mData->mZModeCfg >> 1) & 7];
}

static inline u8 JPABaseShape_getZUpd(const JPABaseShape* self) {
    return (self->mData->mZModeCfg >> 4) & 1;
}

static inline u8 JPABaseShape_getZCompLoc(const JPABaseShape* self) {
    return (self->mData->mZModeCfg >> 5) & 1;
}

static inline s32 JPABaseShape_getAlphaCmp0(const JPABaseShape* self) {
    return lbl_8049BFB4[self->mData->mAlphaCompareCfg & 7];
}

static inline u8 JPABaseShape_getAlphaRef0(const JPABaseShape* self) {
    return self->mData->mAlphaRef0;
}

static inline s32 JPABaseShape_getAlphaOp(const JPABaseShape* self) {
    return lbl_8049BFD4[(self->mData->mAlphaCompareCfg >> 3) & 3];
}

static inline s32 JPABaseShape_getAlphaCmp1(const JPABaseShape* self) {
    return lbl_8049BFB4[(self->mData->mAlphaCompareCfg >> 5) & 7];
}

static inline u8 JPABaseShape_getAlphaRef1(const JPABaseShape* self) {
    return self->mData->mAlphaRef1;
}

static inline const s32* JPABaseShape_getTevColorArg(const JPABaseShape* self) {
    u32 idx = JPABaseShape_getTevColorArgIdx(self);
    return lbl_8049BFE4[idx];
}

static inline const s32* JPABaseShape_getTevAlphaArg(const JPABaseShape* self) {
    u32 idx = JPABaseShape_getTevAlphaArgIdx(self);
    return lbl_8049C044[idx];
}

void fn_8005E8DC(s32 tevStage);                                    // GXSetTevDirect
void fn_8005EA6C(s32 stage, s32 a, s32 b, s32 c, s32 d);           // GXSetTevColorIn
void fn_8005EAB0(s32 stage, s32 a, s32 b, s32 c, s32 d);           // GXSetTevAlphaIn
void fn_8005EEB0(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);  // GXSetAlphaCompare
void fn_8005F48C(s32 type, s32 srcFactor, s32 dstFactor, s32 op);  // GXSetBlendMode
void fn_8005F538(u32 compareEnable, s32 func, u32 updateEnable);   // GXSetZMode
void fn_8005F56C(u8 beforeTex);                                    // GXSetZCompLoc

static inline void JPABaseEmitter_setStatus(JPABaseEmitter* self, u32 status) {
    self->mStatus |= status;
}

static inline void JPABaseEmitter_clearStatus(JPABaseEmitter* self, u32 status) {
    self->mStatus &= ~status;
}

static inline u32 JPABaseEmitter_checkStatus(const JPABaseEmitter* self, u32 status) {
    return self->mStatus & status;
}

static inline s32 JPABaseEmitter_getParticleNumber(const JPABaseEmitter* self) {
    return self->mAlivePtclBase.mNum + self->mAlivePtclChild.mNum;
}

static inline u32 JPABaseEmitter_getRandom(JPABaseEmitter* self) {
    return self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
}

/* 0.0f to 1.0f */
static inline f32 JPABaseEmitter_getRandomF(JPABaseEmitter* self) {
    union {
        u32 u;
        f32 f;
    } value;

    value.u = (JPABaseEmitter_getRandom(self) >> 9) | 0x3F800000;
    return value.f - 1.0f;
}

/* -1.0f to 1.0f */
static inline f32 JPABaseEmitter_getRandomRF(JPABaseEmitter* self) {
    f32 value = JPABaseEmitter_getRandomF(self);

    return value + value - 1.0f;
}

/* -0.5f to 0.5f */
static inline f32 JPABaseEmitter_getRandomZH(JPABaseEmitter* self) {
    return JPABaseEmitter_getRandomF(self) - 0.5f;
}

/* Any s16, used as an angle */
static inline s16 JPABaseEmitter_getRandomSS(JPABaseEmitter* self) {
    return JPABaseEmitter_getRandom(self) >> 16;
}

static inline s32 JPABaseShape_getClrAnmMaxFrm(const JPABaseShape* self) {
    return self->mData->mClrAnmMaxFrm;
}

static inline u32 JPABaseShape_getClrLoopOffset(const JPABaseShape* self, u8 random) {
    return random & self->mData->mClrAnmRndmMask;
}

static inline void GXColor_set(GXColor* self, u8 r, u8 g, u8 b, u8 a) {
    self->r = r;
    self->g = g;
    self->b = b;
    self->a = a;
}

/* GXColor's member by member copy */
static inline void GXColor_copy(GXColor* dst, const GXColor* src) {
    dst->r = src->r;
    dst->g = src->g;
    dst->b = src->b;
    dst->a = src->a;
}

static inline void JPABaseShape_getPrmClr(const JPABaseShape* self, s16 idx, GXColor* dst) {
    GXColor_copy(dst, &self->mPrmClrAnmTbl[idx]);
}

static inline void JPABaseShape_getEnvClr(const JPABaseShape* self, s16 idx, GXColor* dst) {
    GXColor_copy(dst, &self->mEnvClrAnmTbl[idx]);
}

/* 1: the texture is mirrored or repeated once more in this direction */
static inline u32 JPABaseShape_getTilingS(const JPABaseShape* self) {
    return (self->mData->mFlags >> 25) & 1;
}

static inline u32 JPABaseShape_getTilingT(const JPABaseShape* self) {
    return (self->mData->mFlags >> 26) & 1;
}

static inline u32 JPABaseShape_getType(const JPABaseShape* self) {
    return self->mData->mFlags & 0xF;
}

static inline u32 JPABaseShape_getBasePlaneType(const JPABaseShape* self) {
    return (self->mData->mFlags >> 10) & 1;
}

static inline BOOL JPABaseShape_isClipOn(const JPABaseShape* self) {
    return self->mData->mFlags & 0x800000;
}

static inline u32 JPABaseShape_getDirType(const JPABaseShape* self) {
    return (self->mData->mFlags >> 4) & 7;
}

static inline u32 JPABaseShape_getRotType(const JPABaseShape* self) {
    return (self->mData->mFlags >> 7) & 7;
}

static inline BOOL JPABaseShape_isEnableProjection(const JPABaseShape* self) {
    return self->mData->mFlags & 0x100000;
}

static inline u32 JPABaseShape_isEnableTexCrdAnm(const JPABaseShape* self) {
    return (self->mData->mFlags >> 24) & 1;
}

static inline BOOL JPAExtraShape_isEnableScale(const JPAExtraShape* self) {
    return self->mData->mFlags & 1;
}

static inline u32 JPAExtraShape_getScaleCenterX(const JPAExtraShape* self) {
    return (self->mData->mFlags >> 12) & 3;
}

static inline u32 JPAExtraShape_getScaleCenterY(const JPAExtraShape* self) {
    return (self->mData->mFlags >> 14) & 3;
}

static inline BOOL JPAExTexShape_isUseIndirect(const JPAExTexShape* self) {
    return self->mData->mFlags & 1;
}

static inline BOOL JPAExTexShape_isUseSecondTex(const JPAExTexShape* self) {
    return self->mData->mFlags & 0x100;
}

void fn_8005E4A4(s32 tevStage, s32 indStage, s32 format, s32 biasSel, s32 mtxSel, s32 wrapS, s32 wrapT, u8 addPrev,
                 u8 utcLod, s32 alphaSel);                        // GXSetTevIndirect
void fn_8005E510(s32 mtxID, const f32 offset[2][3], s8 scaleExp); // GXSetIndTexMtx
void fn_8005E688(s32 indStage, s32 scaleS, s32 scaleT);           // GXSetIndTexCoordScale
void fn_8005E7CC(s32 indStage, s32 texCoord, s32 texMap);         // GXSetIndTexOrder

static inline f32 JPABaseShape_getInitTransX(const JPABaseShape* self) {
    return self->mTexCrdMtxAnm->mInitTransX;
}

static inline f32 JPABaseShape_getInitTransY(const JPABaseShape* self) {
    return self->mTexCrdMtxAnm->mInitTransY;
}

static inline f32 JPABaseShape_getInitScaleX(const JPABaseShape* self) {
    return self->mTexCrdMtxAnm->mInitScaleX;
}

static inline f32 JPABaseShape_getInitScaleY(const JPABaseShape* self) {
    return self->mTexCrdMtxAnm->mInitScaleY;
}

static inline f32 JPABaseShape_getInitRot(const JPABaseShape* self) {
    return self->mTexCrdMtxAnm->mInitRot;
}

static inline f32 JPABaseShape_getIncTransX(const JPABaseShape* self) {
    return self->mTexCrdMtxAnm->mIncTransX;
}

static inline f32 JPABaseShape_getIncTransY(const JPABaseShape* self) {
    return self->mTexCrdMtxAnm->mIncTransY;
}

static inline f32 JPABaseShape_getIncScaleX(const JPABaseShape* self) {
    return self->mTexCrdMtxAnm->mIncScaleX;
}

static inline f32 JPABaseShape_getIncScaleY(const JPABaseShape* self) {
    return self->mTexCrdMtxAnm->mIncScaleY;
}

static inline f32 JPABaseShape_getIncRot(const JPABaseShape* self) {
    return self->mTexCrdMtxAnm->mIncRot;
}

static inline u32 JPABaseShape_getTexIdx(const JPABaseShape* self) {
    return self->mData->mTexIdx;
}

static inline u8 JPABaseShape_getTexIdxFromTbl(const JPABaseShape* self, u8 idx) {
    return self->mTexIdxAnimTbl[idx];
}

static inline u8 JPABaseShape_getTexAnmKeyNum(const JPABaseShape* self) {
    return self->mData->mTexAnmNum;
}

static inline u32 JPABaseShape_getTexLoopOffset(const JPABaseShape* self, u8 random) {
    return random & self->mData->mTexAnmRndmMask;
}

void fn_800468C4(const Mtx src, Mtx dst);                          // PSMTXCopy
void fn_800468F8(const Mtx a, const Mtx b, Mtx ab);                // PSMTXConcat
void fn_80046C8C(Mtx m, const TVec3f* axis, f32 rad);              // PSMTXRotAxisRad
void fn_80046D7C(Mtx m, f32 x, f32 y, f32 z);                      // PSMTXScale
void fn_80046E84(const Mtx m, const TVec3f* src, TVec3f* dst);     // PSMTXMultVec
void fn_80046ED8(const Mtx m, const TVec3f* src, TVec3f* dst);     // PSMTXMultVecSR
f32 fn_80047090(const TVec3f* vec);                                // PSVECMag
void fn_800470F4(const TVec3f* a, const TVec3f* b, TVec3f* axb);   // PSVECCrossProduct
void fn_800EF008(s16 x, s16 y, s16 z, Mtx dst);                    // JPAGetXYZRotateMtx
u8 fn_800F1E2C(JPAResource* self, JPAEmitterWorkData* work, JPABaseEmitter* emitter); // JPAResource::calc
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); // JPAEmitterManager::forceDeleteEmitter
void fn_8005B6BC(s32 dst, s32 func, s32 src, u32 mtx, u8 normalize, u32 postMtx); // GXSetTexCoordGen2
void fn_8005B620(s32 attr, const void* base, u8 stride);    // GXSetArray
void fn_8005B93C(u8 numTexGens);                            // GXSetNumTexGens
void GXSetMisc(s32 token, u32 val);
void fn_8005E8B8(u8 numIndStages);                          // GXSetNumIndStages
void fn_8005E8DC(s32 tevStage);                             // GXSetTevDirect
void fn_8005EF80(s32 stage, s32 coord, u32 map, s32 color); // GXSetTevOrder
void fn_8005F11C(u8 numStages);                             // GXSetNumTevStages
void fn_800601C0(s32 mode);                                 // GXSetClipMode
extern const s8 lbl_8049C1A0[]; // jpa_pos: quad corners (s8 x, y, z), 0x6C bytes per base plane
extern const s8 lbl_8049C300[]; // jpa_crd: texture coordinates (s8 s, t)
void fn_8005C3A4(u8 width, s32 texOffsets);  // GXSetLineWidth
void fn_8005C3E4(u8 size, s32 texOffsets);   // GXSetPointSize
void fn_8005EBC4(s32 reg, GXColor color);    // GXSetTevColor
void fn_8005FDF4(const Mtx mtx, u32 id);           // GXLoadPosMtxImm
void fn_8005FEC8(const Mtx mtx, u32 id, s32 type); // GXLoadTexMtxImm
void dtor_80084580(void* ptr);
JSUPtrLink* fn_80086E2C(JSUPtrLink* self, void* object);
void* fn_80086E44(JSUPtrLink* self, s16 shouldDelete);
void fn_80086F44(JSUPtrList* self);
u8 fn_80086F58(JSUPtrList* self, JSUPtrLink* link);
u8 fn_80087010(JSUPtrList* self, JSUPtrLink* link); // JSUPtrList::prepend
u8 fn_80087298(JSUPtrList* self, JSUPtrLink* link);
void fn_800EB7B8(JPABaseEmitter* self); // JPABaseEmitter::deleteAllParticle
void fn_800EB250(JPABaseEmitter* self, JPAEmitterManager* manager, JPAResource* resource);
JPAResource* fn_800F37A8(JPAResourceManager* self, u16 userIndex);
void fn_800EA58C(JPAEmitterWorkData* work); // JPAVolumePoint
void fn_800EA668(JPAEmitterWorkData* work); // JPAVolumeLine
void fn_800EA784(JPAEmitterWorkData* work); // JPAVolumeCircle
void fn_800EA928(JPAEmitterWorkData* work); // JPAVolumeCube
void fn_800EAA30(JPAEmitterWorkData* work); // JPAVolumeSphere
void fn_800EACAC(JPAEmitterWorkData* work); // JPAVolumeCylinder
void fn_800EAE20(JPAEmitterWorkData* work); // JPAVolumeTorus
void fn_800EAF6C(JPADynamicsBlock* self);   // JPADynamicsBlock::init
void fn_800EFC0C(JPABaseParticle* self, JPAEmitterWorkData* work, JPABaseParticle* parent); // init_c

static inline void TVec3f_set(TVec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void TVec3f_subTo(TVec3f* dst, const TVec3f* a, const TVec3f* b) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&a->x - *(const __vec2x32float__*)&b->x;
    dst->z = a->z - b->z;
}

static inline void TVec3f_mul(TVec3f* dst, const TVec3f* a, const TVec3f* b) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&a->x * *(const __vec2x32float__*)&b->x;
    dst->z = a->z * b->z;
}

static inline void TVec3f_scale(TVec3f* dst, const TVec3f* src, f32 scale) {
    dst->x = src->x * scale;
    dst->y = src->y * scale;
    dst->z = src->z * scale;
}

static inline void TVec3f_add(TVec3f* self, const TVec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline void TVec3f_sub(TVec3f* self, const TVec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x - *(const __vec2x32float__*)&other->x;
    self->z -= other->z;
}

extern f32 lbl_80539D44[]; // __float_epsilon

static inline f32 TVec3f_dot(const TVec3f* self, const TVec3f* other) {
    return self->x * other->x + self->y * other->y + self->z * other->z;
}

static inline f32 TVec3f_squared(const TVec3f* self) {
    return self->x * self->x + self->y * self->y + self->z * self->z;
}

/* JGeometry::TUtil<f32>::inv_sqrt */
static inline f32 TUtil_invSqrt(f32 x) {
    f32 guess;

    if (x <= 0.0f) {
        return x;
    }
    guess = __frsqrte(x);
    return 0.5f * guess * (3.0f - x * (guess * guess));
}

static inline void TVec3f_normalize(TVec3f* self) {
    f32 squared = TVec3f_squared(self);

    if (!(squared <= 32.0f * lbl_80539D44[0])) {
        TVec3f_scale(self, self, TUtil_invSqrt(squared));
    }
}

static inline void TVec3f_setLength(TVec3f* self, f32 length) {
    f32 squared = TVec3f_squared(self);

    if (!(squared <= 32.0f * lbl_80539D44[0])) {
        TVec3f_scale(self, self, TUtil_invSqrt(squared) * length);
    }
}

void fn_800EBA08(const JPABaseEmitter* self, TVec3f* dst); // JPABaseEmitter::calcEmitterGlobalPosition
void fn_80046898(Mtx mtx);                                 // PSMTXIdentity

static inline void TVec3s_set(TVec3s* self, s16 x, s16 y, s16 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void TVec3f_zero(TVec3f* self) {
    self->x = self->y = self->z = 0.0f;
}

static inline void JPADynamicsBlock_getEmitterScl(const JPADynamicsBlock* self, TVec3f* dst) {
    TVec3f_set(dst, self->mData->mEmitterScl.x, self->mData->mEmitterScl.y, self->mData->mEmitterScl.z);
}

static inline void JPADynamicsBlock_getEmitterTrs(const JPADynamicsBlock* self, TVec3f* dst) {
    TVec3f_set(dst, self->mData->mEmitterTrs.x, self->mData->mEmitterTrs.y, self->mData->mEmitterTrs.z);
}

static inline void JPADynamicsBlock_getEmitterDir(const JPADynamicsBlock* self, TVec3f* dst) {
    TVec3f_set(dst, self->mData->mEmitterDir.x, self->mData->mEmitterDir.y, self->mData->mEmitterDir.z);
}

static inline void JPADynamicsBlock_getEmitterRot(const JPADynamicsBlock* self, TVec3s* dst) {
    TVec3s_set(dst, self->mData->mEmitterRot.x, self->mData->mEmitterRot.y, self->mData->mEmitterRot.z);
}

/* JMath::TRandom_fast_::get */
static inline u32 JPAEmitterWorkData_getRandom(JPAEmitterWorkData* self) {
    return self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
}
u8 fn_800F07FC(JPABaseParticle* self, JPAEmitterWorkData* work); // JPABaseParticle::canCreateChild
void fn_800F2E78(JPAResource* self, JPAEmitterWorkData* work, JPABaseParticle* ptcl); // JPAResource::calc_p
void fn_800F2EEC(JPAResource* self, JPAEmitterWorkData* work, JPABaseParticle* ptcl); // JPAResource::calc_c
void fn_800F2F60(JPAResource* self, JPAEmitterWorkData* work, JPABaseParticle* ptcl); // JPAResource::calcField

/* TVec3f_scale in place, with x and y as a pair */
static inline void TVec3f_scaleSelf(TVec3f* self, f32 scale) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x * scale;
    self->z *= scale;
}

extern void* fn_80086EDC(GlobalObject* object, s16 flag);
void* fn_800E6540(GlobalObject* object, s16 flag) {
    if (object != NULL) {
        fn_80086EDC(object, 0);
        if (flag > 0) {
            dtor_80084580(object);
        }
    }
    return object;
}

void fn_800E6594(JPAEmitterWorkData* work) {
    fn_8005C3E4(25.0f * work->mGlobalPtclSclX, 5);
}

void fn_800E65D0(JPAEmitterWorkData* work) {
    fn_8005C3A4(25.0f * work->mGlobalPtclSclX, 5);
}

void fn_800E660C(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    fn_8005C3E4(ptcl->mParticleScaleX * (25.0f * work->mGlobalPtclSclX), 5);
}

void fn_800E6650(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    fn_8005C3A4(ptcl->mParticleScaleX * (25.0f * work->mGlobalPtclSclX), 5);
}

void fn_800E6694(JPAEmitterWorkData* work) {
    JPABaseEmitter* emitter = work->mEmitter;
    GXColor prm = emitter->mPrmClr;

    prm.r = COLOR_MULTI(prm.r, emitter->mGlobalPrmClr.r);
    prm.g = COLOR_MULTI(prm.g, emitter->mGlobalPrmClr.g);
    prm.b = COLOR_MULTI(prm.b, emitter->mGlobalPrmClr.b);
    prm.a = COLOR_MULTI(prm.a, emitter->mGlobalPrmClr.a);
    fn_8005EBC4(1, prm);
}

void fn_800E6730(JPAEmitterWorkData* work) {
    JPABaseEmitter* emitter = work->mEmitter;
    GXColor env = emitter->mEnvClr;

    env.r = COLOR_MULTI(env.r, emitter->mGlobalEnvClr.r);
    env.g = COLOR_MULTI(env.g, emitter->mGlobalEnvClr.g);
    env.b = COLOR_MULTI(env.b, emitter->mGlobalEnvClr.b);
    fn_8005EBC4(2, env);
}

void fn_800E67B4(JPAEmitterWorkData* work) {
    JPABaseEmitter* emitter = work->mEmitter;
    GXColor prm = emitter->mPrmClr;
    GXColor env = emitter->mEnvClr;

    prm.r = COLOR_MULTI(prm.r, emitter->mGlobalPrmClr.r);
    prm.g = COLOR_MULTI(prm.g, emitter->mGlobalPrmClr.g);
    prm.b = COLOR_MULTI(prm.b, emitter->mGlobalPrmClr.b);
    prm.a = COLOR_MULTI(prm.a, emitter->mGlobalPrmClr.a);
    env.r = COLOR_MULTI(env.r, emitter->mGlobalEnvClr.r);
    env.g = COLOR_MULTI(env.g, emitter->mGlobalEnvClr.g);
    env.b = COLOR_MULTI(env.b, emitter->mGlobalEnvClr.b);
    fn_8005EBC4(1, prm);
    fn_8005EBC4(2, env);
}

void fn_800E68CC(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    JPABaseEmitter* emitter = work->mEmitter;
    GXColor prm = emitter->mPrmClr;
    u8 alpha;

    prm.r = COLOR_MULTI(prm.r, emitter->mGlobalPrmClr.r);
    prm.g = COLOR_MULTI(prm.g, emitter->mGlobalPrmClr.g);
    prm.b = COLOR_MULTI(prm.b, emitter->mGlobalPrmClr.b);
    prm.a = alpha = COLOR_MULTI(prm.a, emitter->mGlobalPrmClr.a);
    prm.a = COLOR_MULTI(alpha, ptcl->mPrmColorAlphaAnm);
    fn_8005EBC4(1, prm);
}

void fn_800E697C(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    JPABaseEmitter* emitter = work->mEmitter;
    GXColor prm = ptcl->mPrmClr;
    u8 alpha;

    prm.r = COLOR_MULTI(prm.r, emitter->mGlobalPrmClr.r);
    prm.g = COLOR_MULTI(prm.g, emitter->mGlobalPrmClr.g);
    prm.b = COLOR_MULTI(prm.b, emitter->mGlobalPrmClr.b);
    prm.a = alpha = COLOR_MULTI(prm.a, emitter->mGlobalPrmClr.a);
    prm.a = COLOR_MULTI(alpha, ptcl->mPrmColorAlphaAnm);
    fn_8005EBC4(1, prm);
}

void fn_800E6A2C(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    u8 alpha;
    JPABaseEmitter* emitter = work->mEmitter;
    GXColor prm = ptcl->mPrmClr;
    GXColor env = ptcl->mEnvClr;

    prm.r = COLOR_MULTI(prm.r, emitter->mGlobalPrmClr.r);
    prm.g = COLOR_MULTI(prm.g, emitter->mGlobalPrmClr.g);
    prm.b = COLOR_MULTI(prm.b, emitter->mGlobalPrmClr.b);
    prm.a = alpha = COLOR_MULTI(prm.a, emitter->mGlobalPrmClr.a);
    prm.a = COLOR_MULTI(alpha, ptcl->mPrmColorAlphaAnm);
    env.r = COLOR_MULTI(env.r, emitter->mGlobalEnvClr.r);
    env.g = COLOR_MULTI(env.g, emitter->mGlobalEnvClr.g);
    env.b = COLOR_MULTI(env.b, emitter->mGlobalEnvClr.b);
    fn_8005EBC4(1, prm);
    fn_8005EBC4(2, env);
}

void fn_800E6B60(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    u8 alpha;
    JPABaseEmitter* emitter = work->mEmitter;
    GXColor prm = emitter->mPrmClr;
    GXColor env = ptcl->mEnvClr;

    prm.r = COLOR_MULTI(prm.r, emitter->mGlobalPrmClr.r);
    prm.g = COLOR_MULTI(prm.g, emitter->mGlobalPrmClr.g);
    prm.b = COLOR_MULTI(prm.b, emitter->mGlobalPrmClr.b);
    prm.a = alpha = COLOR_MULTI(prm.a, emitter->mGlobalPrmClr.a);
    prm.a = COLOR_MULTI(alpha, ptcl->mPrmColorAlphaAnm);
    env.r = COLOR_MULTI(env.r, emitter->mGlobalEnvClr.r);
    env.g = COLOR_MULTI(env.g, emitter->mGlobalEnvClr.g);
    env.b = COLOR_MULTI(env.b, emitter->mGlobalEnvClr.b);
    fn_8005EBC4(1, prm);
    fn_8005EBC4(2, env);
}

void fn_800E6C84(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    JPABaseEmitter* emitter = work->mEmitter;
    GXColor env = ptcl->mEnvClr;

    env.r = COLOR_MULTI(env.r, emitter->mGlobalEnvClr.r);
    env.g = COLOR_MULTI(env.g, emitter->mGlobalEnvClr.g);
    env.b = COLOR_MULTI(env.b, emitter->mGlobalEnvClr.b);
    fn_8005EBC4(2, env);
}

void fn_800E6D08(JPAEmitterWorkData* work) {
    JPABaseShape* shape = work->mResource->mBaseShape;
    s16 keyFrame;

    if (work->mEmitter->mTick < JPABaseShape_getClrAnmMaxFrm(shape)) {
        keyFrame = work->mEmitter->mTick;
    } else {
        keyFrame = JPABaseShape_getClrAnmMaxFrm(shape);
    }
    work->mClrKeyFrame = keyFrame;
}

void fn_800E6D34(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    JPABaseShape* shape = work->mResource->mBaseShape;
    s16 keyFrame;

    if (ptcl->mAge < JPABaseShape_getClrAnmMaxFrm(shape)) {
        keyFrame = ptcl->mAge;
    } else {
        keyFrame = JPABaseShape_getClrAnmMaxFrm(shape);
    }
    work->mClrKeyFrame = keyFrame;
}

void fn_800E6D5C(JPAEmitterWorkData* work) {
    JPABaseShape* shape = work->mResource->mBaseShape;

    work->mClrKeyFrame = work->mEmitter->mTick % (JPABaseShape_getClrAnmMaxFrm(shape) + 1);
}

void fn_800E6D8C(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    JPABaseShape* shape = work->mResource->mBaseShape;
    s32 frame = ptcl->mAge + JPABaseShape_getClrLoopOffset(shape, ptcl->mAnmRandom);
    s32 maxFrm = JPABaseShape_getClrAnmMaxFrm(shape) + 1;

    work->mClrKeyFrame = frame % maxFrm;
}

void fn_800E6DC8(JPAEmitterWorkData* work) {
    JPABaseShape* shape = work->mResource->mBaseShape;
    s32 maxFrm = JPABaseShape_getClrAnmMaxFrm(shape);
    s32 div = work->mEmitter->mTick / maxFrm;
    s32 mod = work->mEmitter->mTick % maxFrm;

    work->mClrKeyFrame = mod + (div & 1) * (maxFrm - mod * 2);
}

void fn_800E6E08(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    JPABaseShape* shape = work->mResource->mBaseShape;
    s32 frame = ptcl->mAge + JPABaseShape_getClrLoopOffset(shape, ptcl->mAnmRandom);
    s32 maxFrm = JPABaseShape_getClrAnmMaxFrm(shape);
    s32 div = frame / maxFrm;
    s32 mod = frame % maxFrm;

    work->mClrKeyFrame = mod + (div & 1) * (maxFrm - mod * 2);
}

void fn_800E6E54(JPAEmitterWorkData* work) {
    work->mClrKeyFrame = 0;
}

void fn_800E6E60(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    JPABaseShape* shape = work->mResource->mBaseShape;
    s32 maxFrm = JPABaseShape_getClrAnmMaxFrm(shape) + 1;
    s32 frame = ptcl->mTime * maxFrm;

    frame += JPABaseShape_getClrLoopOffset(shape, ptcl->mAnmRandom);
    work->mClrKeyFrame = frame % maxFrm;
}

void fn_800E6ED0(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x214) = 0;
}

void fn_800E6EDC(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    JPABaseShape* shape = work->mResource->mBaseShape;
    s32 offset = JPABaseShape_getClrLoopOffset(shape, ptcl->mAnmRandom);
    s32 maxFrm = JPABaseShape_getClrAnmMaxFrm(shape) + 1;

    work->mClrKeyFrame = offset % maxFrm;
}

void fn_800E6F10(JPAEmitterWorkData* work) {
    JPABaseShape_getPrmClr(work->mResource->mBaseShape, work->mClrKeyFrame, &work->mEmitter->mPrmClr);
}

void fn_800E6F50(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    JPABaseShape_getPrmClr(work->mResource->mBaseShape, work->mClrKeyFrame, &ptcl->mPrmClr);
}

void fn_800E6F8C(JPAEmitterWorkData* work) {
    JPABaseShape_getEnvClr(work->mResource->mBaseShape, work->mClrKeyFrame, &work->mEmitter->mEnvClr);
}

void fn_800E6FCC(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    JPABaseShape_getEnvClr(work->mResource->mBaseShape, work->mClrKeyFrame, &ptcl->mEnvClr);
}

void fn_800E7008(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    JPABaseEmitter* emitter = work->mEmitter;

    ptcl->mPrmClr.r = emitter->mPrmClr.r;
    ptcl->mPrmClr.g = emitter->mPrmClr.g;
    ptcl->mPrmClr.b = emitter->mPrmClr.b;
    ptcl->mPrmClr.a = emitter->mPrmClr.a;
    ptcl->mEnvClr.r = emitter->mEnvClr.r;
    ptcl->mEnvClr.g = emitter->mEnvClr.g;
    ptcl->mEnvClr.b = emitter->mEnvClr.b;
    ptcl->mEnvClr.a = emitter->mEnvClr.a;
}

void fn_800E7050(void) {
    fn_8005B6BC(0, 1, 4, 0x3C, 0, 0x7D); /* GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY */
}

void fn_800E7088(void) {
    fn_8005B6BC(0, 1, 4, 0x1E, 0, 0x7D); /* GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY */
}

void fn_800E70C0(void) {
    fn_8005B6BC(0, 0, 0, 0x1E, 0, 0x7D); /* GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY */
}

void fn_800E70F8(JPAEmitterWorkData* work) {
    JPABaseShape* shape = work->mResource->mBaseShape;
    f32 frame = work->mEmitter->mTick;
    f32 centerS = 0.5f * (1.0f + JPABaseShape_getTilingS(shape));
    f32 centerT = 0.5f * (1.0f + JPABaseShape_getTilingT(shape));
    f32 transX = frame * JPABaseShape_getIncTransX(shape) + JPABaseShape_getInitTransX(shape);
    f32 transY = frame * JPABaseShape_getIncTransY(shape) + JPABaseShape_getInitTransY(shape);
    f32 scaleX = frame * JPABaseShape_getIncScaleX(shape) + JPABaseShape_getInitScaleX(shape);
    f32 scaleY = frame * JPABaseShape_getIncScaleY(shape) + JPABaseShape_getInitScaleY(shape);
    s16 angle = frame * JPABaseShape_getIncRot(shape) + JPABaseShape_getInitRot(shape);
    f32 sin = JMASSin(angle);
    f32 cos = JMASCos(angle);
    Mtx mtx;

    mtx[0][0] = scaleX * cos;
    mtx[0][1] = -scaleX * sin;
    mtx[0][2] = 0.0f;
    mtx[0][3] = scaleX * (sin * (centerT + transY) - cos * (centerS + transX)) + centerS;
    mtx[1][0] = scaleY * sin;
    mtx[1][1] = scaleY * cos;
    mtx[1][2] = 0.0f;
    mtx[1][3] = -scaleY * (sin * (centerS + transX) + cos * (centerT + transY)) + centerT;
    mtx[2][0] = 0.0f;
    mtx[2][1] = 0.0f;
    mtx[2][2] = 1.0f;
    mtx[2][3] = 0.0f;
    fn_8005FEC8(mtx, 0x1E, 1); /* GX_TEXMTX0, GX_MTX2x4 */
    fn_8005B6BC(0, 1, 4, 0x1E, FALSE, 0x7D); /* GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_PTIDENTITY */
}

void fn_800E7290(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    JPABaseShape* shape = work->mResource->mBaseShape;
    f32 frame = ptcl->mAge;
    f32 centerS = 0.5f * (1.0f + JPABaseShape_getTilingS(shape));
    f32 centerT = 0.5f * (1.0f + JPABaseShape_getTilingT(shape));
    f32 transX = frame * JPABaseShape_getIncTransX(shape) + JPABaseShape_getInitTransX(shape);
    f32 transY = frame * JPABaseShape_getIncTransY(shape) + JPABaseShape_getInitTransY(shape);
    f32 scaleX = frame * JPABaseShape_getIncScaleX(shape) + JPABaseShape_getInitScaleX(shape);
    f32 scaleY = frame * JPABaseShape_getIncScaleY(shape) + JPABaseShape_getInitScaleY(shape);
    s16 angle = frame * JPABaseShape_getIncRot(shape) + JPABaseShape_getInitRot(shape);
    f32 sin = JMASSin(angle);
    f32 cos = JMASCos(angle);
    Mtx mtx;

    mtx[0][0] = scaleX * cos;
    mtx[0][1] = -scaleX * sin;
    mtx[0][2] = 0.0f;
    mtx[0][3] = scaleX * (sin * (centerT + transY) - cos * (centerS + transX)) + centerS;
    mtx[1][0] = scaleY * sin;
    mtx[1][1] = scaleY * cos;
    mtx[1][2] = 0.0f;
    mtx[1][3] = -scaleY * (sin * (centerS + transX) + cos * (centerT + transY)) + centerT;
    mtx[2][0] = 0.0f;
    mtx[2][1] = 0.0f;
    mtx[2][2] = 1.0f;
    mtx[2][3] = 0.0f;
    fn_8005FEC8(mtx, 0x1E, 1); /* GX_TEXMTX0, GX_MTX2x4 */
}

void fn_800E7400(JPAEmitterWorkData* work) {
    JPABaseShape* shape = work->mResource->mBaseShape;

    fn_80092984(&work->mResMgr->mTextures[work->mResource->mTexIdxTbl[JPABaseShape_getTexIdx(shape)]]->mTexture, 0);
}

void fn_800E7454(JPAEmitterWorkData* work) {
    fn_80092984(&work->mResMgr->mTextures[work->mResource->mTexIdxTbl[work->mEmitter->mTexAnmIdx]]->mTexture, 0);
}

void fn_800E74A4(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    fn_80092984(&work->mResMgr->mTextures[work->mResource->mTexIdxTbl[ptcl->mTexAnmIdx]]->mTexture, 0);
}

void fn_800E74F0(JPAEmitterWorkData* work) {
    u32 maxFrm;
    u32 frame;
    JPABaseEmitter* emitter = work->mEmitter;
    JPABaseShape* shape = work->mResource->mBaseShape;

    maxFrm = JPABaseShape_getTexAnmKeyNum(shape) - 1;
    frame = emitter->mTick;
    if (maxFrm < frame) {
        frame = maxFrm;
    }
    emitter->mTexAnmIdx = JPABaseShape_getTexIdxFromTbl(shape, frame);
}

void fn_800E752C(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    s32 maxFrm;
    s32 frame;
    JPABaseShape* shape = work->mResource->mBaseShape;

    maxFrm = JPABaseShape_getTexAnmKeyNum(shape) - 1;
    frame = ptcl->mAge;
    if (maxFrm < frame) {
        frame = maxFrm;
    }
    ptcl->mTexAnmIdx = JPABaseShape_getTexIdxFromTbl(shape, frame);
}

void fn_800E7564(JPAEmitterWorkData* work) {
    JPABaseEmitter* emitter = work->mEmitter;
    JPABaseShape* shape = work->mResource->mBaseShape;

    emitter->mTexAnmIdx = JPABaseShape_getTexIdxFromTbl(shape, emitter->mTick % JPABaseShape_getTexAnmKeyNum(shape));
}

void fn_800E759C(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    JPABaseShape* shape = work->mResource->mBaseShape;
    s32 frame = ptcl->mAge + JPABaseShape_getTexLoopOffset(shape, ptcl->mAnmRandom);
    s32 maxFrm = JPABaseShape_getTexAnmKeyNum(shape);

    ptcl->mTexAnmIdx = JPABaseShape_getTexIdxFromTbl(shape, frame % maxFrm);
}

void fn_800E75E0(JPAEmitterWorkData* work) {
    JPABaseEmitter* emitter = work->mEmitter;
    JPABaseShape* shape = work->mResource->mBaseShape;
    s32 tick = emitter->mTick;
    s32 maxFrm = JPABaseShape_getTexAnmKeyNum(shape) - 1;
    s32 div = tick / maxFrm;
    s32 mod = tick % maxFrm;

    emitter->mTexAnmIdx = JPABaseShape_getTexIdxFromTbl(shape, mod + (div & 1) * (maxFrm - mod * 2));
}

void fn_800E7630(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    JPABaseShape* shape = work->mResource->mBaseShape;
    s32 frame = ptcl->mAge + JPABaseShape_getTexLoopOffset(shape, ptcl->mAnmRandom);
    s32 maxFrm = JPABaseShape_getTexAnmKeyNum(shape) - 1;
    s32 div = frame / maxFrm;
    s32 mod = frame % maxFrm;

    ptcl->mTexAnmIdx = JPABaseShape_getTexIdxFromTbl(shape, mod + (div & 1) * (maxFrm - mod * 2));
}

void fn_800E768C(JPAEmitterWorkData* work) {
    work->mEmitter->mTexAnmIdx = JPABaseShape_getTexIdx(work->mResource->mBaseShape);
}

void fn_800E76A8(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    JPABaseShape* shape = work->mResource->mBaseShape;
    s32 maxFrm = JPABaseShape_getTexAnmKeyNum(shape);
    s32 frame = (s32)(maxFrm * ptcl->mTime) + JPABaseShape_getTexLoopOffset(shape, ptcl->mAnmRandom);

    ptcl->mTexAnmIdx = JPABaseShape_getTexIdxFromTbl(shape, frame % maxFrm);
}

void fn_800E7720(JPAEmitterWorkData* work) {
    work->mEmitter->mTexAnmIdx = JPABaseShape_getTexIdx(work->mResource->mBaseShape);
}

void fn_800E773C(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    JPABaseShape* shape = work->mResource->mBaseShape;
    s32 offset = JPABaseShape_getTexLoopOffset(shape, ptcl->mAnmRandom);
    s32 maxFrm = JPABaseShape_getTexAnmKeyNum(shape);

    ptcl->mTexAnmIdx = JPABaseShape_getTexIdxFromTbl(shape, offset % maxFrm);
}

void fn_800E7778(JPAEmitterWorkData* work) {
    fn_8005FDF4(work->mPosCamMtx, 0); /* GX_PNMTX0 */
}

void fn_800E77A0(void) {

}

void fn_800E77A4(JPAEmitterWorkData* work, const Mtx mtx) {
    Mtx prjMtx;

    fn_800468F8(work->mPrjMtx, mtx, prjMtx);
    fn_8005FEC8(prjMtx, 0x1E, 0); /* GX_TEXMTX0, GX_MTX3x4 */
}

void fn_800E77DC(JPAEmitterWorkData* work, const Mtx mtx) {
    JPABaseShape* shape = work->mResource->mBaseShape;
    f32 frame = work->mEmitter->mTick;
    f32 centerS = 0.5f * (1.0f + JPABaseShape_getTilingS(shape));
    f32 centerT = 0.5f * (1.0f + JPABaseShape_getTilingT(shape));
    f32 transX = frame * JPABaseShape_getIncTransX(shape) + JPABaseShape_getInitTransX(shape);
    f32 transY = frame * JPABaseShape_getIncTransY(shape) + JPABaseShape_getInitTransY(shape);
    f32 scaleX = frame * JPABaseShape_getIncScaleX(shape) + JPABaseShape_getInitScaleX(shape);
    f32 scaleY = frame * JPABaseShape_getIncScaleY(shape) + JPABaseShape_getInitScaleY(shape);
    s16 angle = frame * JPABaseShape_getIncRot(shape) + JPABaseShape_getInitRot(shape);
    f32 sin = JMASSin(angle);
    f32 cos = JMASCos(angle);
    Mtx texMtx;

    texMtx[0][0] = scaleX * cos;
    texMtx[0][1] = -scaleX * sin;
    texMtx[0][2] = scaleX * (sin * (centerT + transY) - cos * (centerS + transX)) + centerS;
    texMtx[0][3] = 0.0f;
    texMtx[1][0] = scaleY * sin;
    texMtx[1][1] = scaleY * cos;
    texMtx[1][2] = -scaleY * (sin * (centerS + transX) + cos * (centerT + transY)) + centerT;
    texMtx[1][3] = 0.0f;
    texMtx[2][0] = 0.0f;
    texMtx[2][1] = 0.0f;
    texMtx[2][2] = 1.0f;
    texMtx[2][3] = 0.0f;
    fn_800468F8(texMtx, work->mPrjMtx, texMtx);
    fn_800468F8(texMtx, mtx, texMtx);
    fn_8005FEC8(texMtx, 0x1E, 0); /* GX_TEXMTX0, GX_MTX3x4 */
}

void fn_800E7988(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    TVec3f pos;
    Mtx mtx;

    if (!(ptcl->mStatus & 8)) {
        fn_80046E84(work->mPosCamMtx, &ptcl->mPosition, &pos);
        mtx[0][0] = work->mGlobalPtclSclX * ptcl->mParticleScaleX;
        mtx[0][3] = pos.x;
        mtx[1][1] = work->mGlobalPtclSclY * ptcl->mParticleScaleY;
        mtx[1][3] = pos.y;
        mtx[2][2] = 1.0f;
        mtx[2][3] = pos.z;
        mtx[0][1] = mtx[0][2] = mtx[1][0] = mtx[1][2] = mtx[2][0] = mtx[2][1] = 0.0f;
        fn_8005FDF4(mtx, 0); /* GX_PNMTX0 */
        lbl_8049BF00[work->mPrjType](work, mtx);
        fn_8005FC54(lbl_8049BEC0, sizeof(lbl_8049BEC0));
    }
}

void fn_800E7A70(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    TVec3f pos;
    Mtx mtx;
    f32 sinRot;
    f32 cosRot;
    f32 scaleX;
    f32 scaleY;

    if (!(ptcl->mStatus & 8)) {
        fn_80046E84(work->mPosCamMtx, &ptcl->mPosition, &pos);
        sinRot = JMASSin(ptcl->mRotateAngle);
        cosRot = JMASCos(ptcl->mRotateAngle);
        scaleX = work->mGlobalPtclSclX * ptcl->mParticleScaleX;
        scaleY = work->mGlobalPtclSclY * ptcl->mParticleScaleY;
        mtx[0][0] = cosRot * scaleX;
        mtx[0][1] = -sinRot * scaleY;
        mtx[0][3] = pos.x;
        mtx[1][0] = sinRot * scaleX;
        mtx[1][1] = cosRot * scaleY;
        mtx[1][3] = pos.y;
        mtx[2][2] = 1.0f;
        mtx[2][3] = pos.z;
        mtx[0][2] = mtx[1][2] = mtx[2][0] = mtx[2][1] = 0.0f;
        fn_8005FDF4(mtx, 0); /* GX_PNMTX0 */
        lbl_8049BF00[work->mPrjType](work, mtx);
        fn_8005FC54(lbl_8049BEC0, sizeof(lbl_8049BEC0));
    }
}

void fn_800E7B88(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    TVec3f pos;
    Mtx mtx;
    f32 scaleY;

    if (!(ptcl->mStatus & 8)) {
        fn_80046E84(work->mPosCamMtx, &ptcl->mPosition, &pos);
        scaleY = work->mGlobalPtclSclY * ptcl->mParticleScaleY;
        mtx[0][0] = work->mGlobalPtclSclX * ptcl->mParticleScaleX;
        mtx[0][3] = pos.x;
        mtx[1][1] = work->mYBBCamMtx[1][1] * scaleY;
        mtx[1][2] = work->mYBBCamMtx[1][2];
        mtx[1][3] = pos.y;
        mtx[2][1] = work->mYBBCamMtx[2][1] * scaleY;
        mtx[2][2] = work->mYBBCamMtx[2][2];
        mtx[2][3] = pos.z;
        mtx[0][1] = mtx[0][2] = mtx[1][0] = mtx[2][0] = 0.0f;
        fn_8005FDF4(mtx, 0); /* GX_PNMTX0 */
        lbl_8049BF00[work->mPrjType](work, mtx);
        fn_8005FC54(lbl_8049BEC0, sizeof(lbl_8049BEC0));
    }
}

void fn_800E7C84(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    TVec3f pos;
    Mtx mtx;
    f32 sinRot;
    f32 cosRot;
    f32 scaleX;
    f32 scaleY;
    f32 sinX;
    f32 cosY;
    f32 ybbCos;
    f32 ybbSin;

    if (!(ptcl->mStatus & 8)) {
        fn_80046E84(work->mPosCamMtx, &ptcl->mPosition, &pos);
        sinRot = JMASSin(ptcl->mRotateAngle);
        cosRot = JMASCos(ptcl->mRotateAngle);
        scaleX = work->mGlobalPtclSclX * ptcl->mParticleScaleX;
        scaleY = work->mGlobalPtclSclY * ptcl->mParticleScaleY;
        sinX = sinRot * scaleX;
        cosY = cosRot * scaleY;
        ybbCos = work->mYBBCamMtx[1][1];
        ybbSin = work->mYBBCamMtx[2][1];
        mtx[0][0] = cosRot * scaleX;
        mtx[0][1] = -sinRot * scaleY;
        mtx[0][2] = 0.0f;
        mtx[0][3] = pos.x;
        mtx[1][0] = sinX * ybbCos;
        mtx[1][1] = cosY * ybbCos;
        mtx[1][2] = -ybbSin;
        mtx[1][3] = pos.y;
        mtx[2][0] = sinX * ybbSin;
        mtx[2][1] = cosY * ybbSin;
        mtx[2][2] = ybbCos;
        mtx[2][3] = pos.z;
        fn_8005FDF4(mtx, 0); /* GX_PNMTX0 */
        lbl_8049BF00[work->mPrjType](work, mtx);
        fn_8005FC54(lbl_8049BEC0, sizeof(lbl_8049BEC0));
    }
}

void fn_800E7DB4(JPAEmitterWorkData* work, JPABaseParticle* __restrict ptcl, TVec3f* __restrict dir) {
    dir->x = ptcl->mVelocity.x;
    dir->y = ptcl->mVelocity.y;
    dir->z = ptcl->mVelocity.z;
}

void fn_800E7DD0(JPAEmitterWorkData* work, JPABaseParticle* __restrict ptcl, TVec3f* __restrict dir) {
    dir->x = ptcl->mLocalPosition.x;
    dir->y = ptcl->mLocalPosition.y;
    dir->z = ptcl->mLocalPosition.z;
}

void fn_800E7DEC(JPAEmitterWorkData* work, JPABaseParticle* __restrict ptcl, TVec3f* __restrict dir) {
    dir->x = ptcl->mLocalPosition.x;
    dir->y = ptcl->mLocalPosition.y;
    dir->z = ptcl->mLocalPosition.z;
    dir->x = -dir->x;
    dir->y = -dir->y;
    dir->z = -dir->z;
}

void fn_800E7E20(JPAEmitterWorkData* __restrict work, JPABaseParticle* ptcl, TVec3f* __restrict dir) {
    dir->x = work->mGlobalEmtrDir.x;
    dir->y = work->mGlobalEmtrDir.y;
    dir->z = work->mGlobalEmtrDir.z;
}

void fn_800E7E3C(JPAEmitterWorkData* work, JPABaseParticle* ptcl, TVec3f* dir) {
    TVec3f pos;
    JPANode* prev;

    pos.x = ptcl->mPosition.x;
    pos.y = ptcl->mPosition.y;
    pos.z = ptcl->mPosition.z;
    prev = work->mCurNode->mPrev;
    if (prev != NULL) {
        dir->x = prev->mObject.mPosition.x;
        dir->y = prev->mObject.mPosition.y;
        dir->z = prev->mObject.mPosition.z;
    } else {
        fn_800EBA08(work->mEmitter, dir);
    }
    TVec3f_sub(dir, &pos);
}

void fn_800E7ED4(Mtx dst, f32 sin, f32 cos) {
    dst[0][0] = cos;
    dst[0][1] = 0.0f;
    dst[0][2] = -sin;
    dst[0][3] = 0.0f;
    dst[1][0] = 0.0f;
    dst[1][1] = 1.0f;
    dst[1][2] = 0.0f;
    dst[1][3] = 0.0f;
    dst[2][0] = sin;
    dst[2][1] = 0.0f;
    dst[2][2] = cos;
    dst[2][3] = 0.0f;
}

void fn_800E7F14(Mtx dst, f32 sin, f32 cos) {
    dst[0][0] = 1.0f;
    dst[0][1] = 0.0f;
    dst[0][2] = 0.0f;
    dst[0][3] = 0.0f;
    dst[1][0] = 0.0f;
    dst[1][1] = cos;
    dst[1][2] = -sin;
    dst[1][3] = 0.0f;
    dst[2][0] = 0.0f;
    dst[2][1] = sin;
    dst[2][2] = cos;
    dst[2][3] = 0.0f;
}

void fn_800E7F54(Mtx dst, f32 sin, f32 cos) {
    dst[0][0] = cos;
    dst[0][1] = -sin;
    dst[0][2] = 0.0f;
    dst[0][3] = 0.0f;
    dst[1][0] = sin;
    dst[1][1] = cos;
    dst[1][2] = 0.0f;
    dst[1][3] = 0.0f;
    dst[2][0] = 0.0f;
    dst[2][1] = 0.0f;
    dst[2][2] = 1.0f;
    dst[2][3] = 0.0f;
}

void fn_800E7F94(Mtx dst, f32 sin, f32 cos) {
    f32 a = 0.333333f * (1.0f - cos);
    f32 b = a + 0.57735f * sin;
    f32 c = a - 0.57735f * sin;

    a += cos;
    dst[0][0] = a;
    dst[0][1] = c;
    dst[0][2] = b;
    dst[0][3] = 0.0f;
    dst[1][0] = b;
    dst[1][1] = a;
    dst[1][2] = c;
    dst[1][3] = 0.0f;
    dst[2][0] = c;
    dst[2][1] = b;
    dst[2][2] = a;
    dst[2][3] = 0.0f;
}

void fn_800E7FF0(Mtx mtx, f32 scaleX, f32 scaleY) {
    mtx[0][0] *= scaleX;
    mtx[1][0] *= scaleX;
    mtx[2][0] *= scaleX;
    mtx[0][1] *= scaleY;
    mtx[1][1] *= scaleY;
    mtx[2][1] *= scaleY;
}

void fn_800E803C(Mtx mtx, f32 scaleX, f32 scaleY) {
    mtx[0][0] *= scaleX;
    mtx[1][0] *= scaleX;
    mtx[2][0] *= scaleX;
    mtx[0][2] *= scaleY;
    mtx[1][2] *= scaleY;
    mtx[2][2] *= scaleY;
}

void fn_800E8088(Mtx mtx, f32 scaleX, f32 scaleY) {
    mtx[0][0] *= scaleX;
    mtx[1][0] *= scaleX;
    mtx[2][0] *= scaleX;
    mtx[0][1] *= scaleY;
    mtx[1][1] *= scaleY;
    mtx[2][1] *= scaleY;
    mtx[0][2] *= scaleX;
    mtx[1][2] *= scaleX;
    mtx[2][2] *= scaleX;
}

void fn_800E80F8(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    Mtx mtx;
    TVec3f dir;
    TVec3f side;
    f32 scaleX;
    f32 scaleY;

    if (!(ptcl->mStatus & 8)) {
        lbl_8049BF0C[work->mDirType](work, ptcl, &dir);
        if (!(TVec3f_squared(&dir) <= 32.0f * lbl_80539D44[0])) {
            TVec3f_normalize(&dir);
            fn_800470F4(&ptcl->mAxis, &dir, &side); /* PSVECCrossProduct */
            if (!(TVec3f_squared(&side) <= 32.0f * lbl_80539D44[0])) {
                TVec3f_normalize(&side);
                fn_800470F4(&dir, &side, &ptcl->mAxis);
                TVec3f_normalize(&ptcl->mAxis);
                scaleX = work->mGlobalPtclSclX * ptcl->mParticleScaleX;
                scaleY = work->mGlobalPtclSclY * ptcl->mParticleScaleY;
                mtx[0][0] = ptcl->mAxis.x;
                mtx[0][1] = dir.x;
                mtx[0][2] = side.x;
                mtx[0][3] = ptcl->mPosition.x;
                mtx[1][0] = ptcl->mAxis.y;
                mtx[1][1] = dir.y;
                mtx[1][2] = side.y;
                mtx[1][3] = ptcl->mPosition.y;
                mtx[2][0] = ptcl->mAxis.z;
                mtx[2][1] = dir.z;
                mtx[2][2] = side.z;
                mtx[2][3] = ptcl->mPosition.z;
                lbl_8049BF34[work->mPlaneType](mtx, scaleX, scaleY);
                fn_800468F8(work->mPosCamMtx, mtx, mtx);
                fn_8005FDF4(mtx, 0); /* GX_PNMTX0 */
                lbl_8049BF00[work->mPrjType](work, mtx);
                fn_8005FC54(lbl_80539E60[work->mDLType], sizeof(lbl_8049BEC0));
            }
        }
    }
}

void fn_800470F4(const TVec3f* a, const TVec3f* b, TVec3f* axb);
void fn_800E88A4(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    Mtx mtx;
    TVec3f dir;
    TVec3f axis;
    TVec3f pos;
    f32 scaleX;
    f32 scaleY;

    if (!(ptcl->mStatus & 8)) {
        lbl_8049BF0C[work->mDirType](work, ptcl, &dir);
        TVec3f_set(&axis, work->mPosCamMtx[2][0], work->mPosCamMtx[2][1], work->mPosCamMtx[2][2]);
        fn_800470F4(&dir, &axis, &dir); /* PSVECCrossProduct */
        if (!(TVec3f_squared(&dir) <= 32.0f * lbl_80539D44[0])) {
            TVec3f_normalize(&dir);
            fn_80046ED8(work->mPosCamMtx, &dir, &dir);
            fn_80046E84(work->mPosCamMtx, &ptcl->mPosition, &pos);
            scaleX = work->mGlobalPtclSclX * ptcl->mParticleScaleX;
            scaleY = work->mGlobalPtclSclY * ptcl->mParticleScaleY;
            mtx[0][0] = dir.x * scaleX;
            mtx[0][1] = -dir.y * scaleY;
            mtx[0][3] = pos.x;
            mtx[1][0] = dir.y * scaleX;
            mtx[1][1] = dir.x * scaleY;
            mtx[1][3] = pos.y;
            mtx[2][2] = 1.0f;
            mtx[2][3] = pos.z;
            mtx[0][2] = mtx[2][0] = mtx[2][1] = 0.0f; /* [1][2] is never set */
            fn_8005FDF4(mtx, 0); /* GX_PNMTX0 */
            lbl_8049BF00[work->mPrjType](work, mtx);
            fn_8005FC54(lbl_8049BEC0, sizeof(lbl_8049BEC0));
        }
    }
}

void fn_800E8AC4(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    Mtx mtx;
    f32 sinRot;
    f32 cosRot;
    f32 scaleX;
    f32 scaleY;

    if (!(ptcl->mStatus & 8)) {
        sinRot = JMASSin(ptcl->mRotateAngle);
        cosRot = JMASCos(ptcl->mRotateAngle);
        scaleX = work->mGlobalPtclSclX * ptcl->mParticleScaleX;
        scaleY = work->mGlobalPtclSclY * ptcl->mParticleScaleY;
        lbl_8049BF20[work->mRotType](mtx, sinRot, cosRot);
        lbl_8049BF34[work->mPlaneType](mtx, scaleX, scaleY);
        mtx[0][3] = ptcl->mPosition.x;
        mtx[1][3] = ptcl->mPosition.y;
        mtx[2][3] = ptcl->mPosition.z;
        fn_800468F8(work->mPosCamMtx, mtx, mtx);
        fn_8005FDF4(mtx, 0); /* GX_PNMTX0 */
        lbl_8049BF00[work->mPrjType](work, mtx);
        fn_8005FC54(lbl_80539E60[work->mDLType], sizeof(lbl_8049BEC0));
    }
}

void fn_800E8C14(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    if (!(ptcl->mStatus & 8)) {
        fn_8005A464(9, 1);       /* GX_VA_POS, GX_DIRECT */
        fn_8005A464(13, 1);      /* GX_VA_TEX0, GX_DIRECT */
        fn_8005C24C(0xB8, 1, 1); /* GX_POINTS, GX_VTXFMT1 */
        GXPosition3f32(ptcl->mPosition.x, ptcl->mPosition.y, ptcl->mPosition.z);
        GXTexCoord2f32(0.0f, 0.0f);
        fn_8005A464(9, 2);       /* GX_VA_POS, GX_INDEX8 */
        fn_8005A464(13, 2);      /* GX_VA_TEX0, GX_INDEX8 */
    }
}

void fn_800E8CB0(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    TVec3f start;
    TVec3f end;
    f32 squared;
    f32 length;

    if (!(ptcl->mStatus & 8)) {
        *(__vec2x32float__*)&start.x = *(const __vec2x32float__*)&ptcl->mPosition.x;
        start.z = ptcl->mPosition.z;
        TVec3f_set(&end, ptcl->mVelocity.x, ptcl->mVelocity.y, ptcl->mVelocity.z);
        if (!(TVec3f_squared(&end) <= 32.0f * lbl_80539D44[0])) {
            length = work->mGlobalPtclSclY * (25.0f * ptcl->mParticleScaleY);
            squared = TVec3f_squared(&end);
            if (!(squared <= 32.0f * lbl_80539D44[0])) {
                TVec3f_scale(&end, &end, TUtil_invSqrt(squared) * length);
            }
            TVec3f_subTo(&end, &start, &end);
            fn_8005A464(9, 1);  /* GX_VA_POS, GX_DIRECT */
            fn_8005A464(13, 1); /* GX_VA_TEX0, GX_DIRECT */
            fn_8005C24C(0xA8, 1, 2); /* GX_LINES, GX_VTXFMT1 */
            GXPosition3f32(start.x, start.y, start.z);
            GXTexCoord2f32(0.0f, 0.0f);
            GXPosition3f32(end.x, end.y, end.z);
            GXTexCoord2f32(0.0f, 1.0f);
            fn_8005A464(9, 2);  /* GX_INDEX8 */
            fn_8005A464(13, 2);
        }
    }
}

s32 fn_800E8E58(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 4);
}

s32 fn_800E8E60(s32 *arg0) {
    return *arg0;
}

#pragma cplusplus on
extern "C" void fn_800E9EA4(JPAEmitterWorkData* work) {
    JPABaseEmitter* emitter = work->mEmitter;

    if (emitter->mEmitterCallBack != NULL) {
        emitter->mEmitterCallBack->draw(emitter);
    }
}

#pragma cplusplus on
extern "C" void fn_800E9EE0(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    JPABaseEmitter* emitter = work->mEmitter;

    if (emitter->mParticleCallBack != NULL) {
        emitter->mParticleCallBack->draw(emitter, ptcl);
    }
}
#pragma cplusplus reset

#pragma cplusplus reset

void fn_800E9F24(void) {

}

void* fn_80083868(u32 size, int alignment, struct JKRHeap* heap);
void fn_800E9F28(GXColor** table, const JPAClrAnmKeyData* keys, u8 keyNum, s16 maxFrm, struct JKRHeap* heap) {
    GXColor* colors = (GXColor*)fn_80083868((maxFrm + 1) * sizeof(GXColor), 4, heap);
    f32 rStep, gStep, bStep, aStep;
    f32 r, g, b, a;
    s32 key = 0;
    s16 i;

    rStep = gStep = bStep = aStep = 0.0f;
    r = keys[0].mColor.r;
    g = keys[0].mColor.g;
    b = keys[0].mColor.b;
    a = keys[0].mColor.a;

    for (i = 0; i < maxFrm + 1; i++) {
        if (i == keys[key].mFrame) {
            r = keys[key].mColor.r;
            g = keys[key].mColor.g;
            b = keys[key].mColor.b;
            a = keys[key].mColor.a;
            GXColor_set(&colors[i], keys[key].mColor.r, keys[key].mColor.g, keys[key].mColor.b, keys[key].mColor.a);
            key++;
            if (key < keyNum) {
                f32 rate = 1.0f / (keys[key].mFrame - keys[key - 1].mFrame);
                rStep = rate * (keys[key].mColor.r - r);
                gStep = rate * (keys[key].mColor.g - g);
                bStep = rate * (keys[key].mColor.b - b);
                aStep = rate * (keys[key].mColor.a - a);
            } else {
                rStep = gStep = bStep = aStep = 0.0f;
            }
        } else {
            r += rStep;
            g += gStep;
            b += bStep;
            a += aStep;
            colors[i].r = r;
            colors[i].g = g;
            colors[i].b = b;
            colors[i].a = a;
        }
    }

    *table = colors;
}

void fn_800E9F28(GXColor** table, const JPAClrAnmKeyData* keys, u8 keyNum, s16 maxFrm, struct JKRHeap* heap);
JPABaseShape* fn_800EA1AC(JPABaseShape* self, const u8* data, struct JKRHeap* heap) {
    self->mData = (const JPABaseShapeData*)data;

    if (self->mData->mFlags & 0x1000000) {
        self->mTexCrdMtxAnm = (const JPATexCrdMtxAnmData*)(data + sizeof(JPABaseShapeData));
    } else {
        self->mTexCrdMtxAnm = NULL;
    }

    if (self->mData->mTexFlags & 0x1) {
        u32 offset = sizeof(JPABaseShapeData);
        if (self->mData->mFlags & 0x1000000) {
            offset += 0x28;
        }
        self->mTexIdxAnimTbl = data + offset;
    } else {
        self->mTexIdxAnimTbl = NULL;
    }

    if (self->mData->mClrFlags & 0x2) {
        fn_800E9F28(&self->mPrmClrAnmTbl, (const JPAClrAnmKeyData*)(data + self->mData->mPrmClrAnmOffset),
                    self->mData->mPrmClrKeyNum, self->mData->mClrAnmMaxFrm, heap);
    } else {
        self->mPrmClrAnmTbl = NULL;
    }

    if (self->mData->mClrFlags & 0x8) {
        fn_800E9F28(&self->mEnvClrAnmTbl, (const JPAClrAnmKeyData*)(data + self->mData->mEnvClrAnmOffset),
                    self->mData->mEnvClrKeyNum, self->mData->mClrAnmMaxFrm, heap);
    } else {
        self->mEnvClrAnmTbl = NULL;
    }

    return self;
}

/* fn_800F2388 (JPAResource) is in another file in the original: drop auto_inline off once this file is split. */
#pragma auto_inline off
void fn_800EA2C0(JPABaseShape* self, JPAEmitterWorkData* work) {
    const s32* colorArg = JPABaseShape_getTevColorArg(self);
    const s32* alphaArg = JPABaseShape_getTevAlphaArg(self);

    fn_8005F48C(JPABaseShape_getBlendMode(self), JPABaseShape_getBlendSrc(self), JPABaseShape_getBlendDst(self),
                JPABaseShape_getLogicOp(self));
    fn_8005F538(JPABaseShape_getZEnable(self), JPABaseShape_getZCmp(self), JPABaseShape_getZUpd(self));
    fn_8005EEB0(JPABaseShape_getAlphaCmp0(self), JPABaseShape_getAlphaRef0(self), JPABaseShape_getAlphaOp(self),
                JPABaseShape_getAlphaCmp1(self), JPABaseShape_getAlphaRef1(self));
    fn_8005EA6C(0, colorArg[0], colorArg[1], colorArg[2], colorArg[3]);
    fn_8005EAB0(0, alphaArg[0], alphaArg[1], alphaArg[2], alphaArg[3]);
    fn_8005E8DC(0);
    fn_8005E8DC(1);
    fn_8005F56C(JPABaseShape_getZCompLoc(self));
}
#pragma auto_inline reset

void fn_800EA400(JPAEmitterWorkData* work) {
    JPABaseEmitter* emitter = work->mEmitter;
    JPAChildShape* shape = work->mResource->mChildShape;
    GXColor prm;
    GXColor env;

    GXColor_copy(&prm, &shape->mData->mPrmClr);
    GXColor_copy(&env, &shape->mData->mEnvClr);
    prm.r = COLOR_MULTI(prm.r, emitter->mGlobalPrmClr.r);
    prm.g = COLOR_MULTI(prm.g, emitter->mGlobalPrmClr.g);
    prm.b = COLOR_MULTI(prm.b, emitter->mGlobalPrmClr.b);
    prm.a = COLOR_MULTI(prm.a, emitter->mGlobalPrmClr.a);
    env.r = COLOR_MULTI(env.r, emitter->mGlobalEnvClr.r);
    env.g = COLOR_MULTI(env.g, emitter->mGlobalEnvClr.g);
    env.b = COLOR_MULTI(env.b, emitter->mGlobalEnvClr.b);
    fn_8005EBC4(1, prm);
    fn_8005EBC4(2, env);
}

void fn_800EA528(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    ptcl->mPrmColorAlphaAnm = 255.0f * (1.0f - ptcl->mTime);
}

void fn_800EA554(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    ptcl->mParticleScaleX = ptcl->mScaleOut * (1.0f - ptcl->mTime);
    ptcl->mParticleScaleY = ptcl->unk_0x6C * (1.0f - ptcl->mTime);
}

/* JPAChildShape::JPAChildShape */
JPAChildShape* fn_800EA584(JPAChildShape* self, const JPAChildShapeData* data) {
    self->mData = (JPAChildShapeData*)data;
    return self;
}

void fn_800EA58C(JPAEmitterWorkData* work) {
    f32 z;
    f32 y;
    f32 x;

    work->mVolumePos.x = work->mVolumePos.y = work->mVolumePos.z = 0.0f;
    z = JPABaseEmitter_getRandomF(work->mEmitter) - 0.5f;
    y = JPABaseEmitter_getRandomF(work->mEmitter) - 0.5f;
    x = JPABaseEmitter_getRandomF(work->mEmitter) - 0.5f;
    TVec3f_set(&work->mVelOmni, x, y, z);
    TVec3f_set(&work->mVelAxis, work->mVelOmni.x, 0.0f, work->mVelOmni.z);
}

void fn_800EA668(JPAEmitterWorkData* work) {
    if (work->mEmitter->mResource->mDynamicsBlock->mData->mFlags & 2) {
        TVec3f_set(&work->mVolumePos, 0.0f, 0.0f,
                   work->mVolumeSize * ((f32)work->mVolumeEmitIdx / ((f32)work->mCreateNumber - 1.0f) - 0.5f));
        work->mVolumeEmitIdx++;
    } else {
        TVec3f_set(&work->mVolumePos, 0.0f, 0.0f, work->mVolumeSize * JPABaseEmitter_getRandomZH(work->mEmitter));
    }
    TVec3f_set(&work->mVelOmni, 0.0f, 0.0f, work->mVolumePos.z * work->mPublicScale.z);
    TVec3f_set(&work->mVelAxis, 0.0f, 0.0f, work->mVolumePos.z);
}

void fn_800EA784(JPAEmitterWorkData* work) {
    s16 theta;
    f32 rad;

    if (work->mEmitter->mResource->mDynamicsBlock->mData->mFlags & 2) {
        s16 angle = (work->mVolumeEmitIdx << 16) / work->mCreateNumber;
        theta = angle * work->mVolumeSweep;
        work->mVolumeEmitIdx++;
    } else {
        theta = work->mVolumeSweep * JPABaseEmitter_getRandomSS(work->mEmitter);
    }
    rad = JPABaseEmitter_getRandomF(work->mEmitter);
    if (work->mEmitter->mResource->mDynamicsBlock->mData->mFlags & 1) {
        rad = 1.0f - rad * rad;
    }
    rad = work->mVolumeSize * (work->mVolumeMinRad + rad * (1.0f - work->mVolumeMinRad));
    TVec3f_set(&work->mVolumePos, rad * JMASSin(theta), 0.0f, rad * JMASCos(theta));
    TVec3f_mul(&work->mVelOmni, &work->mVolumePos, &work->mPublicScale);
    TVec3f_set(&work->mVelAxis, work->mVolumePos.x, 0.0f, work->mVolumePos.z);
}

void fn_800EA928(JPAEmitterWorkData* work) {
    TVec3f_set(&work->mVolumePos, work->mVolumeSize * JPABaseEmitter_getRandomZH(work->mEmitter),
               work->mVolumeSize * JPABaseEmitter_getRandomZH(work->mEmitter),
               work->mVolumeSize * JPABaseEmitter_getRandomZH(work->mEmitter));
    TVec3f_mul(&work->mVelOmni, &work->mVolumePos, &work->mPublicScale);
    TVec3f_set(&work->mVelAxis, work->mVolumePos.x, 0.0f, work->mVolumePos.z);
}

void fn_800EAA30(JPAEmitterWorkData* work) {
    s16 phi;
    s16 theta;
    f32 rad;

    if (work->mEmitter->mResource->mDynamicsBlock->mData->mFlags & 2) {
        u16 angle = (work->mVolumeEmitAngleCount << 16) / (work->mVolumeEmitAngleMax - 1);
        phi = (u16)((work->mDivNumCount << 15) / (work->mDivNum - 1) + 0x4000);
        theta = angle * work->mVolumeSweep + 32768.0f;
        work->mVolumeEmitAngleCount++;
        if (work->mVolumeEmitAngleCount == work->mVolumeEmitAngleMax) {
            work->mVolumeEmitAngleCount = 0;
            work->mDivNumCount++;
            if (work->mDivNumCount * 2 < work->mDivNum) {
                work->mVolumeEmitAngleMax =
                    work->mVolumeEmitAngleMax != 1 ? work->mVolumeEmitAngleMax + 4 : work->mVolumeEmitAngleMax + 3;
            } else {
                work->mVolumeEmitAngleMax = work->mVolumeEmitAngleMax != 4 ? work->mVolumeEmitAngleMax - 4 : 1;
            }
        }
    } else {
        phi = JPABaseEmitter_getRandomSS(work->mEmitter) >> 1;
        theta = work->mVolumeSweep * JPABaseEmitter_getRandomSS(work->mEmitter);
    }
    rad = JPABaseEmitter_getRandomF(work->mEmitter);
    if (work->mEmitter->mResource->mDynamicsBlock->mData->mFlags & 1) {
        rad = 1.0f - rad * rad * rad;
    }
    rad = work->mVolumeSize * (work->mVolumeMinRad + rad * (1.0f - work->mVolumeMinRad));
    TVec3f_set(&work->mVolumePos, rad * JMASCos(phi) * JMASSin(theta), -rad * JMASSin(phi),
               rad * JMASCos(phi) * JMASCos(theta));
    TVec3f_mul(&work->mVelOmni, &work->mVolumePos, &work->mPublicScale);
    TVec3f_set(&work->mVelAxis, work->mVolumePos.x, 0.0f, work->mVolumePos.z);
}

void fn_800EACAC(JPAEmitterWorkData* work) {
    s16 theta = work->mVolumeSweep * JPABaseEmitter_getRandomSS(work->mEmitter);
    f32 rad = JPABaseEmitter_getRandomF(work->mEmitter);

    if (work->mEmitter->mResource->mDynamicsBlock->mData->mFlags & 1) {
        rad = 1.0f - rad * rad;
    }
    rad = work->mVolumeSize * (work->mVolumeMinRad + rad * (1.0f - work->mVolumeMinRad));
    TVec3f_set(&work->mVolumePos, rad * JMASSin(theta), work->mVolumeSize * JPABaseEmitter_getRandomRF(work->mEmitter),
               rad * JMASCos(theta));
    TVec3f_mul(&work->mVelOmni, &work->mVolumePos, &work->mPublicScale);
    TVec3f_set(&work->mVelAxis, work->mVolumePos.x, 0.0f, work->mVolumePos.z);
}

void fn_800EAE20(JPAEmitterWorkData* work) {
    s16 theta = work->mVolumeSweep * JPABaseEmitter_getRandomSS(work->mEmitter);
    s16 phi = JPABaseEmitter_getRandomSS(work->mEmitter);
    f32 rad = work->mVolumeSize * work->mVolumeMinRad;

    TVec3f_set(&work->mVelAxis, rad * JMASSin(theta) * JMASCos(phi), rad * JMASSin(phi),
               rad * JMASCos(theta) * JMASCos(phi));
    TVec3f_set(&work->mVolumePos, work->mVelAxis.x + work->mVolumeSize * JMASSin(theta), work->mVelAxis.y,
               work->mVelAxis.z + work->mVolumeSize * JMASCos(theta));
    TVec3f_mul(&work->mVelOmni, &work->mVolumePos, &work->mPublicScale);
}

JPADynamicsBlock* fn_800EAF38(JPADynamicsBlock* self, const JPADynamicsBlockData* data) {
    self->mData = data;
    fn_800EAF6C(self);
    return self;
}

void fn_800EAF6C(JPADynamicsBlock* self) {
    switch (JPADynamicsBlock_getVolumeType(self)) {
        case VOL_Cube:
            self->mCalcVolumeFunc = fn_800EA928;
            break;
        case VOL_Sphere:
            self->mCalcVolumeFunc = fn_800EAA30;
            break;
        case VOL_Cylinder:
            self->mCalcVolumeFunc = fn_800EACAC;
            break;
        case VOL_Torus:
            self->mCalcVolumeFunc = fn_800EAE20;
            break;
        case VOL_Point:
            self->mCalcVolumeFunc = fn_800EA58C;
            break;
        case VOL_Circle:
            self->mCalcVolumeFunc = fn_800EA784;
            break;
        case VOL_Line:
            self->mCalcVolumeFunc = fn_800EA668;
            break;
    }
}

JPABaseParticle* fn_800EB5A0(JPABaseEmitter* self);
void fn_800EB008(JPADynamicsBlock* self, JPAEmitterWorkData* work) {
    if (JPABaseEmitter_checkStatus(work->mEmitter, 0x20)) {
        s32 createNum;
        s32 i;

        if (work->mEmitter->mResource->mDynamicsBlock->mData->mFlags & 2) {
            createNum = JPADynamicsBlock_getVolumeType(self) == VOL_Sphere
                            ? 4 * JPADynamicsBlock_getDivNumber(self) * JPADynamicsBlock_getDivNumber(self) + 2
                            : JPADynamicsBlock_getDivNumber(self);
            work->mVolumeEmitIdx = 0;
        } else {
            f32 emitNum = work->mEmitter->mRate *
                          (self->mData->mRateRndm * JPABaseEmitter_getRandomRF(work->mEmitter) + 1.0f);

            createNum = work->mEmitter->mEmitCount += emitNum;
            work->mEmitter->mEmitCount -= createNum;
            if (JPABaseEmitter_checkStatus(work->mEmitter, 0x10) && 0.0f < emitNum && emitNum < 1.0f) {
                createNum = 1;
            }
        }
        work->mCreateNumber = createNum;
        if (JPABaseEmitter_checkStatus(work->mEmitter, 1)) {
            createNum = 0;
        }
        for (i = createNum; i > 0; i--) {
            if (fn_800EB5A0(work->mEmitter) == NULL) {
                break;
            }
        }
    }
    if (++work->mEmitter->mRateStepTimer >= work->mEmitter->mRateStep + 1) {
        work->mEmitter->mRateStepTimer -= work->mEmitter->mRateStep + 1;
        JPABaseEmitter_setStatus(work->mEmitter, 0x20);
    } else {
        JPABaseEmitter_clearStatus(work->mEmitter, 0x20);
    }
    JPABaseEmitter_clearStatus(work->mEmitter, 0x10);
}

extern u8 lbl_80498978[];
void* fn_800EB208(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_80498978;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_800EB250(JPABaseEmitter* self, JPAEmitterManager* manager, JPAResource* resource) {
    self->mManager = manager;
    self->mResource = resource;
    JPADynamicsBlock_getEmitterScl(JPAResource_getDyn(self->mResource), &self->mLocalScl);
    JPADynamicsBlock_getEmitterTrs(JPAResource_getDyn(self->mResource), &self->mLocalTrans);
    JPADynamicsBlock_getEmitterDir(JPAResource_getDyn(self->mResource), &self->mLocalDir);
    TVec3f_normalize(&self->mLocalDir);
    JPADynamicsBlock_getEmitterRot(JPAResource_getDyn(self->mResource), &self->mLocalRot);
    self->mMaxFrame = JPAResource_getDyn(self->mResource)->mData->mMaxFrame;
    self->mLifeTime = JPAResource_getDyn(self->mResource)->mData->mLifeTime;
    self->mVolumeSize = JPAResource_getDyn(self->mResource)->mData->mVolumeSize;
    self->mRate = JPAResource_getDyn(self->mResource)->mData->mRate;
    self->mRateStep = JPAResource_getDyn(self->mResource)->mData->mRateStep;
    self->mVolumeSweep = JPAResource_getDyn(self->mResource)->mData->mVolumeSweep;
    self->mVolumeMinRad = JPAResource_getDyn(self->mResource)->mData->mVolumeMinRad;
    self->mAwayFromCenterSpeed = JPAResource_getDyn(self->mResource)->mData->mInitialVelOmni;
    self->mAwayFromAxisSpeed = JPAResource_getDyn(self->mResource)->mData->mInitialVelAxis;
    self->mDirSpeed = JPAResource_getDyn(self->mResource)->mData->mInitialVelDir;
    self->mSpread = JPAResource_getDyn(self->mResource)->mData->mSpread;
    self->mRndmDirSpeed = JPAResource_getDyn(self->mResource)->mData->mInitialVelRndm;
    self->mAirResist = JPAResource_getDyn(self->mResource)->mData->mAirResist;
    self->mRandomSeed = JPAEmitterWorkData_getRandom(self->mManager->mWorkData);
    fn_80046898(self->mGlobalRot);
    TVec3f_set(&self->mGlobalScl, 1.0f, 1.0f, 1.0f);
    TVec3f_zero(&self->mGlobalTrans);
    self->mGlobalPtclSclX = 1.0f;
    self->mGlobalPtclSclY = 1.0f;
    self->mGlobalPrmClr.r = self->mGlobalPrmClr.g = self->mGlobalPrmClr.b = self->mGlobalPrmClr.a =
        self->mGlobalEnvClr.r = self->mGlobalEnvClr.g = self->mGlobalEnvClr.b = self->mGlobalEnvClr.a = 0xFF;
    GXColor_copy(&self->mPrmClr, &resource->mBaseShape->mData->mPrmClr);
    GXColor_copy(&self->mEnvClr, &resource->mBaseShape->mData->mEnvClr);
    self->mUserWork = 0;
    self->mScaleOut = 1.0f;
    self->mEmitCount = 0.0f;
    self->mStatus = 0x30;
    self->mDrawTimes = 1;
    self->mTick = 0;
    self->mWaitTime = 0;
    self->mRateStepTimer = 0;
    self->mTexAnmIdx = 0;
}

void fn_800EF368(JPABaseParticle* self, JPAEmitterWorkData* work);
JPABaseParticle* fn_800EB5A0(JPABaseEmitter* self) {
    if (self->mPtclFreeList->mNum != 0) {
        JPANode* node = JPAList_pop_front(self->mPtclFreeList);

        JPAList_push_front(&self->mAlivePtclBase, node);
        self->mResource->mDynamicsBlock->mCalcVolumeFunc(self->mManager->mWorkData);
        fn_800EF368(&node->mObject, self->mManager->mWorkData);
        return &node->mObject;
    }
    return NULL;
}

/* fn_800F0310 (JPABaseParticle) is in another file in the original: drop auto_inline off once this file is split. */
#pragma auto_inline off
JPABaseParticle* fn_800EB6BC(JPABaseEmitter* self, JPABaseParticle* parent) {
    if (self->mPtclFreeList->mNum != 0) {
        JPANode* node = JPAList_pop_front(self->mPtclFreeList);

        JPAList_push_front(&self->mAlivePtclChild, node);
        fn_800EFC0C(&node->mObject, self->mManager->mWorkData, parent);
        return &node->mObject;
    }
    return NULL;
}
#pragma auto_inline reset

/* fn_800EC240 (JPAEmitterManager) is in another file in the original: drop auto_inline off once this file is split. */
#pragma auto_inline off
void fn_800EB7B8(JPABaseEmitter* self) {
    while (self->mAlivePtclBase.mNum != 0) {
        JPAList_push_front(self->mPtclFreeList, JPAList_pop_back(&self->mAlivePtclBase));
    }
    while (self->mAlivePtclChild.mNum != 0) {
        JPAList_push_front(self->mPtclFreeList, JPAList_pop_back(&self->mAlivePtclChild));
    }
}
#pragma auto_inline reset

BOOL fn_800EB92C(JPABaseEmitter* self) {
    if (self->mWaitTime >= self->mResource->mDynamicsBlock->mData->mStartFrame) {
        return TRUE;
    }
    if (!(self->mStatus & 2)) {
        self->mWaitTime++;
    }
    return FALSE;
}

BOOL fn_800EB96C(JPABaseEmitter* self) {
    if (JPABaseEmitter_checkStatus(self, 0x100)) {
        return TRUE;
    }
    if (self->mMaxFrame == 0) {
        return FALSE;
    }
    if (self->mMaxFrame < 0) {
        JPABaseEmitter_setStatus(self, 8);
        return JPABaseEmitter_getParticleNumber(self) == 0;
    }
    if (self->mTick >= self->mMaxFrame) {
        JPABaseEmitter_setStatus(self, 8);
        if (JPABaseEmitter_checkStatus(self, 0x40)) {
            return FALSE;
        }
        return JPABaseEmitter_getParticleNumber(self) == 0;
    }
    return FALSE;
}

void fn_800EBA08(const JPABaseEmitter* self, TVec3f* dst) {
    Mtx mtx;

    fn_80046D7C(mtx, self->mGlobalScl.x, self->mGlobalScl.y, self->mGlobalScl.z);
    fn_800468F8(self->mGlobalRot, mtx, mtx);
    mtx[0][3] = self->mGlobalTrans.x;
    mtx[1][3] = self->mGlobalTrans.y;
    mtx[2][3] = self->mGlobalTrans.z;
    fn_80046E84(mtx, &self->mLocalTrans, dst);
}

s32 fn_800EBA88(const JPABaseEmitter* self) {
    return self->mManager->mWorkData->mCreateNumber;
}

JPAEmitterManager* fn_800EBA98(JPAEmitterManager* self, u32 ptclMax, u32 emitterMax, struct JKRHeap* heap, u8 groupMax,
                               u8 resMgrMax) {
    JPABaseEmitter* emitters;
    JPANode* nodes;
    JPAEmitterWorkData* work;
    u32 count;
    u32 i;
    u32 j;
    s32 k;

    fn_80086F44(&self->mFreeList);
    self->mPtclFreeList.mFirst = NULL;
    self->mPtclFreeList.mLast = NULL;
    self->mPtclFreeList.mNum = 0;
    self->mEmitterMaxNum = emitterMax;
    self->mPtclMaxNum = ptclMax;
    self->mGroupNum = groupMax;
    self->mResMgrNum = resMgrMax;

    /* new (heap, 0) JPABaseEmitter[mEmitterMaxNum] */
    count = self->mEmitterMaxNum;
    emitters = (JPABaseEmitter*)fn_800671B0(fn_80084514(count * sizeof(JPABaseEmitter) + 0x10, heap, 0),
                                            (void*)fn_800EBD70, (void*)fn_800EBD10, sizeof(JPABaseEmitter), count);
    for (i = 0; i < self->mEmitterMaxNum; i++) {
        fn_80087010(&self->mFreeList, &emitters[i].mLink);
    }

    /* new (heap, 0) JPANode[mPtclMaxNum] */
    count = self->mPtclMaxNum;
    nodes = (JPANode*)fn_800671B0(fn_80084514(count * sizeof(JPANode) + 0x10, heap, 0), (void*)fn_800EBD00,
                                  (void*)fn_800EBCC4, sizeof(JPANode), count);
    for (j = 0; j < self->mPtclMaxNum; j++) {
        JPAList_push_back(&self->mPtclFreeList, &nodes[j]);
    }

    /* new (heap, 0) JSUPtrList[mGroupNum] */
    count = self->mGroupNum;
    self->mUseLists = (JSUPtrList*)fn_800671B0(fn_80084514(count * sizeof(JSUPtrList) + 0x10, heap, 0),
                                               (void*)fn_800EBC94, (void*)fn_800EBDC8, sizeof(JSUPtrList), count);

    self->mResMgrs = (JPAResourceManager**)fn_80084514(self->mResMgrNum * sizeof(JPAResourceManager*), heap, 0);
    for (k = 0; k < self->mResMgrNum; k++) {
        self->mResMgrs[k] = NULL;
    }

    /* new (heap, 0) JPAEmitterWorkData */
    work = (JPAEmitterWorkData*)fn_8008440C(sizeof(JPAEmitterWorkData), heap, 0);
    if (work != NULL) {
        work->mRandomSeed = 0;
    }
    self->mWorkData = work;
    return self;
}

JSUPtrList* fn_800EBC94(JSUPtrList* self) {
    fn_80086F44(self);
    return self;
}

JKRDecompCommand* fn_800EBCC4(JKRDecompCommand* self, s16 shouldDelete);
JKRDecompCommand* fn_800EBCC4(JKRDecompCommand* self, s16 shouldDelete) {
    if (self != NULL) {
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_800EBD00(UnkStruct_8002C54C* self) {
    self->unk_0x0 = 0;
    self->unk_0x4 = 0;
}

JPABaseEmitter* fn_800EBD10(JPABaseEmitter* self, s16 shouldDelete) {
    if (self != NULL) {
        if (&self->mLink != NULL) {
            fn_80086E44(&self->mLink, 0);
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

JPABaseEmitter* fn_800EBD70(JPABaseEmitter* self) {
    fn_80086E2C(&self->mLink, self);
    self->mRandomSeed = 0;
    self->mAlivePtclBase.mFirst = NULL;
    self->mAlivePtclBase.mLast = NULL;
    self->mAlivePtclBase.mNum = 0;
    self->mAlivePtclChild.mFirst = NULL;
    self->mAlivePtclChild.mLast = NULL;
    self->mAlivePtclChild.mNum = 0;
    return self;
}

void* fn_800EBDC8(GlobalObject* object, s16 flag) {
    if (object != NULL) {
        fn_80086EDC(object, 0);
        if (flag > 0) {
            dtor_80084580(object);
        }
    }
    return object;
}

JPABaseEmitter* fn_800EBE1C(JPAEmitterManager* self, const TVec3f* pos, u16 resID, u8 groupID, u8 resMgrID,
                            void* emitterCallBack, void* particleCallBack) {
    JPABaseEmitter* emitter;
    JSUPtrLink* link;
    JPAResource* resource;
    f32 z;
    f32 y;
    f32 x;

    resource = fn_800F37A8(self->mResMgrs[resMgrID], resID);
    if (resource != NULL && self->mFreeList.mLength != 0) {
        link = self->mFreeList.mHead;
        fn_80087298(&self->mFreeList, link);
        fn_80086F58(&self->mUseLists[groupID], link);
        emitter = link->mObject;
        fn_800EB250(emitter, self, resource);
        x = pos->x;
        y = pos->y;
        z = pos->z;
        emitter->mPtclFreeList = &self->mPtclFreeList;
        emitter->mEmitterCallBack = emitterCallBack;
        emitter->mParticleCallBack = particleCallBack;
        emitter->mGroupID = groupID;
        emitter->mResMgrID = resMgrID;
        TVec3f_set(&emitter->mGlobalTrans, x, y, z);
        return emitter;
    }
    return NULL;
}

void fn_800EBEF8(JPAEmitterManager* self, u8 groupID) {
    JSUPtrLink* link = self->mUseLists[groupID].mHead;
    JSUPtrLink* next;
    JPABaseEmitter* emitter;

    while (link != NULL) {
        emitter = link->mObject;
        next = link->mNext;
        if (fn_800F1E2C(emitter->mResource, self->mWorkData, emitter) && !(emitter->mStatus & 0x200)) {
            fn_800EC240(self, emitter);
        }
        link = next;
    }
}

void fn_8005AD7C(void);                                            /* GXClearVtxDesc */
void fn_8005ADB4(s32 fmt, s32 attr, s32 count, s32 type, u8 frac); /* GXSetVtxAttrFmt */
void fn_8005C424(s32 coord, u8 line, u8 point);                    /* GXEnableTexOffsets */
void fn_8005C46C(s32 cullMode);                                    /* GXSetCullMode */
void fn_8005C4B0(u8 enable);                                       /* GXSetCoPlanar */
void fn_8005D3C8(u8 numChans);                                     /* GXSetNumChans */
void fn_8005D404(s32 chan, u8 enable, s32 ambSrc, s32 matSrc, u32 lightMask, s32 diffuseFunc, s32 attnFunc); /* GXSetChanCtrl */
void fn_8005EAF4(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 reg); /* GXSetTevColorOp */
void fn_8005EB5C(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 reg); /* GXSetTevAlphaOp */
void fn_8005FE94(u32 id);                                          /* GXSetCurrentMtx */
void fn_800EC384(JPAEmitterManager* self);
void fn_800F2388(JPAResource* self, JPAEmitterWorkData* work, JPABaseEmitter* emitter);
void fn_800EBF88(JPAEmitterManager* self, const JPADrawInfo* drawInfo, u8 groupID) {
    JSUPtrLink* link;
    JPABaseEmitter* emitter;

    fn_800468C4(drawInfo->mCamMtx, self->mWorkData->mPosCamMtx);
    fn_800468C4(drawInfo->mPrjMtx, self->mWorkData->mPrjMtx);
    fn_800EC384(self);

    fn_8005EAF4(0, 0, 0, 0, 1, 0);
    fn_8005EB5C(0, 0, 0, 0, 1, 0);
    fn_8005C424(0, 1, 1);
    fn_8005C424(1, 1, 1);
    fn_8005C424(2, 1, 1);
    fn_8005C46C(0); /* GX_CULL_NONE */
    fn_8005C4B0(0);
    fn_8005AD7C();
    fn_8005A464(9, 2);           /* GX_VA_POS, GX_INDEX8 */
    fn_8005A464(13, 2);          /* GX_VA_TEX0, GX_INDEX8 */
    fn_8005ADB4(0, 9, 1, 1, 0);  /* GX_POS_XYZ, GX_S8 */
    fn_8005ADB4(0, 13, 1, 1, 0); /* GX_TEX_ST, GX_S8 */
    fn_8005ADB4(1, 9, 1, 4, 0);  /* GX_POS_XYZ, GX_F32 */
    fn_8005ADB4(1, 13, 1, 4, 0); /* GX_TEX_ST, GX_F32 */
    fn_8005FE94(0);              /* GX_PNMTX0 */
    fn_8005D404(4, 0, 0, 1, 0, 0, 2); /* GX_COLOR0A0, GX_SRC_REG, GX_SRC_VTX, GX_DF_NONE, GX_AF_NONE */
    fn_8005D404(5, 0, 0, 1, 0, 0, 2); /* GX_COLOR1A1 */
    fn_8005D3C8(0);

    for (link = self->mUseLists[groupID].mHead; link != NULL; link = link->mNext) {
        emitter = link->mObject;
        if (!(emitter->mStatus & 4)) {
            self->mWorkData->mResMgr = self->mResMgrs[emitter->mResMgrID];
            fn_800F2388(emitter->mResource, self->mWorkData, emitter);
        }
    }
}

void fn_800EC188(JPAEmitterManager* self) {
    u8 i;

    for (i = 0; i < self->mGroupNum; i++) {
        fn_800EC1E0(self, i);
    }
}

void fn_800EC1E0(JPAEmitterManager* self, u8 groupID) {
    while (self->mUseLists[groupID].mLength != 0) {
        fn_800EC240(self, (JPABaseEmitter*)self->mUseLists[groupID].mTail->mObject);
    }
}

void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter) {
    fn_800EB7B8(emitter);
    emitter->mStatus |= 0x300;
    fn_80087298(&self->mUseLists[emitter->mGroupID], &emitter->mLink);
    fn_80087010(&self->mFreeList, &emitter->mLink);
}

void fn_800EC2AC(JPAEmitterManager* self, JPAResourceManager* resMgr, u8 resMgrID) {
    self->mResMgrs[resMgrID] = resMgr;
}

void fn_800EC2BC(JPAEmitterManager* self, u8 resMgrID) {
    JSUPtrLink* link;
    JSUPtrLink* next;
    JPABaseEmitter* emitter;
    u8 i;

    for (i = 0; i < self->mGroupNum; i++) {
        for (link = self->mUseLists[i].mHead; link != NULL; link = next) {
            emitter = (JPABaseEmitter*)link->mObject;
            next = link->mNext;
            if (resMgrID == emitter->mResMgrID) {
                fn_800EC240(self, emitter);
            }
        }
    }
    self->mResMgrs[resMgrID] = NULL;
}

void fn_800EC384(JPAEmitterManager* self) {
    TVec3f dir;

    TVec3f_set(&dir, 0.0f, self->mWorkData->mPosCamMtx[1][1], self->mWorkData->mPosCamMtx[2][1]);
    TVec3f_normalize(&dir);
    self->mWorkData->mYBBCamMtx[0][0] = 1.0f;
    self->mWorkData->mYBBCamMtx[0][1] = 0.0f;
    self->mWorkData->mYBBCamMtx[0][2] = 0.0f;
    self->mWorkData->mYBBCamMtx[0][3] = self->mWorkData->mPosCamMtx[0][3];
    self->mWorkData->mYBBCamMtx[1][0] = 0.0f;
    self->mWorkData->mYBBCamMtx[1][1] = dir.y;
    self->mWorkData->mYBBCamMtx[1][2] = -dir.z;
    self->mWorkData->mYBBCamMtx[1][3] = self->mWorkData->mPosCamMtx[1][3];
    self->mWorkData->mYBBCamMtx[2][0] = 0.0f;
    self->mWorkData->mYBBCamMtx[2][1] = dir.z;
    self->mWorkData->mYBBCamMtx[2][2] = dir.y;
    self->mWorkData->mYBBCamMtx[2][3] = self->mWorkData->mPosCamMtx[2][3];
}

void fn_800EC4A8(JPAEmitterWorkData* work) {
    s32 coord = 1; /* GX_TEXCOORD1 */
    JPAExTexShape* shape = work->mResource->mExTexShape;

    if (shape->mData->mFlags & 1) {
        fn_8005B6BC(coord, 1, 4, 0x3C, 0, 0x7D); /* GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY */
        fn_80092984(&work->mResMgr->mTextures[work->mResource->mTexIdxTbl[JPAExTexShape_getIndTexIdx(shape)]]->mTexture, 2);
        coord = 2; /* GX_TEXCOORD2 */
    }
    if (shape->mData->mFlags & 0x100) {
        fn_8005B6BC(coord, 1, 4, 0x3C, 0, 0x7D);
        fn_80092984(&work->mResMgr->mTextures[work->mResource->mTexIdxTbl[JPAExTexShape_getSecondTexIdx(shape)]]->mTexture, 3);
    }
}

/* JPAExTexShape::JPAExTexShape */
JPAExTexShape* fn_800EC5A4(JPAExTexShape* self, const JPAExTexShapeData* data) {
    self->mData = (JPAExTexShapeData*)data;
    return self;
}

void fn_800EC5AC(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    JPAExtraShape* shape = work->mResource->mExtraShape;

    if (work->mScaleAnm < shape->mData->mScaleInTiming) {
        ptcl->mParticleScaleX = ptcl->mScaleOut * (work->mScaleAnm * shape->mScaleIncRateX + shape->mData->mScaleInValueX);
    } else if (work->mScaleAnm > shape->mData->mScaleOutTiming) {
        ptcl->mParticleScaleX = ptcl->mScaleOut * (shape->mScaleDecRateX * (work->mScaleAnm - shape->mData->mScaleOutTiming) + 1.0f);
    } else {
        ptcl->mParticleScaleX = ptcl->mScaleOut;
    }
}

void fn_800EC61C(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    JPAExtraShape* shape = work->mResource->mExtraShape;

    if (work->mScaleAnm < shape->mData->mScaleInTiming) {
        ptcl->mParticleScaleY = ptcl->mScaleOut * (work->mScaleAnm * shape->mScaleIncRateY + shape->mData->mScaleInValueY);
    } else if (work->mScaleAnm > shape->mData->mScaleOutTiming) {
        ptcl->mParticleScaleY = ptcl->mScaleOut * (shape->mScaleDecRateY * (work->mScaleAnm - shape->mData->mScaleOutTiming) + 1.0f);
    } else {
        ptcl->mParticleScaleY = ptcl->mScaleOut;
    }
}

void fn_800EC68C(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    ptcl->mParticleScaleY = ptcl->mParticleScaleX;
}

void fn_800EC698(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    work->mScaleAnm = ptcl->mTime;
}

void fn_800EC6A4(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    s32 cycle = work->mResource->mExtraShape->mData->mScaleAnmCycleX;

    work->mScaleAnm = (f32)(ptcl->mAge % cycle) / cycle;
}

void fn_800EC708(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    s32 cycle = work->mResource->mExtraShape->mData->mScaleAnmCycleY;

    work->mScaleAnm = (f32)(ptcl->mAge % cycle) / cycle;
}

void fn_800EC76C(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    s32 cycle = work->mResource->mExtraShape->mData->mScaleAnmCycleX;
    s32 odd = (ptcl->mAge / cycle) & 1;
    f32 anm = (f32)(ptcl->mAge % cycle) / cycle;

    work->mScaleAnm = anm + odd * (1.0f - 2.0f * anm);
}

void fn_800EC7F8(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    s32 cycle = work->mResource->mExtraShape->mData->mScaleAnmCycleY;
    s32 odd = (ptcl->mAge / cycle) & 1;
    f32 anm = (f32)(ptcl->mAge % cycle) / cycle;

    work->mScaleAnm = anm + odd * (1.0f - 2.0f * anm);
}

void fn_800EC884(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    JPAExtraShape* shape = work->mResource->mExtraShape;
    f32 alpha;

    if (ptcl->mTime < shape->mData->mAlphaInTiming) {
        alpha = 255.0f * (ptcl->mTime * shape->mAlphaIncRate + shape->mData->mAlphaInValue);
    } else if (ptcl->mTime > shape->mData->mAlphaOutTiming) {
        alpha = 255.0f * ((ptcl->mTime - shape->mData->mAlphaOutTiming) * shape->mAlphaDecRate + shape->mData->mAlphaBaseValue);
    } else {
        alpha = 255.0f * shape->mData->mAlphaBaseValue;
    }
    ptcl->mPrmColorAlphaAnm = (u8)alpha;
}

void fn_800EC904(JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    JPAExtraShape* shape = work->mResource->mExtraShape;
    f32 alpha;
    s16 theta;
    f32 sin;

    if (ptcl->mTime < shape->mData->mAlphaInTiming) {
        alpha = ptcl->mTime * shape->mAlphaIncRate + shape->mData->mAlphaInValue;
    } else if (ptcl->mTime > shape->mData->mAlphaOutTiming) {
        alpha = (ptcl->mTime - shape->mData->mAlphaOutTiming) * shape->mAlphaDecRate + shape->mData->mAlphaBaseValue;
    } else {
        alpha = shape->mData->mAlphaBaseValue;
    }
    theta = 16384.0f * (ptcl->unk_0x6C * ptcl->mAge) * (1.0f - shape->mData->mAlphaWaveParam1);
    sin = lbl_8052EBC0[(u16)theta >> 5].sin;
    alpha *= 255.0f * (0.5f * ((sin - 1.0f) * shape->mData->mAlphaWaveParam3) + 1.0f);
    ptcl->mPrmColorAlphaAnm = (u8)alpha;
}

void fn_800ECA1C(JPAExtraShape* self); // JPAExtraShape::init

JPAExtraShape* fn_800EC9E8(JPAExtraShape* self, const JPAExtraShapeData* data) {
    self->mData = data;
    fn_800ECA1C(self);
    return self;
}

void fn_800ECA1C(JPAExtraShape* self) {
    self->mAlphaIncRate = self->mData->mAlphaInTiming != 0.0f
                              ? (self->mData->mAlphaBaseValue - self->mData->mAlphaInValue) / self->mData->mAlphaInTiming
                              : 1.0f;
    self->mAlphaDecRate = self->mData->mAlphaOutTiming != 1.0f
                              ? (self->mData->mAlphaOutValue - self->mData->mAlphaBaseValue) / (1.0f - self->mData->mAlphaOutTiming)
                              : 1.0f;
    if (self->mData->mScaleInTiming != 0.0f) {
        self->mScaleIncRateX = (1.0f - self->mData->mScaleInValueX) / self->mData->mScaleInTiming;
        self->mScaleIncRateY = (1.0f - self->mData->mScaleInValueY) / self->mData->mScaleInTiming;
    } else {
        self->mScaleIncRateX = self->mScaleIncRateY = 1.0f;
    }
    if (self->mData->mScaleOutTiming != 1.0f) {
        self->mScaleDecRateX = (self->mData->mScaleOutValueX - 1.0f) / (1.0f - self->mData->mScaleOutTiming);
        self->mScaleDecRateY = (self->mData->mScaleOutValueY - 1.0f) / (1.0f - self->mData->mScaleOutTiming);
    } else {
        self->mScaleDecRateX = self->mScaleDecRateY = 1.0f;
    }
}

void fn_800ECB1C(JPAFieldBase* self, JPAEmitterWorkData* work, JPAFieldBlock* block) {
    if (JPAFieldBlock_getStatus(block) & 2) {
        TVec3f_scale(&self->mAccel, &block->mDir, block->mMag);
    } else {
        fn_80046ED8(work->mGlobalSR, &block->mDir, &self->mAccel);
        TVec3f_scale(&self->mAccel, &self->mAccel, block->mMag);
    }
}

void fn_800ECBBC(JPAFieldBase* self, JPAEmitterWorkData* work, JPAFieldBlock* block, JPABaseParticle* ptcl) {
    TVec3f accel;

    *(__vec2x32float__*)&accel.x = *(const __vec2x32float__*)&self->mAccel.x;
    accel.z = self->mAccel.z;
    if (!(ptcl->mStatus & 4) && (JPAFieldBlock_getStatus(block) & 0x78)) {
        f32 affect = JPAFieldBlock_calcFadeAffect(block, ptcl->mTime);

        *(__vec2x32float__*)&accel.x = *(__vec2x32float__*)&accel.x * affect;
        accel.z *= affect;
    }
    switch (JPAFieldBlock_getAddType(block)) {
    case 0:
        TVec3f_add(&ptcl->mVelType0, &accel);
        break;
    case 1:
        TVec3f_add(&ptcl->mVelType1, &accel);
        break;
    case 2:
        TVec3f_add(&ptcl->mVelType2, &accel);
        break;
    }
}

void fn_800ECD34(JPAFieldBase* self, JPAEmitterWorkData* work, JPAFieldBlock* block) {
    TVec3f dir;
    f32 squared = TVec3f_squared(&block->mDir);

    if (squared <= 32.0f * lbl_80539D44[0]) {
        dir.x = dir.y = dir.z = 0.0f;
    } else {
        TVec3f_scale(&dir, &block->mDir, TUtil_invSqrt(squared));
    }
    if (JPAFieldBlock_getStatus(block) & 2) {
        TVec3f_scale(&self->mAccel, &dir, block->mMag);
    } else {
        fn_80046ED8(work->mGlobalSR, &dir, &self->mAccel);
        TVec3f_scale(&self->mAccel, &self->mAccel, block->mMag);
    }
}

void fn_800ECE6C(JPAFieldBase* self, JPAEmitterWorkData* work, JPAFieldBlock* block, JPABaseParticle* ptcl) {
    TVec3f accel;

    *(__vec2x32float__*)&accel.x = *(const __vec2x32float__*)&self->mAccel.x;
    accel.z = self->mAccel.z;
    if (!(ptcl->mStatus & 4) && (JPAFieldBlock_getStatus(block) & 0x78)) {
        f32 affect = JPAFieldBlock_calcFadeAffect(block, ptcl->mTime);

        *(__vec2x32float__*)&accel.x = *(__vec2x32float__*)&accel.x * affect;
        accel.z *= affect;
    }
    switch (JPAFieldBlock_getAddType(block)) {
    case 0:
        TVec3f_add(&ptcl->mVelType0, &accel);
        break;
    case 1:
        TVec3f_add(&ptcl->mVelType1, &accel);
        break;
    case 2:
        TVec3f_add(&ptcl->mVelType2, &accel);
        break;
    }
    if (JPAFieldBlock_getStatus(block) & 4) {
        f32 speed = fn_80047090(&ptcl->mVelType1);

        if (speed > block->mData->mMagRndm) {
            f32 scale = block->mData->mMagRndm / speed;

            *(__vec2x32float__*)&ptcl->mVelType1.x = *(__vec2x32float__*)&ptcl->mVelType1.x * scale;
            ptcl->mVelType1.z *= scale;
        }
    }
}

void fn_800ED060(JPAFieldPoint* self, JPAEmitterWorkData* work, JPAFieldBlock* block) {
    TVec3f_subTo(&self->mCenter, &block->mPos, &work->mEmitterPos);
    fn_80046ED8(work->mGlobalSR, &self->mCenter, &self->mCenter);
}

void fn_800ED0B0(JPAFieldPoint* self, JPAEmitterWorkData* work, JPAFieldBlock* block, JPABaseParticle* ptcl) {
    TVec3f accel;
    f32 squared;

    TVec3f_subTo(&self->base.mAccel, &self->mCenter, &ptcl->mLocalPosition);
    squared = TVec3f_squared(&self->base.mAccel);
    if (!(squared <= 32.0f * lbl_80539D44[0])) {
        TVec3f_scale(&self->base.mAccel, &self->base.mAccel, TUtil_invSqrt(squared) * block->mMag);
    }

    *(__vec2x32float__*)&accel.x = *(const __vec2x32float__*)&self->base.mAccel.x;
    accel.z = self->base.mAccel.z;
    if (!(ptcl->mStatus & 4) && (JPAFieldBlock_getStatus(block) & 0x78)) {
        f32 affect = JPAFieldBlock_calcFadeAffect(block, ptcl->mTime);

        *(__vec2x32float__*)&accel.x = *(__vec2x32float__*)&accel.x * affect;
        accel.z *= affect;
    }
    switch (JPAFieldBlock_getAddType(block)) {
    case 0:
        TVec3f_add(&ptcl->mVelType0, &accel);
        break;
    case 1:
        TVec3f_add(&ptcl->mVelType1, &accel);
        break;
    case 2:
        TVec3f_add(&ptcl->mVelType2, &accel);
        break;
    }
}

void fn_800ED2CC(JPAFieldPoint* self, JPAEmitterWorkData* work, JPAFieldBlock* block) {
    TVec3f_subTo(&self->mCenter, &block->mPos, &work->mEmitterPos);
    fn_80046ED8(work->mGlobalSR, &self->mCenter, &self->mCenter);
    self->mSqDist = block->mData->mVal1 * block->mData->mVal1;
}

void fn_800ED340(JPAFieldPoint* self, JPAEmitterWorkData* work, JPAFieldBlock* block, JPABaseParticle* ptcl) {
    TVec3f accel;
    f32 sqDist;

    TVec3f_subTo(&self->base.mAccel, &self->mCenter, &ptcl->mLocalPosition);
    sqDist = TVec3f_squared(&self->base.mAccel);
    if (sqDist > self->mSqDist) {
        TVec3f_setLength(&self->base.mAccel, self->mSqDist * (10.0f * block->mMag) / sqDist);
    } else {
        TVec3f_setLength(&self->base.mAccel, 10.0f * block->mMag);
    }

    *(__vec2x32float__*)&accel.x = *(const __vec2x32float__*)&self->base.mAccel.x;
    accel.z = self->base.mAccel.z;
    if (!(ptcl->mStatus & 4) && (JPAFieldBlock_getStatus(block) & 0x78)) {
        f32 affect = JPAFieldBlock_calcFadeAffect(block, ptcl->mTime);

        *(__vec2x32float__*)&accel.x = *(__vec2x32float__*)&accel.x * affect;
        accel.z *= affect;
    }
    switch (JPAFieldBlock_getAddType(block)) {
    case 0:
        TVec3f_add(&ptcl->mVelType0, &accel);
        break;
    case 1:
        TVec3f_add(&ptcl->mVelType1, &accel);
        break;
    case 2:
        TVec3f_add(&ptcl->mVelType2, &accel);
        break;
    }
}

void fn_800ED614(JPAFieldVortex* self, JPAEmitterWorkData* work, JPAFieldBlock* block) {
    fn_80046ED8(work->mGlobalRot, &block->mDir, &self->mAxis);
    TVec3f_normalize(&self->mAxis);
    self->mSqRadius = block->mPos.z * block->mPos.z;
    self->mInvSqRadius = 1.0f / self->mSqRadius;
}

void fn_800ED718(JPAFieldVortex* self, JPAEmitterWorkData* work, JPAFieldBlock* block, JPABaseParticle* ptcl) {
    TVec3f dir; // from the axis to the particle
    TVec3f accel;
    f32 mag;

    TVec3f_scale(&dir, &self->mAxis, TVec3f_dot(&self->mAxis, &ptcl->mLocalPosition));
    TVec3f_subTo(&dir, &ptcl->mLocalPosition, &dir);
    mag = TVec3f_squared(&dir);
    if (mag > self->mSqRadius) {
        mag = block->mData->mMagRndm;
    } else {
        mag *= self->mInvSqRadius;
        mag = (1.0f - mag) * block->mMag + mag * block->mData->mMagRndm;
    }
    TVec3f_normalize(&dir);
    fn_800470F4(&dir, &self->mAxis, &self->base.mAccel); /* PSVECCrossProduct */
    TVec3f_scaleSelf(&self->base.mAccel, mag);

    *(__vec2x32float__*)&accel.x = *(const __vec2x32float__*)&self->base.mAccel.x;
    accel.z = self->base.mAccel.z;
    if (!(ptcl->mStatus & 4) && (JPAFieldBlock_getStatus(block) & 0x78)) {
        f32 affect = JPAFieldBlock_calcFadeAffect(block, ptcl->mTime);

        *(__vec2x32float__*)&accel.x = *(__vec2x32float__*)&accel.x * affect;
        accel.z *= affect;
    }
    switch (JPAFieldBlock_getAddType(block)) {
    case 0:
        TVec3f_add(&ptcl->mVelType0, &accel);
        break;
    case 1:
        TVec3f_add(&ptcl->mVelType1, &accel);
        break;
    case 2:
        TVec3f_add(&ptcl->mVelType2, &accel);
        break;
    }
}

void fn_800EDA24(JPAFieldConvection* self, JPAEmitterWorkData* work, JPAFieldBlock* block) {
    TVec3f axisX;
    TVec3f axisZ;

    fn_800470F4(&block->mPos, &block->mDir, &axisZ); /* PSVECCrossProduct */
    fn_800470F4(&block->mDir, &axisZ, &axisX);
    fn_80046ED8(work->mGlobalRot, &axisX, &self->mAxisX);
    fn_80046ED8(work->mGlobalRot, &block->mDir, &self->mAxisY);
    fn_80046ED8(work->mGlobalRot, &axisZ, &self->mAxisZ);
    TVec3f_normalize(&self->mAxisX);
    TVec3f_normalize(&self->mAxisY);
    TVec3f_normalize(&self->mAxisZ);
}

void fn_800EDCA0(JPAFieldConvection* self, JPAEmitterWorkData* work, JPAFieldBlock* block, JPABaseParticle* ptcl) {
    TVec3f center; // closest point of the ring the particles turn around
    TVec3f diff;
    TVec3f axis;
    TVec3f accel;
    f32 squared;

    TVec3f_scale(&center, &self->mAxisX, TVec3f_dot(&self->mAxisX, &ptcl->mLocalPosition));
    TVec3f_scale(&axis, &self->mAxisZ, TVec3f_dot(&self->mAxisZ, &ptcl->mLocalPosition));
    TVec3f_add(&center, &axis);
    squared = TVec3f_squared(&center);
    if (squared <= 32.0f * lbl_80539D44[0]) {
        TVec3f_zero(&center);
    } else {
        TVec3f_scaleSelf(&center, TUtil_invSqrt(squared) * block->mData->mVal1);
    }
    TVec3f_subTo(&diff, &ptcl->mLocalPosition, &center);
    fn_800470F4(&self->mAxisY, &center, &axis); /* PSVECCrossProduct */
    fn_800470F4(&axis, &diff, &self->base.mAccel);
    TVec3f_setLength(&self->base.mAccel, block->mMag);

    *(__vec2x32float__*)&accel.x = *(const __vec2x32float__*)&self->base.mAccel.x;
    accel.z = self->base.mAccel.z;
    if (!(ptcl->mStatus & 4) && (JPAFieldBlock_getStatus(block) & 0x78)) {
        f32 affect = JPAFieldBlock_calcFadeAffect(block, ptcl->mTime);

        *(__vec2x32float__*)&accel.x = *(__vec2x32float__*)&accel.x * affect;
        accel.z *= affect;
    }
    switch (JPAFieldBlock_getAddType(block)) {
    case 0:
        TVec3f_add(&ptcl->mVelType0, &accel);
        break;
    case 1:
        TVec3f_add(&ptcl->mVelType1, &accel);
        break;
    case 2:
        TVec3f_add(&ptcl->mVelType2, &accel);
        break;
    }
}

void fn_800EE044(JPAFieldBase* self, JPAEmitterWorkData* work, JPAFieldBlock* block, JPABaseParticle* ptcl) {
    if (ptcl->mAge == 0 || (block->mData->mCycle != 0 && ptcl->mAge % block->mData->mCycle == 0)) {
        JPABaseEmitter* emitter = work->mEmitter;
        TVec3f accel;

        TVec3f_set(&self->mAccel, JPABaseEmitter_getRandomZH(emitter), JPABaseEmitter_getRandomZH(emitter),
                   JPABaseEmitter_getRandomZH(emitter));
        TVec3f_scale(&self->mAccel, &self->mAccel, block->mMag);

        *(__vec2x32float__*)&accel.x = *(const __vec2x32float__*)&self->mAccel.x;
        accel.z = self->mAccel.z;
        if (!(ptcl->mStatus & 4) && (JPAFieldBlock_getStatus(block) & 0x78)) {
            f32 affect = JPAFieldBlock_calcFadeAffect(block, ptcl->mTime);

            *(__vec2x32float__*)&accel.x = *(__vec2x32float__*)&accel.x * affect;
            accel.z *= affect;
        }
        switch (JPAFieldBlock_getAddType(block)) {
        case 0:
            TVec3f_add(&ptcl->mVelType0, &accel);
            break;
        case 1:
            TVec3f_add(&ptcl->mVelType1, &accel);
            break;
        case 2:
            TVec3f_add(&ptcl->mVelType2, &accel);
            break;
        }
    }
}

void fn_800EE2A4(void* self, JPAEmitterWorkData* work, JPAFieldBlock* block, JPABaseParticle* ptcl) {
    if (!(ptcl->mStatus & 4)) {
        f32 affect = JPAFieldBlock_calcFadeAffect(block, ptcl->mTime);

        ptcl->mDrag *= 1.0f - affect * (1.0f - block->mMag);
    } else {
        ptcl->mDrag *= block->mMag;
    }
}

void fn_800EE37C(JPAFieldSpin* self, JPAEmitterWorkData* work, JPAFieldBlock* block) {
    Mtx mtx;
    TVec3f axis;

    fn_80046ED8(work->mGlobalRot, &block->mDir, &axis);
    TVec3f_normalize(&axis);
    fn_80046C8C(mtx, &axis, block->mMag);
    TVec3f_set(&self->mAxisX, mtx[0][0], mtx[1][0], mtx[2][0]);
    TVec3f_set(&self->mAxisY, mtx[0][1], mtx[1][1], mtx[2][1]);
    TVec3f_set(&self->mAxisZ, mtx[0][2], mtx[1][2], mtx[2][2]);
}

void fn_800EE4BC(JPAFieldSpin* self, JPAEmitterWorkData* work, JPAFieldBlock* block, JPABaseParticle* ptcl) {
    Mtx mtx;
    TVec3f pos;
    TVec3f accel;

    mtx[0][0] = self->mAxisX.x;
    mtx[1][0] = self->mAxisX.y;
    mtx[2][0] = self->mAxisX.z;
    mtx[0][1] = self->mAxisY.x;
    mtx[1][1] = self->mAxisY.y;
    mtx[2][1] = self->mAxisY.z;
    mtx[0][2] = self->mAxisZ.x;
    mtx[1][2] = self->mAxisZ.y;
    mtx[2][2] = self->mAxisZ.z;
    mtx[0][3] = mtx[1][3] = mtx[2][3] = 0.0f;
    fn_80046ED8(mtx, &ptcl->mLocalPosition, &pos);
    TVec3f_set(&self->base.mAccel, pos.x - ptcl->mLocalPosition.x, pos.y - ptcl->mLocalPosition.y,
               pos.z - ptcl->mLocalPosition.z);

    *(__vec2x32float__*)&accel.x = *(const __vec2x32float__*)&self->base.mAccel.x;
    accel.z = self->base.mAccel.z;
    if (!(ptcl->mStatus & 4) && (JPAFieldBlock_getStatus(block) & 0x78)) {
        f32 affect = JPAFieldBlock_calcFadeAffect(block, ptcl->mTime);

        *(__vec2x32float__*)&accel.x = *(__vec2x32float__*)&accel.x * affect;
        accel.z *= affect;
    }
    switch (JPAFieldBlock_getAddType(block)) {
    case 0:
        TVec3f_add(&ptcl->mVelType0, &accel);
        break;
    case 1:
        TVec3f_add(&ptcl->mVelType1, &accel);
        break;
    case 2:
        TVec3f_add(&ptcl->mVelType2, &accel);
        break;
    }
}

JPAFieldBlock* fn_800EE710(JPAFieldBlock* self, const JPAFieldBlockData* data, struct JKRHeap* heap) {
    self->mData = data;
    fn_800EE748(self, heap);
    return self;
}

void fn_800EE748(JPAFieldBlock* self, struct JKRHeap* heap) {
    self->mFadeInRate = self->mData->mFadeInTime - self->mData->mEnTime;
    if (0.0f == self->mFadeInRate) {
        self->mFadeInRate = 1.0f;
    } else {
        self->mFadeInRate = 1.0f / self->mFadeInRate;
    }

    self->mFadeOutRate = self->mData->mDisTime - self->mData->mFadeOutTime;
    if (0.0f == self->mFadeOutRate) {
        self->mFadeOutRate = 1.0f;
    } else {
        self->mFadeOutRate = 1.0f / self->mFadeOutRate;
    }

    TVec3f_copy(&self->mPos, &self->mData->mPos);
    TVec3f_copy(&self->mDir, &self->mData->mDir);
    self->mMag = self->mData->mMag;

    switch (JPAFieldBlock_getType(self)) {
    case FIELD_Gravity:
        self->mField = JPAFieldBase_create(sizeof(JPAFieldBase), heap, lbl_8049C160);
        break;
    case FIELD_Air:
        self->mField = JPAFieldBase_create(sizeof(JPAFieldBase), heap, lbl_8049C14C);
        break;
    case FIELD_Magnet:
        self->mField = JPAFieldBase_create(sizeof(JPAFieldMagnet), heap, lbl_8049C138);
        break;
    case FIELD_Newton:
        self->mField = JPAFieldBase_create(sizeof(JPAFieldPoint), heap, lbl_8049C124);
        break;
    case FIELD_Vortex:
        self->mField = JPAFieldBase_create(sizeof(JPAFieldVortex), heap, lbl_8049C110);
        break;
    case FIELD_Random:
        self->mField = JPAFieldBase_create(sizeof(JPAFieldBase), heap, lbl_8049C0E8);
        break;
    case FIELD_Drag:
        self->mField = JPAFieldBase_create(sizeof(JPAFieldBase), heap, lbl_8049C0D4);
        break;
    case FIELD_Convection:
        self->mField = JPAFieldBase_create(sizeof(JPAFieldConvection), heap, lbl_8049C0FC);
        break;
    case FIELD_Spin:
        self->mField = JPAFieldBase_create(sizeof(JPAFieldSpin), heap, lbl_8049C0C0);
        break;
    default:
        self->mField = NULL;
        break;
    }
}

extern u8 lbl_8049C0AC[];
void* fn_800EEA34(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_8049C0AC;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_800EEA7C(void) {

}

extern u8 lbl_8049C0C0[];
HandlerTable* fn_800EEA80(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049C0C0;
        if (self != NULL) {
            self->vtable = lbl_8049C0AC;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern u8 lbl_8049C0D4[];
HandlerTable* fn_800EEADC(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049C0D4;
        if (self != NULL) {
            self->vtable = lbl_8049C0AC;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern u8 lbl_8049C0E8[];
HandlerTable* fn_800EEB38(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049C0E8;
        if (self != NULL) {
            self->vtable = lbl_8049C0AC;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern u8 lbl_8049C0FC[];
HandlerTable* fn_800EEB94(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049C0FC;
        if (self != NULL) {
            self->vtable = lbl_8049C0AC;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern u8 lbl_8049C110[];
HandlerTable* fn_800EEBF0(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049C110;
        if (self != NULL) {
            self->vtable = lbl_8049C0AC;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern u8 lbl_8049C124[];
HandlerTable* fn_800EEC4C(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049C124;
        if (self != NULL) {
            self->vtable = lbl_8049C0AC;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern u8 lbl_8049C138[];
HandlerTable* fn_800EECA8(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049C138;
        if (self != NULL) {
            self->vtable = lbl_8049C0AC;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern u8 lbl_8049C14C[];
HandlerTable* fn_800EED04(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049C14C;
        if (self != NULL) {
            self->vtable = lbl_8049C0AC;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern u8 lbl_8049C160[];
HandlerTable* fn_800EED60(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049C160;
        if (self != NULL) {
            self->vtable = lbl_8049C0AC;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

JPAKeyBlock* fn_800EEDBC(JPAKeyBlock* self, const JPAKeyBlockData* data) {
    self->mData = data;
    self->mKeyFrames = data->mKeyFrames;
    return self;
}

f32 fn_800EEDCC(const JPAKeyBlock* self, f32 time) {
    if (JPAKeyBlock_isLoopEnable(self)) {
        s32 loopTime = (s32)self->mKeyFrames[(self->mData->mKeyNum - 1) * 4] + 1;
        s32 loopCount = (s32)time / loopTime;
        time -= loopCount * loopTime;
    }
    return fn_800EF258(time, self->mData->mKeyNum, self->mKeyFrames);
}

void fn_800EEE60(const TVec3f* dir, Mtx dst) {
    TVec3f axis;
    f32 mag;
    f32 x;
    f32 y;
    f32 z;

    TVec3f_set(&axis, dir->y, -dir->x, 0.0f);
    mag = fn_80047090(&axis);
    if (mag <= 32.0f * lbl_80539D44[0]) {
        axis.x = axis.y = axis.z = 0.0f;
    } else {
        f32 invMag = 1.0f / mag;

        *(__vec2x32float__*)&axis.x = *(__vec2x32float__*)&axis.x * invMag;
        axis.z *= invMag;
    }

    x = axis.x;
    y = axis.y;
    z = dir->z;
    dst[0][0] = x * x + z * (1.0f - x * x);
    dst[0][1] = (1.0f - z) * (x * y);
    dst[0][2] = -(y * mag);
    dst[0][3] = 0.0f;
    dst[1][0] = (1.0f - z) * (x * y);
    dst[1][1] = y * y + z * (1.0f - y * y);
    dst[1][2] = x * mag;
    dst[1][3] = 0.0f;
    dst[2][0] = y * mag;
    dst[2][1] = -(x * mag);
    dst[2][2] = dir->z;
    dst[2][3] = 0.0f;
}

void fn_800EEF94(s16 y, s16 z, Mtx dst) {
    f32 cosY = lbl_8052EBC0[(u16)y >> 5].cos;
    f32 cosZ = lbl_8052EBC0[(u16)z >> 5].cos;
    f32 sinY = lbl_8052EBC0[(u16)y >> 5].sin;
    f32 sinZ = lbl_8052EBC0[(u16)z >> 5].sin;

    dst[0][0] = cosY * cosZ;
    dst[0][1] = -sinZ;
    dst[0][2] = sinY * cosZ;
    dst[1][0] = cosY * sinZ;
    dst[1][1] = cosZ;
    dst[1][2] = sinY * sinZ;
    dst[2][0] = -sinY;
    dst[2][2] = cosY;
    dst[0][3] = dst[1][3] = dst[2][1] = dst[2][3] = 0.0f;
}

void fn_800EF008(s16 x, s16 y, s16 z, Mtx dst) {
    f32 cosX = lbl_8052EBC0[(u16)x >> 5].cos;
    f32 cosY = lbl_8052EBC0[(u16)y >> 5].cos;
    f32 cosZ = lbl_8052EBC0[(u16)z >> 5].cos;
    f32 sinX = lbl_8052EBC0[(u16)x >> 5].sin;
    f32 sinY = lbl_8052EBC0[(u16)y >> 5].sin;
    f32 sinZ = lbl_8052EBC0[(u16)z >> 5].sin;
    f32 cosXsinZ;
    f32 sinXcosZ;
    f32 sinXsinZ;
    f32 cosXcosZ;

    dst[0][0] = cosY * cosZ;
    dst[1][0] = cosY * sinZ;
    dst[2][0] = -sinY;
    dst[2][1] = sinX * cosY;
    dst[2][2] = cosX * cosY;
    cosXsinZ = cosX * sinZ;
    sinXcosZ = sinX * cosZ;
    dst[0][1] = sinXcosZ * sinY - cosXsinZ;
    dst[1][2] = cosXsinZ * sinY - sinXcosZ;
    sinXsinZ = sinX * sinZ;
    cosXcosZ = cosX * cosZ;
    dst[0][2] = cosXcosZ * sinY + sinXsinZ;
    dst[1][1] = sinXsinZ * sinY + cosXcosZ;
    dst[0][3] = dst[1][3] = dst[2][3] = 0.0f;
}

void fn_800EF0A4(const Mtx src, Mtx dst) {
    TVec3f scale;
    TVec3f trans;

    fn_800EF0CC(src, dst, &scale, &trans);
}

void fn_80046898(Mtx mtx); /* PSMTXIdentity */
#pragma cplusplus on
/* JPASetRMtxSTVecfromMtx */
extern "C" void fn_800EF0CC(const f32 (*__restrict src)[4], f32 (*__restrict dst)[4], TVec3f* scale, TVec3f* __restrict trans) {
    TVec3f axis;

    TVec3f_set(&axis, src[0][0], src[1][0], src[2][0]);
    scale->x = fn_80047090(&axis);
    TVec3f_set(&axis, src[0][1], src[1][1], src[2][1]);
    scale->y = fn_80047090(&axis);
    TVec3f_set(&axis, src[0][2], src[1][2], src[2][2]);
    scale->z = fn_80047090(&axis);
    fn_80046898(dst);
    if (scale->x != 0.0f) {
        f32 inv = 1.0f / scale->x;
        dst[0][0] = src[0][0] * inv;
        dst[1][0] = src[1][0] * inv;
        dst[2][0] = src[2][0] * inv;
    }
    if (scale->y != 0.0f) {
        f32 inv = 1.0f / scale->y;
        dst[0][1] = src[0][1] * inv;
        dst[1][1] = src[1][1] * inv;
        dst[2][1] = src[2][1] * inv;
    }
    if (scale->z != 0.0f) {
        f32 inv = 1.0f / scale->z;
        dst[0][2] = src[0][2] * inv;
        dst[1][2] = src[1][2] * inv;
        dst[2][2] = src[2][2] * inv;
    }
    trans->x = src[0][3];
    trans->y = src[1][3];
    trans->z = src[2][3];
}
#pragma cplusplus reset
f32 fn_800EF258(f32 time, u16 keyNum, const f32* keyFrames) {
    s32 count;
    s32 half;

    if (time < keyFrames[0]) {
        return keyFrames[1];
    }
    count = keyNum;
    if (keyFrames[(count - 1) * 4] <= time) {
        return keyFrames[(count - 1) * 4 + 1];
    }
    while (count > 1) {
        half = count / 2;
        if (time >= keyFrames[half * 4]) {
            keyFrames += half * 4;
            count -= half;
        } else {
            count = half;
        }
    }
    return JMAHermiteInterpolation(time, keyFrames[0], keyFrames[1], keyFrames[3], keyFrames[4], keyFrames[5],
                                   keyFrames[6]);
}

extern u8 lbl_8049C178[];
void* fn_800EF320(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_8049C178;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus on
extern "C" BOOL fn_800F0310(JPABaseParticle* self, JPAEmitterWorkData* work) {
    if (++self->mAge >= self->mLifeTime) {
        return TRUE;
    }
    self->mTime = (f32)self->mAge / (f32)self->mLifeTime;
    if (self->mStatus & 0x20) {
        self->mOffsetPosition.x = work->mGlobalPos.x;
        self->mOffsetPosition.y = work->mGlobalPos.y;
        self->mOffsetPosition.z = work->mGlobalPos.z;
    }
    self->mVelType2.x = self->mVelType2.y = self->mVelType2.z = 0.0f;
    if (!(self->mStatus & 0x40)) {
        fn_800F2F60(work->mResource, work, self);
    }
    TVec3f_add(&self->mVelType2, &self->mVelType0);
    TVec3f_scaleSelf(&self->mVelType1, work->mEmitter->mAirResist);
    f32 scale = self->mMoment * self->mDrag;
    TVec3f_set(&self->mVelocity, scale * (self->mVelType1.x + self->mVelType2.x),
               scale * (self->mVelType1.y + self->mVelType2.y), scale * (self->mVelType1.z + self->mVelType2.z));
    if (work->mEmitter->mParticleCallBack != 0) {
        work->mEmitter->mParticleCallBack->execute(work->mEmitter, self);
    }
    if (self->mStatus & 2) {
        return TRUE;
    }
    fn_800F2E78(work->mResource, work, self);
    self->mRotateAngle += self->mRotateSpeed;
    if (work->mResource->mChildShape != 0 && fn_800F07FC(self, work)) {
        for (s32 i = work->mResource->mChildShape->mData->mRate; i > 0; i--) {
            fn_800EB6BC(work->mEmitter, self);
        }
    }
    TVec3f_add(&self->mLocalPosition, &self->mVelocity);
    TVec3f_set(&self->mPosition, self->mLocalPosition.x * work->mGlobalScl.x + self->mOffsetPosition.x,
               self->mLocalPosition.y * work->mGlobalScl.y + self->mOffsetPosition.y,
               self->mLocalPosition.z * work->mGlobalScl.z + self->mOffsetPosition.z);
    return FALSE;
}
#pragma cplusplus reset

void fn_800F059C(void) {

}

#pragma cplusplus on
extern "C" BOOL fn_800F05A0(JPABaseParticle* self, JPAEmitterWorkData* work) {
    if (++self->mAge >= self->mLifeTime) {
        return TRUE;
    }
    self->mTime = (f32)self->mAge / (f32)self->mLifeTime;
    if (self->mAge != 0) {
        if (self->mStatus & 0x20) {
            self->mOffsetPosition.x = work->mGlobalPos.x;
            self->mOffsetPosition.y = work->mGlobalPos.y;
            self->mOffsetPosition.z = work->mGlobalPos.z;
        }
        self->mVelType1.y -= work->mResource->mChildShape->mData->mGravity;
        self->mVelType2.x = self->mVelType2.y = self->mVelType2.z = 0.0f;
        if (!(self->mStatus & 0x40)) {
            fn_800F2F60(work->mResource, work, self);
        }
        TVec3f_add(&self->mVelType2, &self->mVelType0);
        TVec3f_scaleSelf(&self->mVelType1, work->mEmitter->mAirResist);
        f32 scale = self->mMoment * self->mDrag;
        TVec3f_set(&self->mVelocity, scale * (self->mVelType1.x + self->mVelType2.x),
                   scale * (self->mVelType1.y + self->mVelType2.y), scale * (self->mVelType1.z + self->mVelType2.z));
    }
    if (work->mEmitter->mParticleCallBack != 0) {
        work->mEmitter->mParticleCallBack->execute(work->mEmitter, self);
    }
    if (self->mStatus & 2) {
        return TRUE;
    }
    fn_800F2EEC(work->mResource, work, self);
    self->mRotateAngle += self->mRotateSpeed;
    TVec3f_add(&self->mLocalPosition, &self->mVelocity);
    TVec3f_set(&self->mPosition, self->mLocalPosition.x * work->mGlobalScl.x + self->mOffsetPosition.x,
               self->mLocalPosition.y * work->mGlobalScl.y + self->mOffsetPosition.y,
               self->mLocalPosition.z * work->mGlobalScl.z + self->mOffsetPosition.z);
    return FALSE;
}
#pragma cplusplus reset

u8 fn_800F07FC(JPABaseParticle* self, JPAEmitterWorkData* work) {
    JPAChildShape* shape = work->mResource->mChildShape;
    u8 result = FALSE;
    s32 age = self->mAge - (s32)((self->mLifeTime - 1) * shape->mData->mTiming);

    if (age >= 0 && age % (shape->mData->mStep + 1) == 0) {
        result = TRUE;
    }
    return result;
}

JPAResource* fn_800F087C(JPAResource* self) {
    self->mDrawEmitterChildFuncs = NULL;
    self->mDrawEmitterFuncs = NULL;
    self->mCalcEmitterFuncs = NULL;
    self->mDrawParticleChildFuncs = NULL;
    self->mCalcParticleChildFuncs = NULL;
    self->mDrawParticleFuncs = NULL;
    self->mCalcParticleFuncs = NULL;
    self->mBaseShape = NULL;
    self->mExtraShape = NULL;
    self->mChildShape = NULL;
    self->mExTexShape = NULL;
    self->mDynamicsBlock = NULL;
    self->mFieldBlocks = NULL;
    self->mKeyBlocks = NULL;
    self->mTexIdxTbl = NULL;
    self->mDrawParticleChildFuncNum = 0;
    self->mCalcParticleChildFuncNum = 0;
    self->mDrawParticleFuncNum = 0;
    self->mCalcParticleFuncNum = 0;
    self->mDrawEmitterChildFuncNum = 0;
    self->mDrawEmitterFuncNum = 0;
    self->mCalcEmitterFuncNum = 0;
    self->mTexNum = 0;
    self->mKeyNum = 0;
    self->mFieldNum = 0;
    self->mUsrIdx = 0;
    return self;
}

void fn_800F2388(JPAResource* self, JPAEmitterWorkData* work, JPABaseEmitter* emitter) {
    s32 i;

    work->mEmitter = emitter;
    work->mResource = self;
    work->mDrawCount = 0;
    fn_800F32D8(self, work);
    fn_800EA2C0(self->mBaseShape, work);
    for (i = 1; i <= emitter->mDrawTimes; i++) {
        work->mDrawCount++;
        if (JPABaseShape_isDrawParentAhead(self->mBaseShape) && self->mChildShape != NULL) {
            fn_800F27AC(self, work);
        }
        fn_800F2478(self, work);
        if (!JPABaseShape_isDrawParentAhead(self->mBaseShape) && self->mChildShape != NULL) {
            fn_800F27AC(self, work);
        }
    }
}

#pragma cplusplus on
extern "C" void fn_800F2478(JPAResource* self, JPAEmitterWorkData* work) {
    work->mEmitter->mStatus &= ~0x80;
    work->mGlobalPtclSclX = work->mEmitter->mGlobalPtclSclX * JPABaseShape_getBaseSizeX(self->mBaseShape);
    work->mGlobalPtclSclY = work->mEmitter->mGlobalPtclSclY * JPABaseShape_getBaseSizeY(self->mBaseShape);

    u32 type = JPABaseShape_getType(self->mBaseShape);
    if (type == 0) {
        work->mGlobalPtclSclX *= 1.02f;
    } else if (type == 1) {
        work->mGlobalPtclSclX *= 1.02f;
        work->mGlobalPtclSclY *= 0.4f;
    }
    if (self->mExtraShape != NULL && JPAExtraShape_isEnableScale(self->mExtraShape)) {
        work->mPivotX = JPAExtraShape_getScaleCenterX(self->mExtraShape) - 1.0f;
        work->mPivotY = JPAExtraShape_getScaleCenterY(self->mExtraShape) - 1.0f;
    } else {
        work->mPivotX = work->mPivotY = 0.0f;
    }
    work->mDirType = JPABaseShape_getDirType(self->mBaseShape);
    work->mRotType = JPABaseShape_getRotType(self->mBaseShape);
    u8 isCross = JPABaseShape_getType(self->mBaseShape) == 4 || JPABaseShape_getType(self->mBaseShape) == 8;
    work->mDLType = isCross;
    work->mPlaneType = work->mDLType ? 2 : JPABaseShape_getBasePlaneType(self->mBaseShape);
    work->mPrjType = JPABaseShape_isEnableProjection(self->mBaseShape) ? (JPABaseShape_isEnableTexCrdAnm(self->mBaseShape) ? 2 : 1) : 0;
    work->mAlivePtcls = &work->mEmitter->mAlivePtclBase;
    fn_800F2A9C(self);

    for (s32 i = self->mDrawEmitterFuncNum - 1; i >= 0; i--) {
        self->mDrawEmitterFuncs[i](work);
    }
    if (JPABaseShape_isDrawFwdAhead(self->mBaseShape)) {
        for (JPANode* node = work->mEmitter->mAlivePtclBase.mLast; node != NULL; node = node->mPrev) {
            work->mCurNode = node;
            if (self->mDrawParticleFuncs != NULL) {
                for (s32 i = self->mDrawParticleFuncNum - 1; i >= 0; i--) {
                    self->mDrawParticleFuncs[i](work, &node->mObject);
                }
            }
        }
    } else {
        for (JPANode* node = work->mEmitter->mAlivePtclBase.mFirst; node != NULL; node = node->mNext) {
            work->mCurNode = node;
            if (self->mDrawParticleFuncs != NULL) {
                for (s32 i = self->mDrawParticleFuncNum - 1; i >= 0; i--) {
                    self->mDrawParticleFuncs[i](work, &node->mObject);
                }
            }
        }
    }
    GXSetMisc(1, 0); /* GX_MT_XF_FLUSH */
    if (work->mEmitter->mEmitterCallBack != NULL) {
        work->mEmitter->mEmitterCallBack->drawAfter(work->mEmitter);
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800F27AC(JPAResource* self, JPAEmitterWorkData* work) {
    work->mEmitter->mStatus |= 0x80;
    if (JPAChildShape_isInheritedScale(self->mChildShape)) {
        work->mGlobalPtclSclX = work->mEmitter->mGlobalPtclSclX * JPABaseShape_getBaseSizeX(self->mBaseShape);
        work->mGlobalPtclSclY = work->mEmitter->mGlobalPtclSclY * JPABaseShape_getBaseSizeY(self->mBaseShape);
    } else {
        work->mGlobalPtclSclX = work->mEmitter->mGlobalPtclSclX * JPAChildShape_getScaleX(self->mChildShape);
        work->mGlobalPtclSclY = work->mEmitter->mGlobalPtclSclY * JPAChildShape_getScaleY(self->mChildShape);
    }

    u32 type = JPAChildShape_getType(self->mChildShape);
    if (type == 0) {
        work->mGlobalPtclSclX *= 1.02f;
    } else if (type == 1) {
        work->mGlobalPtclSclX *= 1.02f;
        work->mGlobalPtclSclY *= 0.4f;
    }
    work->mPivotX = work->mPivotY = 0.0f;
    work->mDirType = JPAChildShape_getDirType(self->mChildShape);
    work->mRotType = JPAChildShape_getRotType(self->mChildShape);
    u8 isCross = JPAChildShape_getType(self->mChildShape) == 4 || JPAChildShape_getType(self->mChildShape) == 8;
    work->mDLType = isCross;
    work->mPlaneType = work->mDLType ? 2 : JPAChildShape_getBasePlaneType(self->mChildShape);
    work->mPrjType = 0;
    work->mAlivePtcls = &work->mEmitter->mAlivePtclChild;
    fn_800F2D14(self, work);

    for (s32 i = self->mDrawEmitterChildFuncNum - 1; i >= 0; i--) {
        self->mDrawEmitterChildFuncs[i](work);
    }
    if (JPABaseShape_isDrawFwdAhead(self->mBaseShape)) {
        for (JPANode* node = work->mEmitter->mAlivePtclChild.mLast; node != NULL; node = node->mPrev) {
            work->mCurNode = node;
            if (self->mDrawParticleChildFuncs != NULL) {
                for (s32 i = self->mDrawParticleChildFuncNum - 1; i >= 0; i--) {
                    self->mDrawParticleChildFuncs[i](work, &node->mObject);
                }
            }
        }
    } else {
        for (JPANode* node = work->mEmitter->mAlivePtclChild.mFirst; node != NULL; node = node->mNext) {
            work->mCurNode = node;
            if (self->mDrawParticleChildFuncs != NULL) {
                for (s32 i = self->mDrawParticleChildFuncNum - 1; i >= 0; i--) {
                    self->mDrawParticleChildFuncs[i](work, &node->mObject);
                }
            }
        }
    }
    GXSetMisc(1, 0); /* GX_MT_XF_FLUSH */
    if (work->mEmitter->mEmitterCallBack != NULL) {
        work->mEmitter->mEmitterCallBack->drawAfter(work->mEmitter);
    }
}
#pragma cplusplus reset

/* JPAResource::setPTev */
void fn_800F2A9C(JPAResource* self) {
    s32 texCoord = 1; /* GX_TEXCOORD1 */
    u8 tevStages = 1;
    u8 texGens = 1;
    u8 indStages = 0;
    u8 hasPlane = JPABaseShape_getType(self->mBaseShape) == 3 || JPABaseShape_getType(self->mBaseShape) == 7;
    u32 plane = hasPlane ? JPABaseShape_getBasePlaneType(self->mBaseShape) : 0;
    u32 center = self->mExtraShape != NULL
                     ? (JPAExtraShape_getScaleCenterX(self->mExtraShape) + JPAExtraShape_getScaleCenterY(self->mExtraShape) * 3) * 0xC
                     : 0x30;
    u32 posOffset = center + plane * 0x6C;
    u32 crdOffset = (JPABaseShape_getTilingS(self->mBaseShape) + JPABaseShape_getTilingT(self->mBaseShape) * 2) * 8;

    fn_8005B620(9, &lbl_8049C1A0[posOffset], 3);  /* GX_VA_POS */
    fn_8005B620(13, &lbl_8049C300[crdOffset], 2); /* GX_VA_TEX0 */
    fn_8005EF80(0, 0, 0, 0xFF);                   /* GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL */
    if (self->mExTexShape != NULL) {
        if (JPAExTexShape_isUseIndirect(self->mExTexShape)) {
            fn_8005E7CC(0, 1, 2); /* GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP2 */
            fn_8005E688(0, 0, 0); /* GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1 */
            fn_8005E510(1, self->mExTexShape->mData->mIndTexMtx, self->mExTexShape->mData->mIndTexMtxExp); /* GX_ITM_0 */
            fn_8005E4A4(0, 0, 0, 7, 1, 0, 0, 0, 0, 0); /* GX_ITB_STU, GX_ITM_0, GX_ITW_OFF, GX_ITBA_OFF */
            texCoord = 2; /* GX_TEXCOORD2 */
            indStages = 1;
            texGens = 2;
        }
        if (JPAExTexShape_isUseSecondTex(self->mExTexShape)) {
            fn_8005EF80(1, texCoord, 3, 0xFF); /* GX_TEVSTAGE1, GX_TEXMAP3, GX_COLOR_NULL */
            fn_8005EA6C(1, 15, 8, 0, 15);      /* GX_CC_ZERO, GX_CC_TEXC, GX_CC_CPREV, GX_CC_ZERO */
            fn_8005EAB0(1, 7, 4, 0, 7);        /* GX_CA_ZERO, GX_CA_TEXA, GX_CA_APREV, GX_CA_ZERO */
            fn_8005EAF4(1, 0, 0, 0, 1, 0);
            fn_8005EB5C(1, 0, 0, 0, 1, 0);
            tevStages = 2;
            texGens++;
        }
    }
    fn_8005F11C(tevStages);
    fn_8005E8B8(indStages);
    if (JPABaseShape_isClipOn(self->mBaseShape)) {
        GXSetMisc(1, 8); /* GX_MT_XF_FLUSH */
        fn_800601C0(0);  /* GX_CLIP_ENABLE */
    } else {
        fn_800601C0(1); /* GX_CLIP_DISABLE */
    }
    fn_8005B93C(texGens);
}

void fn_800F2D14(JPAResource* self, JPAEmitterWorkData* work) {
    u8 hasPlane = JPAChildShape_getType(self->mChildShape) == 3 || JPAChildShape_getType(self->mChildShape) == 7;
    u32 plane = hasPlane ? JPAChildShape_getBasePlaneType(self->mChildShape) : 0;

    fn_8005B620(9, &lbl_8049C1A0[plane * 0x6C + 0x30], 3); /* GX_VA_POS */
    fn_8005B620(13, lbl_8049C300, 2);                      /* GX_VA_TEX0 */
    fn_8005EF80(0, 0, 1, 0xFF);                            /* GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR_NULL */
    fn_8005B6BC(0, 1, 4, 0x3C, 0, 0x7D); /* GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY */
    fn_8005E8DC(0);
    fn_8005F11C(1);
    fn_8005E8B8(0);
    if (JPAChildShape_isClipOn(self->mChildShape)) {
        GXSetMisc(1, 8); /* GX_MT_XF_FLUSH */
        fn_800601C0(0);  /* GX_CLIP_ENABLE */
    } else {
        fn_800601C0(1); /* GX_CLIP_DISABLE */
    }
    fn_8005B93C(1);
    fn_80092984(&work->mResMgr->mTextures[work->mResource->mTexIdxTbl[JPAChildShape_getTexIdx(self->mChildShape)]]->mTexture, 1);
}

void fn_800F2E78(JPAResource* self, JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    s32 i;

    if (self->mCalcParticleFuncs != NULL) {
        for (i = self->mCalcParticleFuncNum - 1; i >= 0; i--) {
            self->mCalcParticleFuncs[i](work, ptcl);
        }
    }
}

void fn_800F2EEC(JPAResource* self, JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    s32 i;

    if (self->mCalcParticleChildFuncs != NULL) {
        for (i = self->mCalcParticleChildFuncNum - 1; i >= 0; i--) {
            self->mCalcParticleChildFuncs[i](work, ptcl);
        }
    }
}

#pragma cplusplus on
extern "C" void fn_800F2F60(JPAResource* self, JPAEmitterWorkData* work, JPABaseParticle* ptcl) {
    for (s32 i = self->mFieldNum - 1; i >= 0; i--) {
        self->mFieldBlocks[i]->mField->calc(work, self->mFieldBlocks[i], ptcl);
    }
}
#pragma cplusplus reset

/* fn_800EEDCC (JPAKeyBlock) and fn_800EF008 (JPAMath) are in other files in the original: drop dont_inline once this
 * file is split. */
#pragma dont_inline on
/* JPAResource::calcKey */
void fn_800F2FD4(JPAResource* self, JPAEmitterWorkData* work) {
    s32 i;

    for (i = self->mKeyNum - 1; i >= 0; i--) {
        f32 value = fn_800EEDCC(self->mKeyBlocks[i], work->mEmitter->mTick);

        switch (self->mKeyBlocks[i]->mData->mID) {
        case 0:
            work->mEmitter->mRate = value;
            break;
        case 1:
            work->mEmitter->mVolumeSize = value;
            break;
        case 3:
            work->mEmitter->mVolumeMinRad = value;
            break;
        case 4:
            work->mEmitter->mLifeTime = value;
            break;
        case 6:
            work->mEmitter->mAwayFromCenterSpeed = value;
            break;
        case 7:
            work->mEmitter->mAwayFromAxisSpeed = value;
            break;
        case 8:
            work->mEmitter->mDirSpeed = value;
            break;
        case 9:
            work->mEmitter->mSpread = value;
            break;
        case 10:
            work->mEmitter->mScaleOut = value;
            break;
        }
    }
}

#pragma dont_inline on
void fn_800F310C(JPAResource* self, JPAEmitterWorkData* work) {
    Mtx scaleMtx;
    Mtx rotMtx;
    Mtx mtx;
    JPABaseEmitter* emitter;

    work->mVolumeSize = work->mEmitter->mVolumeSize;
    work->mVolumeMinRad = work->mEmitter->mVolumeMinRad;
    work->mVolumeSweep = work->mEmitter->mVolumeSweep;
    work->mDivNumCount = 0;
    work->mVolumeEmitAngleCount = 0;
    work->mVolumeEmitAngleMax = 1;
    work->mDivNum = self->mDynamicsBlock->mData->mDivNumber * 2 + 1;
    fn_80046D7C(scaleMtx, work->mEmitter->mLocalScl.x, work->mEmitter->mLocalScl.y, work->mEmitter->mLocalScl.z);
    fn_800EF008(work->mEmitter->mLocalRot.x * 0xB6, work->mEmitter->mLocalRot.y * 0xB6, work->mEmitter->mLocalRot.z * 0xB6, rotMtx);
    fn_80046D7C(mtx, work->mEmitter->mGlobalScl.x, work->mEmitter->mGlobalScl.y, work->mEmitter->mGlobalScl.z);
    fn_800468F8(work->mEmitter->mGlobalRot, mtx, mtx);
    mtx[0][3] = work->mEmitter->mGlobalTrans.x;
    mtx[1][3] = work->mEmitter->mGlobalTrans.y;
    mtx[2][3] = work->mEmitter->mGlobalTrans.z;
    fn_800468C4(work->mEmitter->mGlobalRot, work->mGlobalSR);
    fn_800468F8(work->mGlobalSR, rotMtx, work->mGlobalRot);
    fn_800468F8(work->mGlobalRot, scaleMtx, work->mEmitterMtx);
    emitter = work->mEmitter;
    work->mEmitterPos.x = emitter->mLocalTrans.x;
    work->mEmitterPos.y = emitter->mLocalTrans.y;
    work->mEmitterPos.z = emitter->mLocalTrans.z;
    emitter = work->mEmitter;
    *(__vec2x32float__*)&work->mPublicScale.x =
        *(const __vec2x32float__*)&emitter->mGlobalScl.x * *(const __vec2x32float__*)&emitter->mLocalScl.x;
    work->mPublicScale.z = emitter->mGlobalScl.z * emitter->mLocalScl.z;
    fn_800EEE60(&work->mEmitter->mLocalDir, work->mDirectionMtx);
    emitter = work->mEmitter;
    work->mGlobalScl.x = emitter->mGlobalScl.x;
    work->mGlobalScl.y = emitter->mGlobalScl.y;
    work->mGlobalScl.z = emitter->mGlobalScl.z;
    fn_80046E84(mtx, &work->mEmitter->mLocalTrans, &work->mGlobalPos);
}
#pragma dont_inline reset

void fn_800F32D8(JPAResource* self, JPAEmitterWorkData* work) {
    Mtx mtx;

    fn_800EF008(work->mEmitter->mLocalRot.x * 0xB6, work->mEmitter->mLocalRot.y * 0xB6, work->mEmitter->mLocalRot.z * 0xB6, mtx);
    fn_800468F8(work->mEmitter->mGlobalRot, mtx, work->mGlobalRot);
    fn_80046ED8(work->mGlobalRot, &work->mEmitter->mLocalDir, &work->mGlobalEmtrDir);
}
#pragma dont_inline reset

JPAResourceLoader* fn_800F3358(JPAResourceLoader* self, const JPAResourceFileHeader* data, JPAResourceManager* resMgr) {
    if (data->mVersion == '2-10') {
        fn_800F3398(self, data, resMgr);
    }
    return self;
}

#pragma push
#pragma dont_inline on
void fn_800F3398(JPAResourceLoader* self, const JPAResourceFileHeader* __restrict data, JPAResourceManager* __restrict resMgr) {
    struct JKRHeap* heap = (struct JKRHeap*)resMgr->mHeap;
    s32 offset;
    s32 i;
    s32 num;
    s32 texNum;
    const JPABlockHeader* texBlock;
    s32 texOffset;
    s32 texIdx;

    resMgr->mResMaxNum = data->mResNum;
    resMgr->mTexMaxNum = data->mTexNum;
    resMgr->mResources = (JPAResource**)fn_80084514(resMgr->mResMaxNum * sizeof(JPAResource*), heap, 0);
    resMgr->mTextures = (JPATexture**)fn_80084514(resMgr->mTexMaxNum * sizeof(JPATexture*), heap, 0);

    offset = sizeof(JPAResourceFileHeader);
    num = data->mResNum;
    for (i = 0; i < num; i++) {
        const JPAResourceHeader* header = (const JPAResourceHeader*)((const u8*)data + offset);
        JPAResource* __restrict resource = (JPAResource*)fn_8008440C(sizeof(JPAResource), heap, 0);
        s32 fieldIdx;
        s32 keyIdx;
        s32 j;

        if (resource != NULL) {
            resource = fn_800F087C(resource);
        }

        resource->mFieldNum = header->mFieldNum;
        resource->mFieldBlocks = resource->mFieldNum != 0
            ? (JPAFieldBlock**)fn_80084514(resource->mFieldNum * sizeof(JPAFieldBlock*), heap, 0) : NULL;
        resource->mKeyNum = header->mKeyNum;
        resource->mKeyBlocks = resource->mKeyNum != 0
            ? (JPAKeyBlock**)fn_80084514(resource->mKeyNum * sizeof(JPAKeyBlock*), heap, 0) : NULL;
        resource->mTexNum = header->mTexNum;
        resource->mTexIdxTbl = NULL;
        resource->mUsrIdx = header->mUsrIdx;
        offset += sizeof(JPAResourceHeader);

        fieldIdx = 0;
        keyIdx = 0;
        for (j = 0; j < header->mBlockNum; j++) {
            const JPABlockHeader* block = (const JPABlockHeader*)((const u8*)data + offset);
            s32 magic = block->mMagic;
            s32 size = block->mSize;

            switch (magic) {
            case 'FLD1': {
                JPAFieldBlock* field = (JPAFieldBlock*)fn_8008440C(sizeof(JPAFieldBlock), heap, 0);
                if (field != NULL) {
                    field = fn_800EE710(field, (const JPAFieldBlockData*)block, heap);
                }
                resource->mFieldBlocks[fieldIdx] = field;
                fieldIdx++;
                break;
            }
            case 'KFA1': {
                JPAKeyBlock* key = (JPAKeyBlock*)fn_8008440C(sizeof(JPAKeyBlock), heap, 0);
                if (key != NULL) {
                    key = fn_800EEDBC(key, (const JPAKeyBlockData*)block);
                }
                resource->mKeyBlocks[keyIdx] = key;
                keyIdx++;
                break;
            }
            case 'BEM1': {
                JPADynamicsBlock* dynamics = (JPADynamicsBlock*)fn_8008440C(sizeof(JPADynamicsBlock), heap, 0);
                if (dynamics != NULL) {
                    dynamics = fn_800EAF38(dynamics, (const JPADynamicsBlockData*)block);
                }
                resource->mDynamicsBlock = dynamics;
                break;
            }
            case 'BSP1': {
                JPABaseShape* baseShape = (JPABaseShape*)fn_8008440C(0x14, heap, 0);
                if (baseShape != NULL) {
                    baseShape = fn_800EA1AC(baseShape, (const u8*)block, heap);
                }
                resource->mBaseShape = baseShape;
                break;
            }
            case 'ESP1': {
                JPAExtraShape* extraShape = (JPAExtraShape*)fn_8008440C(sizeof(JPAExtraShape), heap, 0);
                if (extraShape != NULL) {
                    extraShape = fn_800EC9E8(extraShape, (const JPAExtraShapeData*)block);
                }
                resource->mExtraShape = extraShape;
                break;
            }
            case 'SSP1': {
                JPAChildShape* childShape = (JPAChildShape*)fn_8008440C(sizeof(JPAChildShape), heap, 0);
                if (childShape != NULL) {
                    childShape = fn_800EA584(childShape, (const JPAChildShapeData*)block);
                }
                resource->mChildShape = childShape;
                break;
            }
            case 'ETX1': {
                JPAExTexShape* exTexShape = (JPAExTexShape*)fn_8008440C(sizeof(JPAExTexShape), heap, 0);
                if (exTexShape != NULL) {
                    exTexShape = fn_800EC5A4(exTexShape, (const JPAExTexShapeData*)block);
                }
                resource->mExTexShape = exTexShape;
                break;
            }
            case 'TDB1':
                resource->mTexIdxTbl = (const u16*)(block + 1);
                break;
            }

            offset += size;
        }

        fn_800F08EC(resource, heap);
        fn_800F3884(resMgr, resource);
    }

    texOffset = data->mTexOffset;
    texNum = data->mTexNum;
    for (texIdx = 0; texIdx < texNum; texIdx++) {
        s32 size;
        JPATexture* texture;

        texBlock = (const JPABlockHeader*)((const u8*)data + texOffset);
        size = texBlock->mSize;
        texture = (JPATexture*)fn_8008440C(sizeof(JPATexture), heap, 0);
        if (texture != NULL) {
            texture = fn_800F3920(texture, (const JPATextureData*)texBlock);
        }
        fn_800F38A4(resMgr, texture);
        texOffset += size;
    }
}
#pragma pop

/* fn_800F3358 is in another file in the original (JPAResourceLoader): drop dont_inline once this file is split. */
#pragma dont_inline on
JPAResourceManager* fn_800F3750(JPAResourceManager* self, const void* data, void* heap) {
    JPAResourceLoader loader;

    self->mResources = NULL;
    self->mTextures = NULL;
    self->mResMaxNum = 0;
    self->mResRegNum = 0;
    self->mTexMaxNum = 0;
    self->mTexRegNum = 0;
    self->mHeap = heap;
    fn_800F3358(&loader, data, self);
    return self;
}
#pragma dont_inline reset
JPAResource* fn_800F37A8(JPAResourceManager* self, u16 userIndex) {
    JPAResource** resources;
    u16 resNum;
    u16 i;

    resNum = self->mResRegNum;
    resources = self->mResources;
    for (i = 0; i < resNum; i++) {
        JPAResource* resource = resources[i];
        if (userIndex == resource->mUsrIdx) {
            return resource;
        }
    }
    return NULL;
}

const ResTIMG* fn_800F37E8(JPAResourceManager* self, const ResTIMG* img, const char* name) {
    const ResTIMG* oldImg = NULL;
    s32 i;
    for (i = 0; i < self->mTexRegNum; i++) {
        if (fn_8006D828(name, self->mTextures[i]->mData->mName) == 0) {
            JUTTexture* texture = &self->mTextures[i]->mTexture;
            oldImg = texture->mTexInfo;
            fn_800923D8(texture, img, 0);
            break;
        }
    }
    return oldImg;
}

void fn_800F3884(JPAResourceManager* self, JPAResource* resource) {
    self->mResources[self->mResRegNum] = resource;
    self->mResRegNum++;
}

void fn_800F38A4(JPAResourceManager* self, JPATexture* texture) {
    self->mTextures[self->mTexRegNum] = texture;
    self->mTexRegNum++;
}

u32 fn_800F38C4(JPAResourceManager* self, u16 userIndex) {
    u32 userWork = 0;
    JPAResource* resource = fn_800F37A8(self, userIndex);
    if (resource != NULL) {
        userWork = JPADynamicsBlock_getResUserWork(JPAResource_getDyn(resource));
    }
    return userWork;
}

JPATexture* fn_800F3920(JPATexture* self, const JPATextureData* data) {
    self->vtable = lbl_8049C3A8;
    JUTTexture_init(&self->mTexture);
    self->mData = data;
    fn_800923D8(&self->mTexture, (const ResTIMG*)self->mData->mImg, 0);
    return self;
}

JPATexture* fn_800F3988(JPATexture* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049C3A8;
        dtor_80092364(&self->mTexture, -1);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

