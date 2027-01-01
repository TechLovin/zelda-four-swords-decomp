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

typedef struct UnkActor_8011395C {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x234 - 0x18];
    /* 0x234 */ u8 mIsAnimating;
    /* 0x238 */ s32 mType;
    /* 0x23C */ u8 unk_0x23C[0x240 - 0x23C];
    /* 0x240 */ s32 mAnim;
    /* 0x244 */ u8 unk_0x244[0x24C - 0x244];
    /* 0x24C */ s32 mFrame;
    /* 0x250 */ u8 unk_0x250[0x258 - 0x250];
    /* 0x258 */ f32 mAngle;
} UnkActor_8011395C;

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

/* the object fn_8019169C resets; at least 7 entries: sModelIndices goes up to 6 */
typedef struct UnkStruct_801902C0 {
    /* 0x000 */ u8 unk_0x000[0x8];
    /* 0x008 */ UnkModelEntry_801902C0 mModels[7];
} UnkStruct_801902C0;

/* the actor's constant tables; the size of mModelIndices is not known */
typedef struct UnkTables_804647C8 {
    /* 0x000 */ u8 unk_0x000[0xEC];
    /* 0x0EC */ s32 mStartFrames[3];
    /* 0x0F8 */ s32 mEndFrames[3];
    /* 0x104 */ s32 mModelIndices[1];
} UnkTables_804647C8;

extern const UnkTables_804647C8 lbl_804647C8;

typedef struct UnkAnimFrame {
    /* 0x0 */ s16 mId;
    /* 0x2 */ s16 mDuration;
} UnkAnimFrame;

const UnkAnimFrame lbl_804647E4[7] = { { 0, 9 }, { 1, 9 }, { 2, 9 }, { 3, 9 }, { 4, 9 }, { 5, 9 }, { -1, -1 } };
const UnkAnimFrame lbl_80464800[4] = { { 11, 10 }, { 10, 30 }, { 8, 10 }, { -1, -1 } };
const UnkAnimFrame lbl_80464810[4] = { { 0, 9 }, { 1, 9 }, { 2, 9 }, { -1, -1 } };
const char lbl_80464820[] = "kk_black.bti";
const s32 lbl_80464830[15] = { 0x199, 0x1E7, 0x17F, 0x201, 0x1CD, 0x1B3, 0x21B, 0x21B,
                               0x14C, 0x173, 0x20E, 0x21A, 0x29B, 0x2B1, 0x2CD };
const s32 lbl_8046486C[18] = { 0,    0,    0,    150,  510,  810,  1010, 1310, 1410,
                               1460, 1760, 1760, 2030, 2130, 2130, 2220, 2260, 2420 };
const s32 sAnimStartFrames[3] = { 0, 201, 401 };
const s32 sAnimEndFrames[3] = { 200, 400, 600 };
const s32 sModelIndices[7] = { 1, 4, 0, 5, 3, 2, 6 };

extern const f32 lbl_8053C690; /* 1.0f */
extern const f32 lbl_8053C694;
extern const f32 lbl_8053C69C; /* 0.0f */
extern const f32 lbl_8053C6A4;
extern const f32 lbl_8053C6A8;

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
        m[2][3] = lbl_8053C69C;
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
        model->unk_0x48 = lbl_8053C6A8;
        model->mFrame = frame;
        model->unk_0x54 = 0;
        model->unk_0x58 = 2;
    }
}

void fn_8011395C(UnkActor_8011395C* self) {
    Mtx mtx;
    Mtx rotMtx;
    Vec3f axisX;
    Vec3f axisZ;

    fn_80046CFC(mtx, self->mPos.x, self->mPos.y, self->mPos.z);
    axisX.x = lbl_8053C690;
    axisX.z = axisX.y = lbl_8053C69C;
    fn_8010F668(mtx, &axisX, lbl_8053C6A4);
    Mtx_zero(rotMtx);
    Vec3f_set(&axisZ, lbl_8053C69C, lbl_8053C69C, lbl_8053C690);
    fn_8010F668(rotMtx, &axisZ, self->mAngle);
    fn_800468F8(mtx, rotMtx, mtx);
    if (self->mIsAnimating) {
        self->mFrame++;
    }
    switch (self->mAnim) {
        case 0:
        case 2:
            if (self->mFrame >= lbl_804647C8.mEndFrames[self->mAnim]) {
                self->mFrame = lbl_804647C8.mStartFrames[self->mAnim];
            }
            break;
        case 1:
            if (self->mFrame >= lbl_804647C8.mEndFrames[self->mAnim]) {
                self->mAnim = 2;
            }
            break;
    }
    UnkStruct_801902C0_showModel(fn_801902C0(), mtx, lbl_8053C694, lbl_804647C8.mModelIndices[self->mType],
                                 self->mFrame);
}
