/* Functions from 0x800BB618 to 0x800C262C, found by decomp-toolkit. */
#include "common.h"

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
    /* 0x00 */ void* vtbl;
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

extern "C" {
static inline u32 J3DMaterial_countDLSize(J3DMaterial* self) {
    return (self->mColorBlock->countDLSize() + self->mTexGenBlock->countDLSize() + self->mTevBlock->countDLSize()
            + self->mIndBlock->countDLSize() + self->mPEBlock->countDLSize() + 0x1F) & ~0x1F;
}
}
#pragma cplusplus reset

typedef struct J3DSys {
    /* 0x00 */ u8 unk_0x00[0x34];
    /* 0x34 */ u32 mFlags;
    /* 0x38 */ u8 unk_0x38[0x1C];
    /* 0x54 */ u32 mMaterialMode;
} J3DSys;

extern J3DSys lbl_80536C50;                   /* j3dSys */
extern const J3DIndTexMtx lbl_804634D4;       /* j3dDefaultIndTexMtxInfo */
extern J3DIndTevStageInfo lbl_80463504;       /* j3dDefaultIndTevStageInfo */
extern const J3DTevOrder lbl_8053BBB4;        /* j3dDefaultTevOrderInfo */
extern J3DIndBlockVtbl lbl_8049A54C;          /* J3DIndBlockNull's vtable */
extern J3DIndBlockVtbl lbl_8049A598;          /* J3DIndBlock's vtable */
extern J3DIndBlockVtbl lbl_8049B8E4;          /* J3DIndBlockFull's vtable */

void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */
void* fn_80084370(u32 size);                                                /* operator new */
s32 fn_800BC19C(J3DDisplayListObj* self, u32 maxSize); /* J3DDisplayListObj::newDisplayList */
void fn_800BC2DC(J3DDisplayListObj* self);             /* J3DDisplayListObj::callDL */
void fn_800D3DB4(J3DIndBlockFull* self);
void fn_800E48EC(J3DIndTexMtx* dst, const J3DIndTexMtx* src);
J3DIndTexCoordScale* fn_800BE76C(J3DIndTexCoordScale* self, s16 shouldDelete);
J3DIndTexCoordScale* fn_800BE7A8(J3DIndTexCoordScale* self);
J3DIndTexMtx* fn_800BE7B4(J3DIndTexMtx* self, s16 shouldDelete);
J3DIndTexMtx* fn_800BE7F0(J3DIndTexMtx* self);
J3DIndTexOrder* fn_800BE828(J3DIndTexOrder* self);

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

static inline J3DIndBlock* J3DIndBlock_ct(J3DIndBlock* self) {
    self->vtbl = &lbl_8049A598;
    return self;
}

static inline J3DIndBlockFull* J3DIndBlockFull_ct(J3DIndBlockFull* self) {
    J3DIndBlock_ct(&self->base);
    self->base.vtbl = &lbl_8049B8E4;
    fn_80066FFC(self->mIndTexOrder, fn_800BE828, NULL, sizeof(J3DIndTexOrder), 4);
    fn_80066FFC(self->mIndTexMtx, fn_800BE7F0, fn_800BE7B4, sizeof(J3DIndTexMtx), 3);
    fn_80066FFC(self->mIndTexCoordScale, fn_800BE7A8, fn_800BE76C, sizeof(J3DIndTexCoordScale), 4);
    fn_800D3DB4(self);
    return self;
}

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

void fn_800BC2BC(J3DDisplayListObj* self, void* displayList, u32 size) {
    self->mMaxSize = (size + 0x1F) & ~0x1F;
    self->mpDisplayList[0] = displayList;
    self->mpDisplayList[1] = self->mpDisplayList[0];
    self->mSize = size;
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

s32 fn_800BC460(void) {
    return 1;
}

void fn_800BC488(void) {

}

s32 fn_800BC9C4(void) {
    return 1;
}

s32 fn_800BC9CC(void) {
    return 0;
}

void fn_800BDD1C(void) {

}

void fn_800BE308(void) {

}

J3DIndTevStage* fn_800BE30C(J3DIndTevStage* self) {
    self->mInfo = 0;
    J3DIndTevStage_setInfo(self, &lbl_80463504);
    return self;
}

J3DTevOrder* fn_800BE630(J3DTevOrder* self) {
    *self = lbl_8053BBB4;
    return self;
}

/* J3DMaterial::createIndBlock */
J3DIndBlock* fn_800BE684(s32 flags) {
    J3DIndBlock* block;

    if (flags != 0) {
        J3DIndBlockFull* full = fn_80084370(sizeof(J3DIndBlockFull));
        if (full != NULL) {
            J3DIndBlockFull_ct(full);
        }
        return &full->base;
    }
    block = fn_80084370(sizeof(J3DIndBlock));
    if (block != NULL) {
        J3DIndBlock_ct(block);
        block->vtbl = &lbl_8049A54C;
    }
    return block;
}

J3DIndTexMtx* fn_800BE7F0(J3DIndTexMtx* self) {
    fn_800E48EC(self, &lbl_804634D4);
    return self;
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

s32 fn_800BF31C(void) {
    return 0;
}

void fn_800BF420(void) {

}

void fn_800BF424(void) {

}

void fn_800BF624(void) {

}

void fn_800BF628(void) {

}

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

void fn_800BFD00(void) {

}

void fn_800BFD04(void) {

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

