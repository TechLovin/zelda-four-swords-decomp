/* Functions from 0x80097064 to 0x800A6898, found by decomp-toolkit. */
#include "common.h"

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

typedef struct J3DAnmVtxColorKey {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 mAttribute;
    /* 0x06 */ s16 mFrameMax;
    /* 0x08 */ f32 mFrame;
    /* 0x0C */ s32 unk_0x0C;
    /* 0x10 */ u16 mAnmTableNum[2];
    /* 0x14 */ void* mVtxColorIndexData[2];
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

typedef struct J3DAnmKeyLoader {
    /* 0x00 */ void* vtable;
    /* 0x04 */ J3DAnmTransformKey* mAnm;
} J3DAnmKeyLoader;

/* JGeometry's TVec2<f32> and TBox2<f32> */
typedef struct TVec2f {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
} TVec2f;

typedef struct TBox2f {
    /* 0x00 */ TVec2f i;
    /* 0x08 */ TVec2f f;
} TBox2f;

typedef void (*PlaceBoxFunc)(void* self, const TBox2f* box);

extern void* lbl_804994B0[]; /* JUTNameTab vtable */
extern void* lbl_80499AFC[];
extern void* lbl_80499B10[];
extern void* lbl_80499B5C[]; /* J3DAnmBase vtable */
extern void* lbl_8049A338[]; /* J3DAnmColor vtable */

void dtor_80084580(void* ptr);
void* fn_800A6484(const void* base, u32 offset);

void fn_800A55E4(J3DAnmKeyLoader* self, J3DAnmTransformKey* anm, const J3DAnmTransformKeyData* data);
void* fn_800A649C(const void* base, u32 offset);
void* fn_800A64E4(const void* base, u32 offset);
u16* fn_800A64FC(const void* base, u32 offset);
s16* fn_800A6514(const void* base, u32 offset);
f32* fn_800A652C(const void* base, u32 offset);
void* fn_800A6544(const void* base, u32 offset);
void fn_8008E9B8(void* nameTab, const void* resource);

void fn_80097128(void) {

}

s32 fn_800977E4(void) {
    return 0;
}

void fn_800977EC(void) {

}

s32 fn_800977F0(void) {
    return 0;
}

s32 fn_8009AAD0(void) {
    return 0;
}

void fn_8009AAF8(void) {

}

void fn_8009DF98(void) {

}

void fn_8009DF9C(void) {

}

void fn_8009E5B0(void) {

}

s32 fn_8009E5B4(void) {
    return 0;
}

s32 fn_8009F590(void) {
    return 0;
}

void fn_8009F5B8(void) {

}

s32 fn_800A1E78(void) {
    return 0;
}

s32 fn_800A1E80(void) {
    return 0;
}

void fn_800A1EA8(void) {

}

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

void fn_800A3D28(void) {

}

void fn_800A4870(void) {

}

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

/* constructor, with the base class's inlined */
J3DAnmKeyLoader* fn_800A52A4(J3DAnmKeyLoader* self) {
    self->vtable = lbl_80499B10;
    self->vtable = lbl_80499AFC;
    return self;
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

void fn_800A63F0(void) {

}

void fn_800A6568(void) {

}

s32 fn_800A656C(void) {
    return 0;
}

s32 fn_800A6574(void) {
    return 0;
}

s32 fn_800A6588(void) {
    return 0;
}

