/* Functions from 0x800BB618 to 0x800BDA0C, found by decomp-toolkit. */
#include "common.h"
typedef struct JSUIosBase {
    /* 0x00 */ void* vtbl;
    /* 0x04 */ u8 mState;
} JSUIosBase;

typedef struct Handler {
    /* 0x00 */ void* vtable;
} Handler;
typedef struct HandlerTable {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 unk_0x04;
    /* 0x008 */ Handler* handlers[240];
} HandlerTable;


/* J3D's material blocks. */
typedef struct J3DTevOrder {
    /* 0x00 */ u8 mTexCoord;
    /* 0x01 */ u8 mTexMap;
    /* 0x02 */ u8 mColorChan;
    /* 0x03 */ u8 pad;
} J3DTevOrder; // size 0x4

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

typedef enum J3DError {
    kJ3DError_Success = 0,
    kJ3DError_Alloc = 4
} J3DError;

typedef struct J3DDisplayListObj {
    /* 0x00 */ void* mpDisplayList[2];
    /* 0x08 */ u32 mSize;
    /* 0x0C */ u32 mMaxSize;
} J3DDisplayListObj; // size 0x10

typedef struct J3DIndBlockVtbl {
    /* 0x00 */ void* unk_0x00[5];
    /* 0x14 */ s32 (*countDLSize)(J3DIndBlock* self);
} J3DIndBlockVtbl;

/* The blocks' base classes, for their virtual functions */
#pragma cplusplus on
class J3DColorBlock {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual s32 countDLSize();
};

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
    /* 0x30 */ virtual s32 countDLSize();
};

class J3DTevBlock {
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
    /* 0x2C */ virtual void patchTexNo();
    /* 0x30 */ virtual void patchTevReg();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual s32 countDLSize();
};

/* J3DIndBlock itself is a C struct, for the constructors below */
class J3DIndBlockBase {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual s32 countDLSize();
};

class J3DPEBlock {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual s32 countDLSize();
};

typedef struct J3DMaterial {
    /* 0x00 vtable */
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void load();
    /* 0x04 */ struct J3DMaterial* mNext;
    /* 0x08 */ void* mShape;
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
    /* 0x40 */ u8 unk_0x40[0x8];
    /* 0x48 */ J3DDisplayListObj* mSharedDLObj;
} J3DMaterial;

#pragma cplusplus reset

typedef struct J3DSys {
    /* 0x00 */ u8 unk_0x00[0x34];
    /* 0x34 */ u32 mFlags;
    /* 0x38 */ struct J3DModel* mModel;
    /* 0x3C */ void* mMatPacket;
    /* 0x40 */ struct J3DShapePacket* mShapePacket;
    /* 0x44 */ u8 unk_0x44[0x10];
    /* 0x54 */ u32 mMaterialMode;
    /* 0x58 */ u8 unk_0x58[0xAC];
    /* 0x104 */ void* mModelDrawMtx;
    /* 0x108 */ void* mModelNrmMtx;
    /* 0x10C */ void* mVtxPos;
    /* 0x110 */ void* mVtxNrm;
    /* 0x114 */ void* mVtxCol;
} J3DSys;

typedef struct J3DVertexData {
    /* 0x00 */ u32 mVtxNum;
    /* 0x04 */ u32 mNrmNum;
    /* 0x08 */ u32 mColNum;
    /* 0x0C */ u32 unk_0x0C;
    /* 0x10 */ u32 mPacketNum;
    /* 0x14 */ void* mVtxAttrFmtList;
    /* 0x18 */ void* mVtxPosArray;
    /* 0x1C */ void* mVtxNrmArray;
    /* 0x20 */ void* mVtxNBTArray;
    /* 0x24 */ void* mVtxColorArray[2];
    /* 0x2C */ void* mVtxTexCoordArray[8];
    /* 0x4C */ u8 mVtxPosFrac;
    /* 0x50 */ s32 mVtxPosType; /* GXCompType */
    /* 0x54 */ u8 mVtxNrmFrac;
    /* 0x58 */ s32 mVtxNrmType; /* GXCompType */
} J3DVertexData; // size 0x5C

typedef enum GXAttr {
    GX_VA_PNMTXIDX = 0,
    GX_VA_POS = 9,
    GX_VA_NRM = 10,
    GX_VA_CLR0 = 11,
    GX_VA_CLR1 = 12,
    GX_VA_TEX0 = 13,
    GX_VA_TEX1 = 14,
    GX_VA_TEX2 = 15,
    GX_VA_TEX3 = 16,
    GX_VA_TEX4 = 17,
    GX_VA_TEX5 = 18,
    GX_VA_TEX6 = 19,
    GX_VA_TEX7 = 20,
    GX_VA_NBT = 25,
    GX_VA_NULL = 0xFF
} GXAttr;

typedef enum GXAttrType {
    GX_NONE = 0,
    GX_DIRECT = 1,
    GX_INDEX8 = 2,
    GX_INDEX16 = 3
} GXAttrType;

typedef enum GXCompType {
    GX_U8 = 0,
    GX_S8 = 1,
    GX_U16 = 2,
    GX_S16 = 3,
    GX_F32 = 4
} GXCompType;

typedef struct GXVtxDescList {
    /* 0x00 */ GXAttr attr;
    /* 0x04 */ GXAttrType type;
} GXVtxDescList; // size 0x8

typedef struct GXVtxAttrFmtList {
    /* 0x00 */ GXAttr attr;
    /* 0x04 */ s32 cnt; /* GXCompCnt */
    /* 0x08 */ GXCompType type;
    /* 0x0C */ u8 frac;
} GXVtxAttrFmtList; // size 0x10

void fn_80071800(s32 attr, void* base_ptr, u8 stride); /* GDSetArray */
void fn_80071A0C(s32 attr, u32 base, u8 stride);       /* GDSetArrayRaw */

static inline void* J3DVertexData_getVtxColorArray(const J3DVertexData* self, u8 idx) {
    return self->mVtxColorArray[idx];
}

static inline void* J3DVertexData_getVtxTexCoordArray(const J3DVertexData* self, u8 idx) {
    return self->mVtxTexCoordArray[idx];
}

static inline void J3DSys_setVtxPos(J3DSys* self, void* vtxPos) {
    self->mVtxPos = vtxPos;
}

static inline void J3DSys_setVtxNrm(J3DSys* self, void* vtxNrm) {
    self->mVtxNrm = vtxNrm;
}

static inline void J3DSys_setVtxCol(J3DSys* self, void* vtxCol) {
    self->mVtxCol = vtxCol;
}

typedef struct J3DVertexBuffer {
    /* 0x00 */ J3DVertexData* mVtxData;
    /* 0x04 */ void* mVtxPosArray[2];
    /* 0x0C */ void* mVtxNrmArray[2];
    /* 0x14 */ void* mVtxColArray[2];
    /* 0x1C */ void* mTransformedVtxPosArray[2];
    /* 0x24 */ void* mTransformedVtxNrmArray[2];
    /* 0x2C */ void* mCurrentVtxPos;
    /* 0x30 */ void* mCurrentVtxNrm;
    /* 0x34 */ void* mCurrentVtxCol;
} J3DVertexBuffer; // size 0x38

typedef struct J3DDrawMtxData {
    /* 0x00 */ u16 mEntryNum;
    /* 0x04 */ u8* mDrawMtxFlag;
    /* 0x08 */ u16* mDrawMtxIndex;
} J3DDrawMtxData; // size 0xC

