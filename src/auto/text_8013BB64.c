// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];

typedef struct J3DSys {
    /* 0x00 */ Mtx mViewMtx;
    /* 0x30 */ u8 unk_0x30[0x18];
    /* 0x48 */ void* mDrawBuffer[2];
} J3DSys;

typedef struct UnkCamera {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ Mtx mViewMtx;
} UnkCamera;

typedef struct UnkCameraOwner {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ void* unk_0x08;
    /* 0x0C */ void* unk_0x0C;
    /* 0x10 */ u8 unk_0x10[0x24 - 0x10];
    /* 0x24 */ UnkCamera* unk_0x24;
} UnkCameraOwner;

extern J3DSys lbl_80536C50; /* j3dSys */

void fn_8030DFE8(UnkCamera* self, u8 arg1);
void fn_800468C4(const Mtx src, Mtx dst); /* PSMTXCopy */

void fn_8013BB64(UnkCameraOwner* self) {
    fn_8030DFE8(self->unk_0x24, 0);
    lbl_80536C50.mDrawBuffer[0] = self->unk_0x08;
    lbl_80536C50.mDrawBuffer[1] = self->unk_0x0C;
    fn_800468C4(self->unk_0x24->mViewMtx, lbl_80536C50.mViewMtx);
}
