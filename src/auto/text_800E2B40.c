/* Functions from 0x800E2B40 to 0x800E64F8, found by decomp-toolkit. */
#include "common.h"

typedef struct J3DModelHierarchy {
    /* 0x0 */ u16 mType;
    /* 0x2 */ u16 mValue;
} J3DModelHierarchy;

typedef struct J3DModelLoader {
    /* 0x00 */ void* vtable;
    /* 0x04 */ void* mpModelData;
    /* 0x08 */ void* mpMaterialTable;
    /* 0x0C */ void* mpShapeBlock;
    /* 0x10 */ void* mpMaterialBlock;
    /* 0x14 */ J3DModelHierarchy* mpModelHierarchy;
} J3DModelLoader;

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

J3DMaterialFactory* fn_800C8F54(J3DMaterialFactory* factory, const J3DMaterialBlock* block);
s32 fn_800CAAB4(J3DMaterialFactory* factory, void* material, s32 type, s32 idx, u32 flags);
J3DShapeFactory* fn_800CE43C(J3DShapeFactory* factory, const J3DShapeBlock* block);
s32 fn_800CEB28(J3DShapeFactory* factory, s32 idx, u32 flags);
s32 fn_800CEBB4(J3DShapeFactory* factory, u32 count);