#pragma cplusplus on
class J3DShapeMtx {
public:
    /* 0x00 vtable */
    /* 0x08 */ virtual ~J3DShapeMtx();
    /* 0x0C */ virtual u32 getType() const;
    /* 0x10 */ virtual u32 getUseMtxNum() const;
    /* 0x14 */ virtual u16 getUseMtxIndex(u16 idx) const;
    /* 0x18 */ virtual void load() const;
    /* 0x1C */ virtual void calcNBTScale(const f32* scale, f32 (*nrmMtx)[3][3], f32 (*bumpMtx)[3][3]);
};

typedef struct J3DShape {
    /* 0x00 vtable */
    /* 0x08 */ virtual void draw() const;
    /* 0x0C */ virtual void drawFast() const;
    /* 0x04 */ J3DMaterial* mMaterial;
    /* 0x08 */ u16 mIndex;
    /* 0x0A */ u16 mMtxGroupNum;
    /* 0x0C */ u32 mFlags;
    /* 0x10 */ f32 mRadius;
    /* 0x14 */ f32 mMin[3];
    /* 0x20 */ f32 mMax[3];
    /* 0x2C */ u8* mVcdVatCmd;
    /* 0x30 */ void* mVtxDesc;
    /* 0x34 */ u8 mHasNBT;
    /* 0x38 */ J3DShapeMtx** mShapeMtx;
    /* 0x3C */ void** mShapeDraw;
    /* 0x40 */ u32 mCurrentMtx[2];
    /* 0x48 */ u8 mHasPNMTXIdx;
    /* 0x4C */ J3DVertexData* mVertexData;
    /* 0x50 */ J3DDrawMtxData* mDrawMtxData;
    /* 0x54 */ u8* mScaleFlagArray;
    /* 0x58 */ void** mDrawMtx;
    /* 0x5C */ void** mNrmMtx;
    /* 0x60 */ u32* mCurrentViewNo;
    /* 0x64 */ u32 mBumpMtxOffset;
} J3DShape; // size 0x68
#pragma cplusplus reset

extern u32 lbl_8053A9C0;       /* the default view number */
extern const f32 lbl_8053BB90; /* 0.0f */

/* J3DPacket's fields, then J3DDrawPacket's */
typedef struct J3DDrawPacket {
    /* 0x00 */ void* vtbl;
    /* 0x04 */ struct J3DDrawPacket* mpNextPacket;
    /* 0x08 */ struct J3DDrawPacket* mpFirstChild;
    /* 0x0C */ void* mpUserData;
    /* 0x10 */ u32 mFlags;
    /* 0x14 */ u8 unk_0x14[0xC];
    /* 0x20 */ J3DDisplayListObj* mpDisplayListObj;
    /* 0x24 */ void* mpTexMtxObj;
} J3DDrawPacket; // size 0x28

typedef struct J3DMtxBuffer {
    /* 0x00 */ void* mJointTree;
    /* 0x04 */ u8* mpScaleFlagArr;
    /* 0x08 */ u8* mpEvlpScaleFlagArr;
    /* 0x0C */ void* mpAnmMtx;
    /* 0x10 */ void* mpWeightEvlpMtx;
    /* 0x14 */ void** mpDrawMtxArr[2];
    /* 0x1C */ void** mpNrmMtxArr[2];
    /* 0x24 */ void*** mpBumpMtxArr[2];
    /* 0x2C */ u32 unk_0x2C;
    /* 0x30 */ u32 mCurrentViewNo;
} J3DMtxBuffer; // size 0x34

typedef struct J3DModel {
    /* 0x00 */ void* vtable;
    /* 0x04 */ struct J3DModelData* mModelData;
    /* 0x08 */ u32 mFlags;
    /* 0x0C */ u8 unk_0x0C[0x78];
    /* 0x84 */ J3DMtxBuffer* mMtxBuffer;
    /* 0x88 */ J3DVertexBuffer mVertexBuffer;
} J3DModel; // the rest is in text_800C2710.c

typedef struct J3DShapePacket {
    /* 0x00 */ J3DDrawPacket base;
    /* 0x28 */ J3DShape* mpShape;
    /* 0x2C */ J3DMtxBuffer* mpMtxBuffer;
    /* 0x30 */ void* mpBaseMtxPtr;
    /* 0x34 */ u32 mDiffFlag;
    /* 0x38 */ J3DModel* mpModel;
} J3DShapePacket; // size 0x3C

typedef struct J3DMatPacket {
    /* 0x00 */ J3DDrawPacket base;
    /* 0x28 */ J3DShapePacket* mpInitShapePacket;
    /* 0x2C */ J3DShapePacket* mpShapePacket;
    /* 0x30 */ J3DMaterial* mpMaterial;
    /* 0x34 */ u32 mDiffFlag;
    /* 0x38 */ void* mpTexture;
    /* 0x3C */ void* mpMaterialAnm;
} J3DMatPacket; // size 0x40

#pragma cplusplus on
class J3DDrawBuffer {
public:
    typedef int (J3DDrawBuffer::*SortFunc)(J3DMatPacket* packet);

    /* 0x00 */ J3DDrawPacket** mpBuffer;
    /* 0x04 */ u32 mEntryTableSize;
    /* 0x08 */ u32 mDrawMode;
    /* 0x0C */ u32 mSortMode;
};

extern "C" {
extern J3DDrawBuffer::SortFunc lbl_8049A840[6]; /* J3DDrawBuffer::sortFuncTable */
}
#pragma cplusplus reset

void* memcpy(void* dst, const void* src, u32 n);
void fn_80040F90(void* addr, u32 size); /* DCStoreRange */

extern u8 lbl_8049A3D8[];   /* J3DShapePacket's vtable */
extern u8 lbl_8049A400[];   /* J3DDrawPacket's vtable */
extern u8 lbl_8049A414[];   /* J3DPacket's vtable */
extern void* lbl_8053A9D8;  /* J3DShape::sOldVcdVatCmd */

void fn_800BCB84(J3DShapePacket* self); /* J3DShapePacket::drawFast */
void fn_800BCFD0(J3DShape* self);       /* J3DShape::loadVtxArray */
void fn_800BD36C(const J3DShape* self); /* J3DShape::loadPreDrawSetting */

/* J3DPacket::J3DPacket */
static inline J3DDrawPacket* J3DPacket_ct(J3DDrawPacket* self) {
    self->vtbl = lbl_8049A414;
    self->mpNextPacket = NULL;
    self->mpFirstChild = NULL;
    self->mpUserData = NULL;
    return self;
}

/* J3DDrawPacket::J3DDrawPacket */
static inline J3DDrawPacket* J3DDrawPacket_ct(J3DDrawPacket* self) {
    J3DPacket_ct(self);
    self->vtbl = lbl_8049A400;
    self->mFlags = 0;
    self->mpDisplayListObj = NULL;
    self->mpTexMtxObj = NULL;
    return self;
}

void dtor_80084580(void* ptr); /* operator delete */

typedef struct SinCosEntry {
    /* 0x00 */ f32 sin;
    /* 0x04 */ f32 cos;
} SinCosEntry;

typedef struct J3DTextureSRTInfo {
    /* 0x00 */ f32 mScaleX;
    /* 0x04 */ f32 mScaleY;
    /* 0x08 */ s16 mRotation;
    /* 0x0C */ f32 mTranslationX;
    /* 0x10 */ f32 mTranslationY;
} J3DTextureSRTInfo; // size 0x14

typedef struct Vec3f {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} Vec3f;

typedef struct J3DTransformInfo {
    /* 0x00 */ Vec3f mScale;
    /* 0x0C */ s16 mRotationX;
    /* 0x0E */ s16 mRotationY;
    /* 0x10 */ s16 mRotationZ;
    /* 0x14 */ Vec3f mTranslate;
} J3DTransformInfo; // size 0x20

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */

