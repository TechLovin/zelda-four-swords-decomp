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

typedef struct UnkActor_8036AA60 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x238 - 0x18];
    /* 0x238 */ u8 mIsAnimating;
    /* 0x23C */ s32 mType;
    /* 0x240 */ u8 unk_0x240[0x244 - 0x240];
    /* 0x244 */ s32 mAnim;
    /* 0x248 */ u8 unk_0x248[0x254 - 0x248];
    /* 0x254 */ s32 mFrame;
    /* 0x258 */ u8 unk_0x258[0x280 - 0x258];
    /* 0x280 */ f32 mAngle;
} UnkActor_8036AA60;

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

/* the actor's constant tables (0x80474C38-0x80474CE0), shared with the functions around this one */
const char lbl_80474C38[] = "kk_black.bti";
const s32 lbl_80474C48[8] = { 0x199, 0x1E7, 0x17F, 0x201, 0x1CD, 0x1B3, 0x21B, 0x21B };
const s32 lbl_80474C68[9] = { 0x837, 0x838, 0x839, 0x83B, 0x83C, 0x83D, 0x83E, 0x83F, 0x849 };
const s32 sAnimStartFrames[3] = { 0, 201, 401 };
const s32 sAnimEndFrames[3] = { 200, 400, 600 };
const s16 lbl_80474CA4[6] = { -0x1555, 0x1555, 0x4000, 0x6AAB, -0x6AAB, 0 };
const s32 lbl_80474CB0[5] = { 30, 55, 10, 45, 60 };
const s32 sModelIndices[7] = { 1, 4, 0, 5, 3, 2, 6 };

extern const f32 lbl_80542C58; /* 1.0f */
extern const f32 lbl_80542C6C; /* 0.0f */
extern const f32 lbl_80542CA4; /* 0.5f */
extern const f32 lbl_80542CC4;
extern const f32 lbl_80542CC8;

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
        m[2][3] = lbl_80542C6C;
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
        model->unk_0x48 = lbl_80542CC8;
        model->mFrame = frame;
        model->unk_0x54 = 0;
        model->unk_0x58 = 2;
    }
}

void fn_8036AA60(UnkActor_8036AA60* self) {
    Mtx mtx;
    Mtx rotMtx;
    Vec3f axisX;
    Vec3f axisZ;

    fn_80046CFC(mtx, self->mPos.x, self->mPos.y, self->mPos.z);
    axisX.x = lbl_80542C58;
    axisX.z = axisX.y = lbl_80542C6C;
    fn_8010F668(mtx, &axisX, lbl_80542CC4);
    Mtx_zero(rotMtx);
    Vec3f_set(&axisZ, lbl_80542C6C, lbl_80542C6C, lbl_80542C58);
    fn_8010F668(rotMtx, &axisZ, self->mAngle);
    fn_800468F8(mtx, rotMtx, mtx);
    if (self->mIsAnimating) {
        self->mFrame++;
    }
    switch (self->mAnim) {
        case 0:
        case 2:
            if (self->mFrame >= sAnimEndFrames[self->mAnim]) {
                self->mFrame = sAnimStartFrames[self->mAnim];
            }
            break;
        case 1:
            if (self->mFrame >= sAnimEndFrames[self->mAnim]) {
                self->mAnim = 2;
            }
            break;
    }
    UnkStruct_801902C0_showModel(fn_801902C0(), mtx, lbl_80542CA4, sModelIndices[self->mType], self->mFrame);
}
