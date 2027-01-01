// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ s32 unk_0x4C;
    /* 0x50 */ u8 unk_0x50[0x38];
    /* 0x88 */ u8 unk_0x88;
} UnkStruct_8053AAF8;

typedef struct UnkCamera {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ Mtx mViewMtx;
} UnkCamera;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkCamera* mCamera;
} UnkStruct_8053AB10;

#pragma cplusplus on
extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053D93C; /* 1.0f */
extern const f32 lbl_8053D944; /* 0.0f */
extern const f32 lbl_8053D950; /* 1.5f */
extern const f32 lbl_8053D954; /* 1.0f / 512.0f */

void fn_800468C4(const Mtx src, Mtx dst); /* PSMTXCopy */
}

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
    void setBaseTRMtx(const Mtx mtx) { fn_800468C4(mtx, mBaseTransformMtx); }

    /* 0x04 */ u8 unk_0x04[0x14];
    /* 0x18 */ Vec3f mBaseScale;
    /* 0x24 */ Mtx mBaseTransformMtx;
}; /* the rest isn't needed here */

static inline bool isActive(const UnkStruct_8053AAF8* self) {
    return self->unk_0x4C == 0xB ? true : self->unk_0x88 == 2;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_add(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    *(__vec2x32float__*)&dst->x = *(__vec2x32float__*)&dst->x + *(const __vec2x32float__*)&src->x;
    dst->z += src->z;
}

/* camera position to the position of a layer that repeats every 512 units */
static inline f32 getScrollPos(f32 cameraPos, f32 rate) {
    f32 scroll = cameraPos * rate;

    return (cameraPos - scroll) + (f32)((s32)(scroll / 512.0f) * 512);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8016A7DC(void* self, J3DModel* model, const Vec3f* offset, s32 layer, u8 scrollX, u8 scrollY, f32 rate,
                            f32 scale) {
    Mtx mtx;
    Vec3f pos;
    UnkCamera* camera;
    f32 z;

    if (layer == 1 && isActive(lbl_8053AAF8)) {
        return;
    }

    camera = lbl_8053AB10->mCamera;
    z = lbl_8053D950 * (f32)(layer * 1024);
    if (scrollX) {
        pos.x = getScrollPos(-camera->mViewMtx[0][3], rate);
    } else {
        pos.x = lbl_8053D944;
    }
    if (scrollY) {
        pos.y = getScrollPos(-camera->mViewMtx[1][3], rate);
    } else {
        pos.y = lbl_8053D944;
    }
    pos.z = z;
    pos.y += z;
    Vec3f_add(&pos, offset);

    mtx[0][0] = lbl_8053D93C;
    mtx[0][1] = lbl_8053D944;
    mtx[0][2] = lbl_8053D944;
    mtx[0][3] = pos.x;
    mtx[1][0] = lbl_8053D944;
    mtx[1][1] = lbl_8053D944;
    mtx[1][2] = lbl_8053D93C;
    mtx[1][3] = pos.y;
    mtx[2][0] = lbl_8053D944;
    mtx[2][1] = lbl_8053D93C;
    mtx[2][2] = lbl_8053D944;
    mtx[2][3] = pos.z;

    Vec3f_set(&model->mBaseScale, scale, lbl_8053D93C, scale);
    model->setBaseTRMtx(mtx);
    model->calc();
    model->entry();
    model->viewCalc();
}
#pragma cplusplus reset