extern const f32 lbl_8053BB80; /* 0.0f */
extern const f32 lbl_8053BB84; /* 1.0f */
extern const f32 lbl_8053BB88; /* 0.5f */


static inline f32 square(f32 x) {
    return x * x;
}

/* JMAFastSqrt */
static inline f32 fastSqrt(f32 x) {
    if (x > lbl_8053BB80) {
        f32 guess = __frsqrte(x);
        return guess * x;
    }
    return x;
}

extern J3DSys lbl_80536C50;                   /* j3dSys */
extern const J3DIndTexMtx lbl_804634D4;       /* j3dDefaultIndTexMtxInfo */
extern J3DIndTevStageInfo lbl_80463504;       /* j3dDefaultIndTevStageInfo */
extern const J3DTevOrder lbl_8053BBB4;        /* j3dDefaultTevOrderInfo */
extern J3DIndBlockVtbl lbl_8049A54C;          /* J3DIndBlockNull's vtable */
extern J3DIndBlockVtbl lbl_8049A598;          /* J3DIndBlock's vtable */
extern J3DIndBlockVtbl lbl_8049B8E4;          /* J3DIndBlockFull's vtable */

void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */
void* fn_80084370(u32 size);                                                /* operator new */
void fn_800BC2DC(J3DDisplayListObj* self);             /* J3DDisplayListObj::callDL */

typedef struct GDLObj {
    /* 0x00 */ u8* start;
    /* 0x04 */ u32 length;
    /* 0x08 */ u8* ptr;
    /* 0x0C */ u8* top;
} GDLObj; // size 0x10

extern GDLObj lbl_80536E7C;  /* J3DDisplayListObj::sGDLObj */
extern GDLObj* lbl_8053A760; /* __GDCurrentDL */
extern BOOL lbl_8053A9C8;    /* J3DDisplayListObj::sInterruptFlag */

BOOL OSDisableInterrupts(void);
BOOL OSRestoreInterrupts(BOOL level);
void fn_8005FC54(void* list, u32 size);                    /* GXCallDisplayList */
void fn_80071098(GDLObj* dl, void* start, u32 length);     /* GDInitGDLObj */
void fn_800710B0(void);                                    /* GDFlushCurrToMem */
void fn_800710DC(void);                                    /* GDPadCurr32 */
void fn_80071204(void* attrPtr);                           /* GDSetVtxDescv */
void fn_800D11BC(s32 vtxfmt, void* list, u8 hasNBT);       /* J3DGDSetVtxAttrFmtv */
s32 OSDisableScheduler(void);
s32 OSEnableScheduler(void);

extern BOOL lbl_8053A9D0; /* J3DShape::makeVcdVatCmd's sInterruptFlag */
extern s8 lbl_8053A9D4;   /* its init guard */

typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
    f32 f32;
} PPCWGPipe;

volatile PPCWGPipe GXWGFifo : 0xCC008000;

static inline void J3DLoadCPCmd(u8 addr, u32 val) {
    GXWGFifo.u8 = 0x08; /* GX_CMD_LOAD_CP_REG */
    GXWGFifo.u8 = addr;
    GXWGFifo.u32 = val;
}

/* J3DShape::loadCurrentMtx */
static inline void J3DShape_loadCurrentMtx(const J3DShape* self) {
    J3DLoadCPCmd(0x30, self->mCurrentMtx[0]);
    J3DLoadCPCmd(0x40, self->mCurrentMtx[1]);
    GXWGFifo.u8 = 0x10; /* GX_CMD_LOAD_XF_REG */
    GXWGFifo.u16 = 1;
    GXWGFifo.u16 = 0x1018;
    GXWGFifo.u32 = self->mCurrentMtx[0];
    GXWGFifo.u32 = self->mCurrentMtx[1];
}

extern u32 lbl_8053AA08; /* J3DShapeMtx::sCurrentPipeline */

static inline void J3DLoadArrayBasePtr(u8 attr, const void* ptr) {
    J3DLoadCPCmd(0xA0 + attr, (u32)ptr & 0x7FFFFFFF);
}

/* J3DShape::setArrayAndBindPipeline */
static inline void J3DShape_setArrayAndBindPipeline(const J3DShape* self) {
    lbl_8053AA08 = (self->mFlags >> 2) & 7;
    J3DLoadArrayBasePtr(0, lbl_80536C50.mVtxPos);
    if (!self->mHasNBT) {
        J3DLoadArrayBasePtr(1, lbl_80536C50.mVtxNrm);
    }
    J3DLoadArrayBasePtr(2, lbl_80536C50.mVtxCol);
}

void fn_800E3968(const void* self); /* J3DShapeDraw::draw */

void fn_800BB774(const J3DVertexBuffer* self); /* J3DVertexBuffer::setArray */
void fn_800DF908(struct J3DModelData* self);   /* J3DModelData::syncJ3DSysFlags */
extern u8 lbl_8053AA11;                     /* J3DShapeMtx::sLODFlag */
extern struct J3DTexGenBlock* lbl_8053AA20; /* J3DDifferedTexMtx::sTexGenBlock */
extern void* lbl_8053AA24;                  /* J3DDifferedTexMtx::sTexMtxObj */

#define J3DMdlFlag_SkinPosCpu 0x4
#define J3DMdlFlag_SkinNrmCpu 0x8
#define J3DMdlFlag_EnableLOD 0x10

#define J3DShpFlag_SkinPosCpu 0x4
#define J3DShpFlag_SkinNrmCpu 0x8
#define J3DShpFlag_EnableLod 0x100

#define J3DPktFlag_Hidden 0x10

#pragma cplusplus on
static inline bool J3DShape_checkFlag(const J3DShape* self, u32 flag) {
    return (self->mFlags & flag) ? true : false;
}

/* J3DShapePacket::prepareDraw */
static inline void J3DShapePacket_prepareDraw(J3DShapePacket* self) {
    fn_800BB774(&self->mpModel->mVertexBuffer);
    lbl_80536C50.mModel = self->mpModel;
    lbl_80536C50.mShapePacket = self;
    lbl_8053AA11 = (self->mpModel->mFlags & J3DMdlFlag_EnableLOD) != 0;

    if (self->mpModel->mFlags & J3DMdlFlag_SkinPosCpu) {
        self->mpShape->mFlags |= J3DShpFlag_SkinPosCpu;
    } else {
        self->mpShape->mFlags &= ~J3DShpFlag_SkinPosCpu;
    }

    if ((self->mpModel->mFlags & J3DMdlFlag_SkinNrmCpu) && !J3DShape_checkFlag(self->mpShape, J3DShpFlag_EnableLod)) {
        self->mpShape->mFlags |= J3DShpFlag_SkinNrmCpu;
    } else {
        self->mpShape->mFlags &= ~J3DShpFlag_SkinNrmCpu;
    }

    self->mpShape->mCurrentViewNo = &self->mpMtxBuffer->mCurrentViewNo;
    self->mpShape->mScaleFlagArray = self->mpMtxBuffer->mpScaleFlagArr;
    self->mpShape->mDrawMtx = self->mpMtxBuffer->mpDrawMtxArr[1];
    if (!self->mpShape->mHasNBT) {
        self->mpShape->mNrmMtx = self->mpMtxBuffer->mpNrmMtxArr[1];
    } else {
        self->mpShape->mNrmMtx = self->mpMtxBuffer->mpBumpMtxArr[1][self->mpShape->mBumpMtxOffset];
    }
    fn_800DF908(self->mpModel->mModelData);
}
#pragma cplusplus reset

