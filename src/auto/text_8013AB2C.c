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

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ void* unk_0x08;
    /* 0x0C */ void* unk_0x0C;
} UnkStruct_8053AB10;

extern J3DSys lbl_80536C50; /* j3dSys */
extern UnkStruct_8053AB10* lbl_8053AB10;

void fn_800BA6A4(J3DSys* self);
void fn_800BAE5C(J3DSys* self);
void fn_8005F4E0(u32 updateEnable);
void fn_8005F50C(u8 updateEnable);
void fn_800C24D0(const void* self);
void fn_800C1EA4(void* self); /* J3DDrawBuffer::frameInit */

void fn_8013AB2C(void) {
    void* opaBuffer = lbl_8053AB10->unk_0x08;
    void* xluBuffer = lbl_8053AB10->unk_0x0C;

    fn_800BA6A4(&lbl_80536C50);
    fn_800BAE5C(&lbl_80536C50);
    fn_8005F4E0(1);
    fn_8005F50C(0);
    lbl_80536C50.mDrawMode = 3;
    fn_800C24D0(opaBuffer);
    lbl_80536C50.mDrawMode = 4;
    fn_800C24D0(xluBuffer);
    fn_800C1EA4(opaBuffer);
    fn_800C1EA4(xluBuffer);
}
