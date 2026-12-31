// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor_80112AE8 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x234 - 0x18];
    /* 0x234 */ s32 mIndex;
    /* 0x238 */ u8 unk_0x238[0x244 - 0x238];
    /* 0x244 */ s32 mFrame;
    /* 0x248 */ f32 mAngle;
    /* 0x24C */ u8 unk_0x24C[0x250 - 0x24C];
    /* 0x250 */ f32 mScale;
} UnkActor_80112AE8;

typedef struct UnkModelEntry_801902C0 {
    /* 0x00 */ Vec3f mScale;
    /* 0x0C */ Mtx mMtx;
    /* 0x3C */ void* unk_0x3C;
    /* 0x40 */ u8 unk_0x40[0x48 - 0x40];
    /* 0x48 */ f32 unk_0x48;
    /* 0x4C */ s32 mFrame;
    /* 0x50 */ u8 unk_0x50[0x54 - 0x50];
    /* 0x54 */ s32 unk_0x54;
    /* 0x58 */ s32 unk_0x58;
    /* 0x5C */ u8 unk_0x5C;
} UnkModelEntry_801902C0; // size 0x60

/* the object fn_8019169C resets; the entry count is a guess (the next known field is at 0x248) */
typedef struct UnkStruct_801902C0 {
    /* 0x000 */ u8 unk_0x000[0x8];
    /* 0x008 */ UnkModelEntry_801902C0 mModels[6];
} UnkStruct_801902C0;

extern const f32 lbl_8053C628; /* 0.0f */
extern const f32 lbl_8053C644; /* 1.0f */
extern const f32 lbl_8053C64C;
extern const f32 lbl_8053C650;
extern const f32 lbl_8053C654;

UnkStruct_801902C0* fn_801902C0(void);
void fn_800468F8(const Mtx a, const Mtx b, Mtx ab);      /* PSMTXConcat */
void fn_80046CFC(Mtx m, f32 x, f32 y, f32 z);            /* PSMTXTrans */
void fn_8010F668(Mtx dst, const Vec3f* axis, f32 angle); /* rotation around an axis */

static inline void Mtx_copy(const Mtx src, Mtx dst) {
    __vec2x32float__ row0xy = *(const __vec2x32float__*)&src[0][0];
    __vec2x32float__ row0zw = *(const __vec2x32float__*)&src[0][2];
    __vec2x32float__ row1xy = *(const __vec2x32float__*)&src[1][0];
    __vec2x32float__ row1zw = *(const __vec2x32float__*)&src[1][2];
    __vec2x32float__ row2xy = *(const __vec2x32float__*)&src[2][0];
    __vec2x32float__ row2zw = *(const __vec2x32float__*)&src[2][2];

    *(__vec2x32float__*)&dst[0][0] = row0xy;
    *(__vec2x32float__*)&dst[0][2] = row0zw;
    *(__vec2x32float__*)&dst[1][0] = row1xy;
    *(__vec2x32float__*)&dst[1][2] = row1zw;
    *(__vec2x32float__*)&dst[2][0] = row2xy;
    *(__vec2x32float__*)&dst[2][2] = row2zw;
}

static inline void Mtx_zero(Mtx m) {
    m[0][0] = m[1][0] = m[2][0] = m[0][1] = m[1][1] = m[2][1] = m[0][2] = m[1][2] = m[2][2] = m[0][3] = m[1][3] =
        m[2][3] = lbl_8053C628;
}

static inline void Vec3f_set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void UnkStruct_801902C0_showModel(UnkStruct_801902C0* self, const Mtx mtx, f32 scale, s32 index,
                                                s32 frame) {
    UnkModelEntry_801902C0* model = &self->mModels[index];
    if (model->unk_0x3C != NULL && !model->unk_0x5C) {
        model->unk_0x5C = TRUE;
        model->mScale.x = scale;
        model->mScale.y = scale;
        model->mScale.z = scale;
        Mtx_copy(mtx, model->mMtx);
        model->unk_0x48 = lbl_8053C654;
        model->mFrame = frame;
        model->unk_0x54 = 0;
        model->unk_0x58 = 1;
    }
}

void fn_80112AE8(UnkActor_80112AE8* self) {
    Mtx mtx;
    Mtx rotMtx;
    Vec3f axisX;
    Vec3f axisZ;

    self->mAngle += lbl_8053C64C;
    fn_80046CFC(mtx, self->mPos.x, self->mPos.y, self->mPos.z);
    axisX.x = lbl_8053C644;
    axisX.z = axisX.y = lbl_8053C628;
    fn_8010F668(mtx, &axisX, lbl_8053C650);
    Mtx_zero(rotMtx);
    Vec3f_set(&axisZ, lbl_8053C628, lbl_8053C628, lbl_8053C644);
    fn_8010F668(rotMtx, &axisZ, self->mAngle);
    fn_800468F8(mtx, rotMtx, mtx);
    self->mFrame++;
    if (self->mFrame >= 200) {
        self->mFrame = 0;
    }
    UnkStruct_801902C0_showModel(fn_801902C0(), mtx, self->mScale, self->mIndex, self->mFrame);
}