void fn_800BB618(J3DVertexData* self) {
    self->mVtxNum = 0;
    self->mNrmNum = 0;
    self->mColNum = 0;
    self->unk_0x0C = 0;
    self->mPacketNum = 0;
    self->mVtxAttrFmtList = NULL;
    self->mVtxPosArray = NULL;
    self->mVtxNrmArray = NULL;
    self->mVtxNBTArray = NULL;
    self->mVtxColorArray[0] = NULL;
    self->mVtxColorArray[1] = NULL;
    self->mVtxTexCoordArray[0] = NULL;
    self->mVtxTexCoordArray[1] = NULL;
    self->mVtxTexCoordArray[2] = NULL;
    self->mVtxTexCoordArray[3] = NULL;
    self->mVtxTexCoordArray[4] = NULL;
    self->mVtxTexCoordArray[5] = NULL;
    self->mVtxTexCoordArray[6] = NULL;
    self->mVtxTexCoordArray[7] = NULL;
    self->mVtxPosFrac = 0;
    self->mVtxPosType = 4; /* GX_F32 */
    self->mVtxNrmFrac = 0;
    self->mVtxNrmType = 4; /* GX_F32 */
}

void fn_800BB680(J3DVertexBuffer* self, J3DVertexData* data) {
    self->mVtxData = data;
    self->mVtxPosArray[0] = data->mVtxPosArray;
    self->mVtxNrmArray[0] = data->mVtxNrmArray;
    self->mVtxColArray[0] = data->mVtxColorArray[0];
    self->mVtxPosArray[1] = NULL;
    self->mVtxNrmArray[1] = NULL;
    self->mVtxColArray[1] = NULL;
    self->mTransformedVtxPosArray[0] = data->mVtxPosArray;
    self->mTransformedVtxNrmArray[0] = data->mVtxNrmArray;
    self->mTransformedVtxPosArray[1] = NULL;
    self->mTransformedVtxNrmArray[1] = NULL;
    self->mCurrentVtxPos = self->mVtxPosArray[0];
    self->mCurrentVtxNrm = self->mVtxNrmArray[0];
    self->mCurrentVtxCol = self->mVtxColArray[0];
}

void fn_800BB6E0(J3DVertexBuffer* self) {
    self->mVtxData = NULL;
    self->mVtxPosArray[0] = self->mVtxPosArray[1] = NULL;
    self->mVtxNrmArray[0] = self->mVtxNrmArray[1] = NULL;
    self->mVtxColArray[0] = self->mVtxColArray[1] = NULL;
    self->mTransformedVtxPosArray[0] = self->mTransformedVtxPosArray[1] = NULL;
    self->mTransformedVtxNrmArray[0] = self->mTransformedVtxNrmArray[1] = NULL;
    self->mCurrentVtxPos = NULL;
    self->mCurrentVtxNrm = NULL;
    self->mCurrentVtxCol = NULL;
    self->mCurrentVtxPos = self->mVtxPosArray[0];
    self->mCurrentVtxNrm = self->mVtxNrmArray[0];
    self->mCurrentVtxCol = self->mVtxColArray[0];
}

