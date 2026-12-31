// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];

typedef struct Vec {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec; // size 0xC

#pragma cplusplus on
extern "C" void fn_800468C4(const Mtx src, Mtx dst); /* PSMTXCopy */

/* J3DModel, for its virtual functions */
struct J3DModelVirtual {
    /* 0x08 */ virtual void update();
    /* 0x0C */ virtual void entry();
    /* 0x10 */ virtual void calc();
    /* 0x14 */ virtual void calcMaterial();
    /* 0x18 */ virtual void calcDiffTexMtx();
    /* 0x1C */ virtual void viewCalc();
};

struct J3DModel : public J3DModelVirtual {
    void setBaseScale(const Vec& scale) { mBaseScale = scale; }
    void setBaseTRMtx(const Mtx mtx) { fn_800468C4(mtx, mBaseTransformMtx); }

    /* 0x04 */ void* mModelData;
    /* 0x08 */ u32 mFlags;
    /* 0x0C */ u32 mDiffFlag;
    /* 0x10 */ void* mCalcCallBack;
    /* 0x14 */ u32 mUserArea;
    /* 0x18 */ Vec mBaseScale;
    /* 0x24 */ Mtx mBaseTransformMtx;
}; /* the rest isn't needed here */

extern "C" void fn_8013ABCC(J3DModel* __restrict model, const Vec* __restrict scale, const Mtx mtx) {
    model->mBaseScale.x = scale->x;
    model->mBaseScale.y = scale->y;
    model->mBaseScale.z = scale->z;
    model->setBaseTRMtx(mtx);
    model->calc();
    model->entry();
    model->viewCalc();
}
#pragma cplusplus reset
