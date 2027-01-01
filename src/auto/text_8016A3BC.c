// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
/* Class, slot and member names follow JSystem (inferred) */
class JKRHeap;
class J3DModel;
struct J3DMaterialAnm;
struct J3DModelData;
struct J3DVertexBuffer;
struct J3DAnmTextureSRTKey;
struct J3DAnmTevRegKey;
struct J3DSys;

class JKRArchive {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void* getResource(u32 type, const char* name);
};

struct J3DMaterial {
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void change();

    void setMaterialAnm(J3DMaterialAnm* materialAnm) { mMaterialAnm = materialAnm; }

    /* 0x04 */ u8 unk_0x04[0x38];
    /* 0x3C */ J3DMaterialAnm* mMaterialAnm;
};

struct J3DMaterialTable {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u16 mMaterialNum;
    /* 0x06 */ u16 unk_0x06;
    /* 0x08 */ J3DMaterial** mMaterialNodePointer;
};

struct J3DModelData {
    u16 getMaterialNum() const { return mMaterialTable.mMaterialNum; }
    J3DMaterial* getMaterialNodePointer(u16 idx) const { return mMaterialTable.mMaterialNodePointer[idx]; }
    s32 entryTexMtxAnimator(J3DAnmTextureSRTKey* anm);
    s32 entryTevRegAnimator(J3DAnmTevRegKey* anm);

    /* 0x00 */ u8 unk_0x00[0x58];
    /* 0x58 */ J3DMaterialTable mMaterialTable;
};

extern "C" {
extern void* lbl_8049AA18[]; /* J3DMaterialAnm vtable */
extern void* lbl_8049A8B8[]; /* J3DModel vtable */
extern J3DSys lbl_80536C50;  /* j3dSys */

void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */
void* fn_8008440C(u32 size, JKRHeap* heap, s32 alignment);                   /* operator new */
void fn_800BB5EC(J3DSys* self, s32 error);                                   /* J3DSys::ErrorReport */
J3DVertexBuffer* fn_800BB6E0(J3DVertexBuffer* self);                         /* J3DVertexBuffer::J3DVertexBuffer */
void fn_800C2710(J3DModel* self);                                            /* J3DModel::initialize */
s32 fn_800C2794(J3DModel* self, J3DModelData* modelData, u32 flags, u32 viewNum); /* J3DModel::entryModelData */
void fn_800C6210(J3DAnmTextureSRTKey* self, J3DModelData* modelData);        /* searchUpdateMaterialID */
void fn_800C68CC(J3DAnmTevRegKey* self, J3DModelData* modelData);            /* searchUpdateMaterialID */
void fn_800C73EC(J3DMaterialAnm* self);                                      /* J3DMaterialAnm::initialize */
J3DModelData* fn_800CC094(const void* data, u32 flags);                      /* J3DModelLoaderDataBase::load */
void* fn_800CECCC(const void* data, u32 flags);                              /* J3DAnmLoaderDataBase::load */
s32 fn_800DFB04(J3DMaterialTable* self, J3DAnmTextureSRTKey* anm);           /* entryTexMtxAnimator */
s32 fn_800DFD94(J3DMaterialTable* self, J3DAnmTevRegKey* anm);               /* entryTevRegAnimator */

/* constructors and destructors of J3DMaterialAnm's members */
void fn_800DFA80(void);
void fn_800DFA98(void);
void fn_800DFABC(void);
void fn_800DFAD4(void);
void fn_800DFAEC(void);
void dtor_800C781C(void);
void dtor_800C7858(void);
void dtor_800C7894(void);
void dtor_800C78DC(void);
void dtor_800C7918(void);
}

void* operator new(u32 size, JKRHeap* heap, int alignment); /* fn_8008440C */

struct J3DMatColorAnm {
    J3DMatColorAnm();  /* fn_800DFA80 */
    ~J3DMatColorAnm(); /* dtor_800C781C */

    /* 0x0 */ u16 mAnmIndex;
    /* 0x2 */ u16 mAnmFlag;
    /* 0x4 */ void* mAnmColor;
}; /* size = 0x8 */

struct J3DTexMtxAnm {
    J3DTexMtxAnm();  /* fn_800DFABC */
    ~J3DTexMtxAnm(); /* dtor_800C7858 */

    /* 0x0 */ u16 mAnmIndex;
    /* 0x2 */ u16 mAnmFlag;
    /* 0x4 */ void* mAnmTransform;
}; /* size = 0x8 */

struct J3DTexNoAnm {
    J3DTexNoAnm();  /* fn_800DFA98 */
    ~J3DTexNoAnm(); /* dtor_800C7894 */

    /* 0x0 */ void* vtable;
    /* 0x4 */ u16 mAnmIndex;
    /* 0x6 */ u16 mAnmFlag;
    /* 0x8 */ void* mAnmTexPattern;
}; /* size = 0xC */

struct J3DTevColorAnm {
    J3DTevColorAnm();  /* fn_800DFAEC */
    ~J3DTevColorAnm(); /* dtor_800C78DC */

    /* 0x0 */ u16 mAnmIndex;
    /* 0x2 */ u16 mAnmFlag;
    /* 0x4 */ void* mAnmTevReg;
}; /* size = 0x8 */