J3DVertexBuffer* dtor_800BB738(J3DVertexBuffer* self, s16 shouldDelete) {
    if (self != NULL) {
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma auto_inline off /* J3DVertex: J3DPacket, a separate file, calls this */
/* J3DShapePacket::prepareDraw calls it: J3DPacket was probably its own file (from fn_800BC19C).
   Drop the pragmas once this file is split there. */
#pragma auto_inline off
void fn_800BB774(const J3DVertexBuffer* self) {
    J3DSys_setVtxPos(&lbl_80536C50, self->mCurrentVtxPos);
    J3DSys_setVtxNrm(&lbl_80536C50, self->mCurrentVtxNrm);
    J3DSys_setVtxCol(&lbl_80536C50, self->mCurrentVtxCol);
}
#pragma auto_inline reset
#pragma auto_inline reset

void fn_800BB798(J3DDrawMtxData* self) {
    self->mEntryNum = 0;
    self->mDrawMtxFlag = NULL;
    self->mDrawMtxIndex = NULL;
}

void* fn_800BB7AC(void* self, s16 shouldDelete) {
    if (self != NULL) {
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_800BB7E8(f32 (*mtx)[4]) {
    f32 x = square(mtx[0][0]) + square(mtx[1][0]) + square(mtx[2][0]);
    f32 y = square(mtx[0][1]) + square(mtx[1][1]) + square(mtx[2][1]);
    f32 z = square(mtx[0][2]) + square(mtx[1][2]) + square(mtx[2][2]);

    if (x > lbl_8053BB80) {
        x = fastSqrt(x);
    }
    if (y > lbl_8053BB80) {
        y = fastSqrt(y);
    }
    if (z > lbl_8053BB80) {
        z = fastSqrt(z);
    }
    mtx[0][0] = x;
    mtx[0][1] = lbl_8053BB80;
    mtx[0][2] = lbl_8053BB80;
    mtx[1][0] = lbl_8053BB80;
    mtx[1][1] = y;
    mtx[1][2] = lbl_8053BB80;
    mtx[2][0] = lbl_8053BB80;
    mtx[2][1] = lbl_8053BB80;
    mtx[2][2] = z;
}

extern const Vec3f lbl_80463444;
void fn_8004704C(const Vec3f* src, Vec3f* unit); /* PSVECNormalize */
void fn_800BB8D8(f32 (*mtx)[4]) {
    f32 x = mtx[0][0] * mtx[0][0] + mtx[1][0] * mtx[1][0] + mtx[2][0] * mtx[2][0];
    f32 z = mtx[0][2] * mtx[0][2] + mtx[1][2] * mtx[1][2] + mtx[2][2] * mtx[2][2];
    Vec3f axis;

    if (x > lbl_8053BB80) {
        x = fastSqrt(x);
    }
    if (z > lbl_8053BB80) {
        z = fastSqrt(z);
    }

    axis = lbl_80463444;
    axis.y = -mtx[2][1];
    axis.z = mtx[1][1];
    fn_8004704C(&axis, &axis);

    mtx[0][0] = x;
    mtx[0][2] = lbl_8053BB80;
    mtx[1][0] = lbl_8053BB80;
    mtx[1][2] = axis.y * z;
    mtx[2][0] = lbl_8053BB80;
    mtx[2][2] = axis.z * z;
}

void fn_800BBADC(const J3DTransformInfo* __restrict info, f32 (*__restrict dst)[4]) {
    f32 cosX = lbl_8052EBC0[(u16)info->mRotationX >> 5].cos;
    f32 cosY = lbl_8052EBC0[(u16)info->mRotationY >> 5].cos;
    f32 cosZ = lbl_8052EBC0[(u16)info->mRotationZ >> 5].cos;
    f32 sinX = lbl_8052EBC0[(u16)info->mRotationX >> 5].sin;
    f32 sinY = lbl_8052EBC0[(u16)info->mRotationY >> 5].sin;
    f32 sinZ = lbl_8052EBC0[(u16)info->mRotationZ >> 5].sin;
    f32 cosXsinZ = cosX * sinZ;
    f32 sinXcosZ = sinX * cosZ;
    f32 sinXsinZ = sinX * sinZ;
    f32 cosXcosZ = cosX * cosZ;

    dst[2][0] = -sinY;
    dst[0][0] = cosZ * cosY;
    dst[1][0] = sinZ * cosY;
    dst[2][1] = cosY * sinX;
    dst[2][2] = cosY * cosX;
    dst[0][1] = sinXcosZ * sinY - cosXsinZ;
    dst[1][2] = cosXsinZ * sinY - sinXcosZ;
    dst[0][2] = cosXcosZ * sinY + sinXsinZ;
    dst[1][1] = sinXsinZ * sinY + cosXcosZ;
    dst[0][3] = info->mTranslate.x;
    dst[1][3] = info->mTranslate.y;
    dst[2][3] = info->mTranslate.z;
}

void fn_800BBB8C(s16 rotX, s16 rotY, s16 rotZ, f32 x, f32 y, f32 z, f32 (*dst)[4]) {
    f32 sinX = lbl_8052EBC0[(u16)rotX >> 5].sin;
    f32 cosX = lbl_8052EBC0[(u16)rotX >> 5].cos;
    f32 sinY = lbl_8052EBC0[(u16)rotY >> 5].sin;
    f32 cosY = lbl_8052EBC0[(u16)rotY >> 5].cos;
    f32 sinZ = lbl_8052EBC0[(u16)rotZ >> 5].sin;
    f32 cosZ = lbl_8052EBC0[(u16)rotZ >> 5].cos;
    f32 cosXsinZ;
    f32 sinXcosZ;
    f32 sinXsinZ;
    f32 cosXcosZ;

    dst[2][0] = -sinY;
    dst[0][0] = cosZ * cosY;
    dst[1][0] = sinZ * cosY;
    dst[2][1] = cosY * sinX;
    dst[2][2] = cosY * cosX;
    cosXsinZ = cosX * sinZ;
    sinXcosZ = sinX * cosZ;
    dst[0][1] = sinXcosZ * sinY - cosXsinZ;
    dst[1][2] = cosXsinZ * sinY - sinXcosZ;
    sinXsinZ = sinX * sinZ;
    cosXcosZ = cosX * cosZ;
    dst[0][2] = cosXcosZ * sinY + sinXsinZ;
    dst[1][1] = sinXsinZ * sinY + cosXcosZ;
    dst[0][3] = x;
    dst[1][3] = y;
    dst[2][3] = z;
}

void fn_800BBC3C(const J3DTextureSRTInfo* __restrict srt, const Vec3f* __restrict center, f32 (*__restrict dst)[4]) {
    f32 sin = lbl_8052EBC0[(u16)srt->mRotation >> 5].sin;
    f32 cos = lbl_8052EBC0[(u16)srt->mRotation >> 5].cos;
    f32 scaleX = srt->mScaleX;
    f32 scaleY = srt->mScaleY;
    f32 cosX = scaleX * cos;
    f32 sinX = scaleX * sin;
    f32 sinY = scaleY * sin;
    f32 cosY = scaleY * cos;

    dst[0][0] = cosX;
    dst[0][1] = -sinX;
    dst[0][2] = srt->mTranslationX + (center->x + (-cosX * center->x + sinX * center->y));
    dst[1][0] = sinY;
    dst[1][1] = cosY;
    dst[1][2] = srt->mTranslationY + (center->y + (-sinY * center->x - cosY * center->y));
    dst[0][3] = dst[1][3] = dst[2][0] = dst[2][1] = dst[2][3] = lbl_8053BB80;
    dst[2][2] = lbl_8053BB84;
}

void fn_800BBCE8(const J3DTextureSRTInfo* __restrict srt, const Vec3f* __restrict center, f32 (*__restrict dst)[4]) {
    f32 sin = lbl_8052EBC0[(u16)srt->mRotation >> 5].sin;
    f32 cos = lbl_8052EBC0[(u16)srt->mRotation >> 5].cos;
    f32 scaleX = srt->mScaleX;
    f32 scaleY = srt->mScaleY;
    f32 cosX = scaleX * cos;
    f32 sinX = scaleX * sin;
    f32 sinY = scaleY * sin;
    f32 cosY = scaleY * cos;

    dst[0][0] = cosX;
    dst[0][1] = -sinX;
    dst[0][3] = -cosX * center->x + sinX * center->y + center->x + srt->mTranslationX;
    dst[1][0] = sinY;
    dst[1][1] = cosY;
    dst[1][3] = -sinY * center->x - cosY * center->y + center->y + srt->mTranslationY;
    dst[0][2] = dst[1][2] = dst[2][0] = dst[2][1] = dst[2][3] = lbl_8053BB80;
    dst[2][2] = lbl_8053BB84;
}

/* J3DGetTextureMtxMaya */
void fn_800BBD94(const J3DTextureSRTInfo* __restrict srt, f32 (*__restrict dst)[4]) {
    f32 sin = lbl_8052EBC0[(u16)srt->mRotation >> 5].sin;
    f32 cos = lbl_8052EBC0[(u16)srt->mRotation >> 5].cos;
    f32 x = srt->mTranslationX - lbl_8053BB88;
    f32 y = srt->mTranslationY - lbl_8053BB88;

    dst[0][0] = srt->mScaleX * cos;
    dst[0][1] = srt->mScaleY * sin;
    dst[0][2] = x * cos - sin * (y + srt->mScaleY) + lbl_8053BB88;
    dst[1][0] = -srt->mScaleX * sin;
    dst[1][1] = srt->mScaleY * cos;
    dst[1][2] = -x * sin - cos * (y + srt->mScaleY) + lbl_8053BB88;
    dst[0][3] = dst[1][3] = dst[2][0] = dst[2][1] = dst[2][3] = lbl_8053BB80;
    dst[2][2] = lbl_8053BB84;
}

/* J3DGetTextureMtxMayaOld */
void fn_800BBE3C(const J3DTextureSRTInfo* __restrict srt, f32 (*__restrict dst)[4]) {
    f32 sin = lbl_8052EBC0[(u16)srt->mRotation >> 5].sin;
    f32 cos = lbl_8052EBC0[(u16)srt->mRotation >> 5].cos;
    f32 x = srt->mTranslationX - lbl_8053BB88;
    f32 y = srt->mTranslationY - lbl_8053BB88;

    dst[0][0] = srt->mScaleX * cos;
    dst[0][1] = srt->mScaleY * sin;
    dst[0][3] = x * cos - sin * (y + srt->mScaleY) + lbl_8053BB88;
    dst[1][0] = -srt->mScaleX * sin;
    dst[1][1] = srt->mScaleY * cos;
    dst[1][3] = -x * sin - cos * (y + srt->mScaleY) + lbl_8053BB88;
    dst[0][2] = dst[1][2] = dst[2][0] = dst[2][1] = dst[2][3] = lbl_8053BB80;
    dst[2][2] = lbl_8053BB84;
}

void fn_800BBEE4(f32 (*mtx)[4], const Vec3f* scale) {
    *(__vec2x32float__*)&mtx[0][0] = *(__vec2x32float__*)&mtx[0][0] * *(const __vec2x32float__*)&scale->x;
    mtx[0][2] = mtx[0][2] * scale->z;
    *(__vec2x32float__*)&mtx[1][0] = *(__vec2x32float__*)&mtx[1][0] * *(const __vec2x32float__*)&scale->x;
    mtx[1][2] = mtx[1][2] * scale->z;
    *(__vec2x32float__*)&mtx[2][0] = *(__vec2x32float__*)&mtx[2][0] * *(const __vec2x32float__*)&scale->x;
    mtx[2][2] = mtx[2][2] * scale->z;
}

void fn_800BBF48(f32 (*mtx)[3], const Vec3f* scale) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&scale->x;
    f32 z = scale->z;

    *(__vec2x32float__*)&mtx[0][0] = *(__vec2x32float__*)&mtx[0][0] * xy;
    mtx[0][2] = mtx[0][2] * z;
    *(__vec2x32float__*)&mtx[1][0] = *(__vec2x32float__*)&mtx[1][0] * xy;
    mtx[1][2] = mtx[1][2] * z;
    *(__vec2x32float__*)&mtx[2][0] = *(__vec2x32float__*)&mtx[2][0] * xy;
    mtx[2][2] = mtx[2][2] * z;
}

void fn_800BBF9C(const f32 (*mtx)[4], const f32 (*proj)[4], f32 (*dst)[4]) {
    s32 row;
    s32 col;

    for (row = 0; row < 3; row++) {
        for (col = 0; col < 4; col++) {
            dst[row][col] = mtx[row][0] * proj[0][col] + mtx[row][1] * proj[1][col] + mtx[row][2] * proj[2][col] +
                            mtx[row][3] * proj[3][col];
        }
    }
}

void* fn_800844C4(u32 size, s32 alignment); /* operator new[] */

/* J3DDisplayListObj::newDisplayList */
J3DError fn_800BC19C(J3DDisplayListObj* self, u32 maxSize) {
    self->mMaxSize = (maxSize + 0x1F) & ~0x1F;
    self->mpDisplayList[0] = fn_800844C4(self->mMaxSize, 0x20);
    self->mpDisplayList[1] = fn_800844C4(self->mMaxSize, 0x20);
    self->mSize = 0;
    return kJ3DError_Success;
}

/* J3DDisplayListObj::newSingleDisplayList */
J3DError fn_800BC1FC(J3DDisplayListObj* self, u32 maxSize) {
    self->mMaxSize = (maxSize + 0x1F) & ~0x1F;
    self->mpDisplayList[0] = fn_800844C4(self->mMaxSize, 0x20);
    self->mpDisplayList[1] = self->mpDisplayList[0];
    self->mSize = 0;
    return kJ3DError_Success;
}

s32 fn_800BC254(J3DDisplayListObj* self) {
    if (self->mpDisplayList[0] == self->mpDisplayList[1]) {
        self->mpDisplayList[1] = fn_800844C4(self->mMaxSize, 0x20);
        memcpy(self->mpDisplayList[1], self->mpDisplayList[0], self->mMaxSize);
        fn_80040F90(self->mpDisplayList[1], self->mMaxSize);
    }
    return kJ3DError_Success;
}

/* J3DDisplayListObj::J3DDisplayListObj */
static inline J3DDisplayListObj* J3DDisplayListObj_ct(J3DDisplayListObj* self) {
    self->mpDisplayList[0] = NULL;
    self->mpDisplayList[1] = NULL;
    self->mSize = 0;
    self->mMaxSize = 0;
    return self;
}

void fn_800BC2BC(J3DDisplayListObj* self, void* displayList, u32 size) {
    self->mMaxSize = (size + 0x1F) & ~0x1F;
    self->mpDisplayList[0] = displayList;
    self->mpDisplayList[1] = self->mpDisplayList[0];
    self->mSize = size;
}

void fn_800BC2DC(J3DDisplayListObj* self) {
    fn_8005FC54(self->mpDisplayList[0], self->mSize);
}

void fn_800BC308(J3DDisplayListObj* self) {
    void* temp = self->mpDisplayList[0];
    self->mpDisplayList[0] = self->mpDisplayList[1];
    self->mpDisplayList[1] = temp;
    lbl_8053A9C8 = OSDisableInterrupts();
    fn_80071098(&lbl_80536E7C, self->mpDisplayList[0], self->mMaxSize);
    lbl_8053A760 = &lbl_80536E7C;
}

u32 fn_800BC368(J3DDisplayListObj* self) {
    fn_800710DC();
    OSRestoreInterrupts(lbl_8053A9C8);
    self->mSize = lbl_80536E7C.ptr - lbl_80536E7C.start;
    fn_800710B0();
    lbl_8053A760 = NULL;
    return self->mSize;
}

void fn_800BC3C4(J3DDisplayListObj* self) {
    void* temp = self->mpDisplayList[0];
    self->mpDisplayList[0] = self->mpDisplayList[1];
    self->mpDisplayList[1] = temp;
    lbl_8053A9C8 = OSDisableInterrupts();
    fn_80071098(&lbl_80536E7C, self->mpDisplayList[0], self->mMaxSize);
    lbl_8053A760 = &lbl_80536E7C;
}

u32 fn_800BC424(J3DDisplayListObj* self) {
    OSRestoreInterrupts(lbl_8053A9C8);
    lbl_8053A760 = NULL;
    return self->mSize;
}

s32 fn_800BC460(void) {
    return 1;
}

void fn_800BC468(J3DDrawPacket* self, J3DDrawPacket* packet) {
    if (self->mpFirstChild == NULL) {
        self->mpFirstChild = packet;
    } else {
        packet->mpNextPacket = self->mpFirstChild;
        self->mpFirstChild = packet;
    }
}

void fn_800BC488(void) {

}

extern u8 lbl_8049A414[];
void* fn_800BC48C(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_8049A414;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern u8 lbl_8049A400[];
HandlerTable* fn_800BC4D4(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049A400;
        if (self != NULL) {
            self->vtable = lbl_8049A414;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus on
extern "C" J3DError fn_800BC530(J3DDrawPacket* self, u32 size) {
    J3DDisplayListObj* dlObj = (J3DDisplayListObj*)fn_80084370(sizeof(J3DDisplayListObj));
    if (dlObj != NULL) {
        J3DDisplayListObj_ct(dlObj);
    }
    self->mpDisplayListObj = dlObj;
    if (self->mpDisplayListObj == NULL) {
        return kJ3DError_Alloc;
    }
    J3DError error = fn_800BC19C(self->mpDisplayListObj, size);
    if (error != kJ3DError_Success) {
        return error;
    }
    return kJ3DError_Success;
}

extern "C" J3DError fn_800BC5D4(J3DDrawPacket* self, u32 size) {
    J3DDisplayListObj* dlObj = (J3DDisplayListObj*)fn_80084370(sizeof(J3DDisplayListObj));
    if (dlObj != NULL) {
        J3DDisplayListObj_ct(dlObj);
    }
    self->mpDisplayListObj = dlObj;
    if (self->mpDisplayListObj == NULL) {
        return kJ3DError_Alloc;
    }
    J3DError error = fn_800BC1FC(self->mpDisplayListObj, size);
    if (error != kJ3DError_Success) {
        return error;
    }
    return kJ3DError_Success;
}
#pragma cplusplus reset

void fn_800BC670(J3DDrawPacket* self) {
    fn_800BC2DC(self->mpDisplayListObj);
}

extern u8 lbl_8049A3EC[]; /* J3DMatPacket's vtable */
J3DMatPacket* fn_800BC69C(J3DMatPacket* self) {
    J3DDrawPacket_ct(&self->base);
    self->base.vtbl = lbl_8049A3EC;
    self->mpInitShapePacket = NULL;
    self->mpMaterial = NULL;
    self->mDiffFlag = 0xFFFFFFFF;
    self->mpTexture = NULL;
    self->mpMaterialAnm = NULL;
    return self;
}

extern u8 lbl_8049A3EC[]; /* JSURandomInputStream's vtable */
JSUIosBase* fn_800BC6F8(JSUIosBase* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtbl = lbl_8049A3EC;
        if (self != NULL) {
            self->vtbl = lbl_8049A400;
            if (self != NULL) {
                self->vtbl = lbl_8049A414;
            }
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_800BC764(J3DMatPacket* self, J3DShapePacket* packet) {
    if (self->mpShapePacket == NULL) {
        self->mpShapePacket = packet;
    } else {
        packet->base.mpNextPacket = &self->mpShapePacket->base;
        self->mpShapePacket = packet;
    }
}

void fn_800BC784(J3DMatPacket* self) {
    fn_800BC3C4(self->mpInitShapePacket->base.mpDisplayListObj);
}

u32 fn_800BC7E8(J3DMatPacket* self) {
    return fn_800BC368(self->mpInitShapePacket->base.mpDisplayListObj);
}

BOOL fn_800BC848(const J3DMatPacket* self, const J3DMatPacket* other) {
    return self->mDiffFlag == other->mDiffFlag && (self->mDiffFlag >> 31) == 0;
}

#pragma cplusplus on
extern "C" void fn_800BC86C(J3DMatPacket* self) {
    self->mpMaterial->load();
    fn_800BC2DC(self->base.mpDisplayListObj);
    J3DShapePacket* shapePacket = self->mpShapePacket;
    J3DDrawPacket* packet = &shapePacket->base;
    fn_800BD36C((J3DShape*)shapePacket->mpShape);
    while (packet != NULL) {
        if (packet->mpDisplayListObj != NULL) {
            fn_800BC2DC(packet->mpDisplayListObj);
        }
        fn_800BCB84((J3DShapePacket*)packet);
        packet = packet->mpNextPacket;
    }
    lbl_8053A9D8 = NULL;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" J3DShapePacket* fn_800BC900(J3DShapePacket* self) {
    J3DDrawPacket_ct(&self->base);
    self->base.vtbl = lbl_8049A3D8;
    self->mpShape = 0;
    self->mpMtxBuffer = 0;
    self->mpBaseMtxPtr = 0;
    self->mDiffFlag = 0;
    self->mpModel = 0;
    return self;
}
#pragma cplusplus reset

J3DShapePacket* fn_800BC958(J3DShapePacket* self, s16 shouldDelete) {
    if (self != NULL) {
        self->base.vtbl = lbl_8049A3D8;
        if (self != NULL) {
            self->base.vtbl = lbl_8049A400;
            if (self != NULL) {
                self->base.vtbl = lbl_8049A414;
            }
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

s32 fn_800BC9C4(void) {
    return 1;
}

s32 fn_800BC9CC(void) {
    return 0;
}

#pragma cplusplus on
extern "C" void fn_800BC9D4(J3DShapePacket* self) {
    if (!(self->base.mFlags & J3DPktFlag_Hidden) && self->mpShape != 0) {
        J3DShapePacket_prepareDraw(self);
        if (self->base.mpTexMtxObj != 0) {
            lbl_8053AA20 = self->mpShape->mMaterial->mTexGenBlock;
            lbl_8053AA24 = self->base.mpTexMtxObj;
        } else {
            lbl_8053AA20 = 0;
        }
        if (self->base.mpDisplayListObj != 0) {
            fn_800BC2DC(self->base.mpDisplayListObj);
        }
        self->mpShape->draw();
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800BCB84(J3DShapePacket* self) {
    if (!(self->base.mFlags & J3DPktFlag_Hidden) && self->mpShape != 0) {
        J3DShapePacket_prepareDraw(self);
        if (self->base.mpTexMtxObj != 0) {
            lbl_8053AA20 = self->mpShape->mMaterial->mTexGenBlock;
            lbl_8053AA24 = self->base.mpTexMtxObj;
        } else {
            lbl_8053AA20 = 0;
        }
        self->mpShape->drawFast();
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" int fn_800BCD1C(J3DMatPacket* self, J3DDrawBuffer* buffer) {
    J3DDrawBuffer::SortFunc func = lbl_8049A840[buffer->mSortMode];
    return (buffer->*func)(self);
}

#pragma cplusplus on
extern "C" void fn_800BCD7C(J3DShape* self) {
    self->mMaterial = 0;
    self->mIndex = 0xFFFF;
    self->mMtxGroupNum = 0;
    self->mFlags = 0;
    self->mRadius = lbl_8053BB90;
    self->mMin[0] = lbl_8053BB90;
    self->mMin[1] = lbl_8053BB90;
    self->mMin[2] = lbl_8053BB90;
    self->mMax[0] = lbl_8053BB90;
    self->mMax[1] = lbl_8053BB90;
    self->mMax[2] = lbl_8053BB90;
    self->mVtxDesc = 0;
    self->mShapeMtx = 0;
    self->mShapeDraw = 0;
    self->mVertexData = 0;
    self->mDrawMtxData = 0;
    self->mScaleFlagArray = 0;
    self->mDrawMtx = 0;
    self->mNrmMtx = 0;
    self->mCurrentViewNo = &lbl_8053A9C0;
    self->mHasNBT = FALSE;
    self->mHasPNMTXIdx = FALSE;
}
#pragma use_lmw_stmw on

#pragma cplusplus on
extern "C" void fn_800BCDEC(J3DShape* self, const f32* scale, f32 (*nrmMtx)[3][3], f32 (*bumpMtx)[3][3]) {
    for (u16 i = 0; i < self->mMtxGroupNum; i++) {
        self->mShapeMtx[i]->calcNBTScale(scale, nrmMtx, bumpMtx);
    }
}
#pragma cplusplus on
extern "C" u32 fn_800BCE64(const J3DShape* self) {
    u16 mtxGroupNum = self->mMtxGroupNum;
    J3DShapeMtx** shapeMtx = self->mShapeMtx;
    u32 num = 0;
    for (u16 i = 0; i < mtxGroupNum; i++) {
        num += shapeMtx[i]->getUseMtxNum();
    }
    return num;
}
#pragma cplusplus on
extern "C" BOOL fn_800BCEE4(J3DShape* self, J3DShape* other) {
    u8* otherCmd = other->mVcdVatCmd;
    u8* cmd = self->mVcdVatCmd;

    for (s32 i = 0; i < 0xC0; i++) {
        if (otherCmd[i] != cmd[i]) {
            return FALSE;
        }
    }
    return TRUE;
}

extern "C" void fn_800BCFD0(J3DShape* self) {
    u8 stride[12];
    void* array[12];
    GXVtxAttrFmtList* vtxAttr = (GXVtxAttrFmtList*)self->mVertexData->mVtxAttrFmtList;

    for (u32 i = 0; i < 12; i++) {
        stride[i] = 0;
        array[i] = 0;
    }

    for (; vtxAttr->attr != GX_VA_NULL; vtxAttr++) {
        switch (vtxAttr->attr) {
        case GX_VA_POS:
            if (vtxAttr->type == GX_F32) {
                stride[vtxAttr->attr - GX_VA_POS] = 12;
            } else {
                stride[vtxAttr->attr - GX_VA_POS] = 6;
            }
            array[vtxAttr->attr - GX_VA_POS] = self->mVertexData->mVtxPosArray;
            self->mVertexData->mVtxPosFrac = vtxAttr->frac;
            self->mVertexData->mVtxPosType = vtxAttr->type;
            break;
        case GX_VA_NRM:
            if (vtxAttr->type == GX_F32) {
                stride[vtxAttr->attr - GX_VA_POS] = 12;
            } else {
                stride[vtxAttr->attr - GX_VA_POS] = 6;
            }
            array[vtxAttr->attr - GX_VA_POS] = self->mVertexData->mVtxNrmArray;
            self->mVertexData->mVtxNrmFrac = vtxAttr->frac;
            self->mVertexData->mVtxNrmType = vtxAttr->type;
            break;
        case GX_VA_CLR0:
        case GX_VA_CLR1:
            stride[vtxAttr->attr - GX_VA_POS] = 4;
            array[vtxAttr->attr - GX_VA_POS] =
                J3DVertexData_getVtxColorArray(self->mVertexData, vtxAttr->attr - GX_VA_CLR0);
            break;
        case GX_VA_TEX0:
        case GX_VA_TEX1:
        case GX_VA_TEX2:
        case GX_VA_TEX3:
        case GX_VA_TEX4:
        case GX_VA_TEX5:
        case GX_VA_TEX6:
        case GX_VA_TEX7:
            if (vtxAttr->type == GX_F32) {
                stride[vtxAttr->attr - GX_VA_POS] = 8;
            } else {
                stride[vtxAttr->attr - GX_VA_POS] = 4;
            }
            array[vtxAttr->attr - GX_VA_POS] =
                J3DVertexData_getVtxTexCoordArray(self->mVertexData, vtxAttr->attr - GX_VA_TEX0);
            break;
        }
    }

    GXVtxDescList* vtxDesc = (GXVtxDescList*)self->mVtxDesc;
    self->mHasPNMTXIdx = FALSE;
    for (; vtxDesc->attr != GX_VA_NULL; vtxDesc++) {
        if (vtxDesc->attr == GX_VA_NBT && vtxDesc->type != GX_NONE) {
            self->mHasNBT = TRUE;
            stride[GX_VA_NRM - GX_VA_POS] *= 3;
            array[GX_VA_NRM - GX_VA_POS] = self->mVertexData->mVtxNBTArray;
        } else if (vtxDesc->attr == GX_VA_PNMTXIDX && vtxDesc->type != GX_NONE) {
            self->mHasPNMTXIdx = TRUE;
        }
    }

    for (u32 i = 0; i < 12; i++) {
        if (array[i] != 0) {
            fn_80071800(i + GX_VA_POS, array[i], stride[i]);
        } else {
            fn_80071A0C(i + GX_VA_POS, 0, stride[i]);
        }
    }
}

extern "C" void fn_800BD2CC(J3DShape* self) {
    GDLObj dl;

    if (!lbl_8053A9D4) {
        lbl_8053A9D0 = OSDisableInterrupts();
        lbl_8053A9D4 = 1;
    }
    OSDisableScheduler();
    fn_80071098(&dl, self->mVcdVatCmd, 0xC0);
    lbl_8053A760 = &dl;
    fn_80071204(self->mVtxDesc);
    fn_800BCFD0(self);
    fn_800D11BC(0, self->mVertexData->mVtxAttrFmtList, self->mHasNBT);
    fn_800710DC();
    fn_800710B0();
    lbl_8053A760 = 0;
    OSEnableScheduler();
    OSRestoreInterrupts(lbl_8053A9D0);
}

extern "C" void fn_800BD36C(const J3DShape* self) {
    if (lbl_8053A9D8 != self->mVcdVatCmd) {
        fn_8005FC54(self->mVcdVatCmd, 0xC0);
        lbl_8053A9D8 = self->mVcdVatCmd;
    }
    J3DShape_loadCurrentMtx(self);
}

extern "C" {
extern u8 lbl_8053A9DC;          /* J3DShape::sEnvelopeFlag */
extern const u8* lbl_8053AA0C;   /* J3DShapeMtx::sCurrentScaleFlag */
extern u8 lbl_8053AA10;          /* J3DShapeMtx::sNBTFlag */
extern u32 lbl_8053AA14;         /* J3DShapeMtx::sTexMtxLoadType */

void fn_8005B620(s32 attr, const void* base, u8 stride); /* GXSetArray */
void fn_800D3168(f32 (*mtx)[4], u32 id);                 /* J3DFifoLoadPosMtxImm */
void fn_800D31E8(f32 (*mtx)[4], u32 id);                 /* J3DFifoLoadNrmMtxImm */
void fn_800E1318(void);                                  /* J3DShapeMtx::resetMtxLoadCache */
}

#define J3DShpFlag_NoMtx 0x200

static inline void J3DSys_setModelDrawMtx(J3DSys* self, void* mtx) {
    self->mModelDrawMtx = mtx;
    fn_8005B620(0x15, self->mModelDrawMtx, 0x30); /* GX_POS_MTX_ARRAY */
}

static inline void J3DSys_setModelNrmMtx(J3DSys* self, void* mtx) {
    self->mModelNrmMtx = mtx;
    fn_8005B620(0x16, self->mModelNrmMtx, 0x24); /* GX_NRM_MTX_ARRAY */
}

/* J3DShape::drawFast */
extern "C" void fn_800BD40C(const J3DShape* self) {
    if (lbl_8053A9D8 != self->mVcdVatCmd) {
        fn_8005FC54(self->mVcdVatCmd, 0xC0);
        lbl_8053A9D8 = self->mVcdVatCmd;
    }
    if (lbl_8053A9DC && !self->mHasPNMTXIdx) {
        J3DShape_loadCurrentMtx(self);
    }
    J3DShape_setArrayAndBindPipeline(self);
    J3DSys_setModelDrawMtx(&lbl_80536C50, self->mDrawMtx[*self->mCurrentViewNo]);
    J3DSys_setModelNrmMtx(&lbl_80536C50, self->mNrmMtx[*self->mCurrentViewNo]);
    lbl_8053AA0C = self->mScaleFlagArray;
    lbl_8053AA10 = self->mHasNBT;
    lbl_8053A9DC = self->mHasPNMTXIdx;
    lbl_8053AA14 = self->mFlags & 0xF000;

    if (!(self->mFlags & J3DShpFlag_NoMtx)) {
        if (lbl_8053AA11) {
            fn_800E1318();
        }
        void** shapeDraw;
        J3DShapeMtx** shapeMtx;
        u32 mtxGroupNum = self->mMtxGroupNum;
        shapeMtx = self->mShapeMtx;
        shapeDraw = self->mShapeDraw;
        for (u16 i = 0; i < mtxGroupNum; i++) {
            if (shapeMtx[i] != NULL) {
                shapeMtx[i]->load();
            }
            if (shapeDraw[i] != NULL) {
                fn_800E3968(shapeDraw[i]);
            }
        }
    } else {
        fn_800D3168((f32 (*)[4])lbl_80536C50.mShapePacket->mpBaseMtxPtr, 0);
        fn_800D31E8((f32 (*)[4])lbl_80536C50.mShapePacket->mpBaseMtxPtr, 0);
        void** shapeDraw;
        u32 mtxGroupNum = self->mMtxGroupNum;
        shapeDraw = self->mShapeDraw;
        for (u16 i = 0; i < mtxGroupNum; i++) {
            if (shapeDraw[i] != NULL) {
                fn_800E3968(shapeDraw[i]);
            }
        }
    }
}

extern "C" void fn_800BD684(const J3DShape* self) {
    lbl_8053A9D8 = 0;
    fn_800BD36C(self);
    self->drawFast();
}

extern "C" void fn_800BD73C(const J3DShape* self) {
    lbl_8053A9D8 = 0;
    fn_800BD36C(self);
    J3DShape_setArrayAndBindPipeline(self);

    u16 mtxGroupNum = self->mMtxGroupNum;
    void** shapeDraw = self->mShapeDraw;
    for (u16 i = 0; i < mtxGroupNum; i++) {
        if (shapeDraw[i] != NULL) {
            fn_800E3968(shapeDraw[i]);
        }
    }
}

extern u8 lbl_8053A9DC; /* J3DShape::sEnvelopeFlag */
#pragma cplusplus on
extern "C" void fn_800BD89C(const J3DShape* self) {
    if (lbl_8053A9D8 != self->mVcdVatCmd) {
        fn_8005FC54(self->mVcdVatCmd, 0xC0);
        lbl_8053A9D8 = self->mVcdVatCmd;
    }
    if (lbl_8053A9DC && !self->mHasPNMTXIdx) {
        J3DShape_loadCurrentMtx(self);
    }
    J3DLoadArrayBasePtr(0, lbl_80536C50.mVtxPos);
    if (!self->mHasNBT) {
        J3DLoadArrayBasePtr(1, lbl_80536C50.mVtxNrm);
    }
    J3DLoadArrayBasePtr(2, lbl_80536C50.mVtxCol);

    void** shapeDraw = self->mShapeDraw;
    for (u16 n = self->mMtxGroupNum, i = 0; i < n; i++) {
        if (shapeDraw[i] != NULL) {
            fn_800E3968(shapeDraw[i]);
        }
    }
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

