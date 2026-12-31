// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];

typedef struct DrawBufferPair {
    /* 0x0 */ void* mOpa;
    /* 0x4 */ void* mXlu;
} DrawBufferPair; // size 0x8

typedef struct J3DSys {
    /* 0x00 */ Mtx mViewMtx;
    /* 0x30 */ u8 unk_0x30[0x18];
    /* 0x48 */ DrawBufferPair mDrawBuffer;
} J3DSys;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ DrawBufferPair mDrawBuffer;
} UnkStruct_8053AB10;

extern J3DSys lbl_80536C50; /* j3dSys */
extern UnkStruct_8053AB10* lbl_8053AB10;

void fn_800468C4(const Mtx src, Mtx dst); /* PSMTXCopy */

void fn_8013AC54(const Mtx viewMtx) {
    lbl_80536C50.mDrawBuffer = lbl_8053AB10->mDrawBuffer;
    fn_800468C4(viewMtx, lbl_80536C50.mViewMtx);
}
