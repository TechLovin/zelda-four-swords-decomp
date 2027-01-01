// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];

typedef struct J3DSys {
    /* 0x00 */ Mtx mViewMtx;
    /* 0x30 */ u8 unk_0x30[0x18];
    /* 0x48 */ void* mDrawBuffer[2];
    /* 0x50 */ u32 mDrawMode;
} J3DSys;

typedef struct UnkCamera UnkCamera;
typedef struct UnkStruct_8013DB2C UnkStruct_8013DB2C;
typedef struct UnkStruct_80158B5C UnkStruct_80158B5C;
typedef struct UnkStruct_80160278 UnkStruct_80160278;
typedef struct UnkSpriteDrawer_802FF2D8 UnkSpriteDrawer_802FF2D8;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ s32 unk_0x4C;
    /* 0x50 */ u8 unk_0x50[0x7F - 0x50];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

typedef struct UnkCameraOwner {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ void* unk_0x08; // opaque draw buffer
    /* 0x0C */ void* unk_0x0C; // translucent draw buffer
    /* 0x10 */ u8 unk_0x10[0x20 - 0x10];
    /* 0x20 */ UnkSpriteDrawer_802FF2D8* unk_0x20;
    /* 0x24 */ UnkCamera* unk_0x24;
    /* 0x28 */ UnkStruct_8013DB2C* unk_0x28;
    /* 0x2C */ UnkStruct_80158B5C* unk_0x2C;
    /* 0x30 */ UnkStruct_80160278* unk_0x30;
    /* 0x34 */ u8 unk_0x34[0x39 - 0x34];
    /* 0x39 */ u8 unk_0x39;
} UnkCameraOwner;

#pragma cplusplus on

extern "C" {
extern J3DSys lbl_80536C50; /* j3dSys */
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkCameraOwner* lbl_8053AB10;

void fn_8005F48C(s32 type, s32 srcFactor, s32 dstFactor, s32 op); /* GXSetBlendMode */
void fn_8005F4E0(u8 updateEnable);                                /* GXSetColorUpdate */
void fn_8005F50C(u8 updateEnable);                                /* GXSetAlphaUpdate */
void fn_800BA6A4(J3DSys* self);                                   /* J3DSys::drawInit */
void fn_800BAE5C(J3DSys* self);                                   /* J3DSys::reinitGX */
void fn_800C24D0(const void* self);                               /* J3DDrawBuffer::draw */
void fn_8013D6E4(UnkStruct_8013DB2C* self);
void fn_8013D908(UnkStruct_8013DB2C* self);
void fn_8013DA10(UnkStruct_8013DB2C* self);
void fn_80158F70(UnkStruct_80158B5C* self);
void fn_8015F9C0(UnkStruct_80160278* self);
void fn_802FF2D8(UnkSpriteDrawer_802FF2D8* self);
void fn_802FF3B0(UnkSpriteDrawer_802FF2D8* self);
void fn_8030DFE8(UnkCamera* self, u8 arg1);
}

static inline u8 isSoundState(void) {
    return lbl_8053AAF8->unk_0x4C == 7 || lbl_8053AAF8->unk_0x4C == 8 || lbl_8053AAF8->unk_0x4C == 9 ||
           lbl_8053AAF8->unk_0x4C == 0x16 || lbl_8053AAF8->unk_0x4C == 10 || lbl_8053AAF8->unk_0x4C == 11;
}

static inline u8 isSoundStateOrC(void) {
    return lbl_8053AAF8->unk_0x4C == 7 || lbl_8053AAF8->unk_0x4C == 8 || lbl_8053AAF8->unk_0x4C == 9 ||
           lbl_8053AAF8->unk_0x4C == 0x16 || lbl_8053AAF8->unk_0x4C == 10 || lbl_8053AAF8->unk_0x4C == 11 ||
           lbl_8053AAF8->unk_0x4C == 12;
}

static inline bool isSoundEnabled(const UnkStruct_8053AAF8* self) {
    if (self->unk_0x7F) {
        return isSoundState();
    }
    return isSoundStateOrC();
}

extern "C" void fn_8013B71C(UnkCameraOwner* self) {
    if (!self->unk_0x39 || lbl_8053AAF8->unk_0x4C == 4 || lbl_8053AAF8->unk_0x4C == 6) {
        fn_8030DFE8(lbl_8053AB10->unk_0x24, 0);
        fn_800BA6A4(&lbl_80536C50);
        fn_800BAE5C(&lbl_80536C50);
        fn_8005F4E0(1);
        fn_8005F50C(0);
        lbl_80536C50.mDrawMode = 3;
        fn_800C24D0(self->unk_0x08);
        fn_800BAE5C(&lbl_80536C50);
        if (isSoundEnabled(lbl_8053AAF8) && lbl_8053AAF8->unk_0x4C != 12) {
            fn_802FF3B0(self->unk_0x20);
        }

        fn_8030DFE8(lbl_8053AB10->unk_0x24, 0);
        fn_800BA6A4(&lbl_80536C50);
        fn_800BAE5C(&lbl_80536C50);
        fn_8005F4E0(1);
        fn_8005F50C(0);
        fn_8005F48C(1, 1, 1, 5); /* GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_NOOP */
        lbl_80536C50.mDrawMode = 4;
        fn_800C24D0(self->unk_0x0C);
        fn_800BAE5C(&lbl_80536C50);
        if (isSoundEnabled(lbl_8053AAF8) && lbl_8053AAF8->unk_0x4C != 12) {
            fn_802FF2D8(self->unk_0x20);
        }

        fn_8013DA10(self->unk_0x28);
        fn_800BA6A4(&lbl_80536C50);
        fn_80158F70(self->unk_0x2C);
    }

    fn_8013D908(self->unk_0x28);
    if (!self->unk_0x39 || lbl_8053AAF8->unk_0x4C == 4 || lbl_8053AAF8->unk_0x4C == 6) {
        fn_8013D6E4(self->unk_0x28);
        if (isSoundEnabled(lbl_8053AAF8) || lbl_8053AAF8->unk_0x4C == 12) {
            fn_8015F9C0(self->unk_0x30);
        }
    }
}
