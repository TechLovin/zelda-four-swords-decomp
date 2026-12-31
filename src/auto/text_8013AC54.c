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

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ void* unk_0x08;
    /* 0x0C */ void* unk_0x0C;
} UnkStruct_8053AB10;

extern J3DSys lbl_80536C50; /* j3dSys */
extern UnkStruct_8053AB10* lbl_8053AB10;

void fn_800468C4(const Mtx src, Mtx dst); /* PSMTXCopy */

static inline void setDrawBuffers(J3DSys* __restrict sys, const UnkStruct_8053AB10* __restrict scene) {
    sys->mDrawBuffer[0] = scene->unk_0x08;
    sys->mDrawBuffer[1] = scene->unk_0x0C;
}

void fn_8013AC54(const Mtx viewMtx) {
    const UnkStruct_8053AB10* __restrict scene = lbl_8053AB10;

    lbl_80536C50.mDrawBuffer[0] = scene->unk_0x08;
    lbl_80536C50.mDrawBuffer[1] = scene->unk_0x0C;
    fn_800468C4(viewMtx, lbl_80536C50.mViewMtx);
}
