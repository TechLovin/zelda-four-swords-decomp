// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];

typedef struct Vec {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec;

#pragma cplusplus on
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
    /* 0x04 */ u8 unk_0x04[0x14];
    /* 0x18 */ Vec mBaseScale;
    /* 0x24 */ Mtx mBaseTransformMtx;
}; /* the rest isn't needed here */
#pragma cplusplus reset

typedef struct J3DModel J3DModel;

typedef struct UnkCamera {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ Mtx mViewMtx;
    /* 0x034 */ u8 unk_0x034[0x858 - 0x34];
    /* 0x858 */ f32 unk_0x858;
} UnkCamera;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkCamera* unk_0x24;
} UnkStruct_8053AB10;

typedef struct UnkStruct_8016B0B0 {
    /* 0x000 */ u8 unk_0x000[0x3C];
    /* 0x03C */ J3DModel* mModels[6];
    /* 0x054 */ u8 unk_0x054[0x1CF - 0x54];
    /* 0x1CF */ u8 unk_0x1CF;
    /* 0x1D0 */ u8 unk_0x1D0;
} UnkStruct_8016B0B0;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053D93C; /* 1.0f */
extern const f32 lbl_8053D944; /* 0.0f */
extern const f32 lbl_8053D968; /* 6.0f */
extern const f32 lbl_8053D96C;
extern const f32 lbl_8053D970;
extern const f32 lbl_8053D974;

void fn_800468C4(const Mtx src, Mtx dst); /* PSMTXCopy */

static inline void J3DModel_setBaseScale(J3DModel* model, f32 x, f32 y, f32 z) {
    model->mBaseScale.x = x;
    model->mBaseScale.y = y;
    model->mBaseScale.z = z;
}

static inline void J3DModel_setBaseTRMtx(J3DModel* model, const Mtx mtx) {
    fn_800468C4(mtx, model->mBaseTransformMtx);
}

#pragma cplusplus on
extern "C" void fn_8016B0B0(UnkStruct_8016B0B0* self) {
    if (self->unk_0x1CF) {
        UnkCamera* camera = lbl_8053AB10->unk_0x24;
        f32 scale = lbl_8053D968 / camera->unk_0x858;

        for (int i = 0; i < 6; i++) {
            if (self->mModels[i] == NULL) {
                continue;
            }
            if (i == 3 && !self->unk_0x1D0) {
                continue;
            }
            if ((i == 1 || i == 2) && self->unk_0x1D0) {
                continue;
            }

            f32 x = -camera->mViewMtx[0][3];
            f32 z = lbl_8053D96C - lbl_8053D970 * i;
            f32 y = lbl_8053D974 + (z - camera->mViewMtx[1][3]);
            Mtx mtx;

            mtx[0][0] = lbl_8053D93C;
            mtx[0][1] = lbl_8053D944;
            mtx[0][2] = lbl_8053D944;
            mtx[0][3] = x;
            mtx[1][0] = lbl_8053D944;
            mtx[1][1] = lbl_8053D944;
            mtx[1][2] = lbl_8053D93C;
            mtx[1][3] = y;
            mtx[2][0] = lbl_8053D944;
            mtx[2][1] = lbl_8053D93C;
            mtx[2][2] = lbl_8053D944;
            mtx[2][3] = z;

            J3DModel_setBaseScale(self->mModels[i], scale, scale, scale);
            J3DModel_setBaseTRMtx(self->mModels[i], mtx);
            self->mModels[i]->calc();
            self->mModels[i]->entry();
            self->mModels[i]->viewCalc();
        }
    }
}
#pragma cplusplus reset