struct J3DTevKColorAnm {
    J3DTevKColorAnm();  /* fn_800DFAD4 */
    ~J3DTevKColorAnm(); /* dtor_800C7918 */

    /* 0x0 */ u16 mAnmIndex;
    /* 0x2 */ u16 mAnmFlag;
    /* 0x4 */ void* mAnmTevReg;
}; /* size = 0x8 */

struct J3DMaterialAnm {
    J3DMaterialAnm() { fn_800C73EC(this); }

    /* 0x08 */ virtual ~J3DMaterialAnm(); /* fn_800C774C */

    /* 0x04 */ J3DMatColorAnm mMatColorAnm[2];
    /* 0x14 */ J3DTexMtxAnm mTexMtxAnm[8];
    /* 0x54 */ J3DTexNoAnm mTexNoAnm[8];
    /* 0xB4 */ J3DTevColorAnm mTevColorAnm[4];
    /* 0xD4 */ J3DTevKColorAnm mTevKColorAnm[4];
}; /* size = 0xF4 */

struct J3DVertexBuffer {
    J3DVertexBuffer() { fn_800BB6E0(this); }
    ~J3DVertexBuffer(); /* dtor_800BB738 */

    /* 0x00 */ u8 unk_0x00[0x38];
};

class J3DModel {
public:
    J3DModel(J3DModelData* modelData, u32 flags, u32 viewNum) {
        fn_800C2710(this);
        fn_800C2794(this, modelData, flags, viewNum);
    }

    /* 0x08 */ virtual void update();

    /* 0x04 */ u8 unk_0x04[0x84];
    /* 0x88 */ J3DVertexBuffer mVertexBuffer;
    /* 0xC0 */ u8 unk_0xC0[0x1C];
}; /* size = 0xDC */

extern "C" void fn_8016A3BC(JKRArchive* archive, const char* modelName, const char* srtName0, const char* srtName1,
                            const char* regName0, const char* regName1, u32 flags, JKRHeap* heap, J3DModel** model,
                            J3DAnmTextureSRTKey** srtAnm0, J3DAnmTextureSRTKey** srtAnm1, J3DAnmTevRegKey** regAnm0,
                            J3DAnmTevRegKey** regAnm1) {
    void* data = 0;

    if (archive != 0) {
        data = archive->getResource('J3D ', modelName);
    }

    if (data != 0) {
        J3DModelData* modelData = fn_800CC094(data, flags);

        if (srtName0 != 0) {
            *srtAnm0 = (J3DAnmTextureSRTKey*)fn_800CECCC(archive->getResource('J3D ', srtName0), 0);
            fn_800C6210(*srtAnm0, modelData);
        } else if (srtAnm0 != 0) {
            *srtAnm0 = 0;
        }

        if (srtName1 != 0) {
            *srtAnm1 = (J3DAnmTextureSRTKey*)fn_800CECCC(archive->getResource('J3D ', srtName1), 0);
            fn_800C6210(*srtAnm1, modelData);
        } else if (srtAnm1 != 0) {
            *srtAnm1 = 0;
        }

        if (regName0 != 0) {
            *regAnm0 = (J3DAnmTevRegKey*)fn_800CECCC(archive->getResource('J3D ', regName0), 0);
            fn_800C68CC(*regAnm0, modelData);
        } else if (regAnm0 != 0) {
            *regAnm0 = 0;
        }

        if (regName1 != 0) {
            *regAnm1 = (J3DAnmTevRegKey*)fn_800CECCC(archive->getResource('J3D ', regName1), 0);
            fn_800C68CC(*regAnm1, modelData);
        } else if (regAnm1 != 0) {
            *regAnm1 = 0;
        }

        for (u16 i = 0; i < modelData->getMaterialNum(); i++) {
            J3DMaterialAnm* materialAnm = new (heap, 0) J3DMaterialAnm();
            modelData->getMaterialNodePointer(i)->change();
            modelData->getMaterialNodePointer(i)->setMaterialAnm(materialAnm);
        }

        if (srtName0 != 0) {
            fn_800BB5EC(&lbl_80536C50, fn_800DFB04(&modelData->mMaterialTable, *srtAnm0));
        }
        if (srtName1 != 0) {
            fn_800BB5EC(&lbl_80536C50, fn_800DFB04(&modelData->mMaterialTable, *srtAnm1));
        }
        if (regName0 != 0) {
            fn_800BB5EC(&lbl_80536C50, fn_800DFD94(&modelData->mMaterialTable, *regAnm0));
        }
        if (regName1 != 0) {
            fn_800BB5EC(&lbl_80536C50, fn_800DFD94(&modelData->mMaterialTable, *regAnm1));
        }

        *model = new (heap, 0) J3DModel(modelData, 0, 1);
    } else {
        if (srtAnm0 != 0) {
            *srtAnm0 = 0;
        }
        if (srtAnm1 != 0) {
            *srtAnm1 = 0;
        }
        if (regAnm0 != 0) {
            *regAnm0 = 0;
        }
        if (regAnm1 != 0) {
            *regAnm1 = 0;
        }
        *model = 0;
    }
}
