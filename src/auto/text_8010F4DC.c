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

typedef struct UnkActor_8010F4DC {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x240 - 0x18];
    /* 0x240 */ s32 mFrame;
    /* 0x244 */ u8 unk_0x244[0x268 - 0x244];
    /* 0x268 */ f32 mAngle;
    /* 0x26C */ u8 unk_0x26C[0x270 - 0x26C];
    /* 0x270 */ f32 mScale;
} UnkActor_8010F4DC;

/* the object fn_8019169C resets */
typedef struct UnkStruct_801902C0 {
    /* 0x000 */ u8 unk_0x000[0x248];
    /* 0x248 */ Vec3f unk_0x248;
    /* 0x254 */ Mtx unk_0x254;
    /* 0x284 */ void* unk_0x284;
    /* 0x288 */ u8 unk_0x288[0x290 - 0x288];
    /* 0x290 */ f32 unk_0x290;
    /* 0x294 */ s32 unk_0x294;
    /* 0x298 */ u8 unk_0x298[0x29C - 0x298];
    /* 0x29C */ s32 unk_0x29C;
    /* 0x2A0 */ s32 unk_0x2A0;
    /* 0x2A4 */ u8 unk_0x2A4;
} UnkStruct_801902C0;

extern const f32 lbl_8053C550; /* 1.0f */
extern const f32 lbl_8053C55C; /* 0.0f */
extern const f32 lbl_8053C5C8; /* 0.01f */
extern const f32 lbl_8053C5CC;
extern const f32 lbl_8053C5D0;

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
        m[2][3] = lbl_8053C55C;
}

static inline void Mtx_setRotate(Mtx m, f32 x, f32 y, f32 z, f32 angle) {
    Vec3f axis;

    axis.x = x;
    axis.y = y;
    axis.z = z;
    fn_8010F668(m, &axis, angle);
}

static inline void Vec3f_set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void UnkStruct_801902C0_show(UnkStruct_801902C0* self, const Mtx mtx, f32 scale, s32 frame) {
    if (self->unk_0x284 != NULL && !self->unk_0x2A4) {
        self->unk_0x2A4 = TRUE;
        self->unk_0x248.x = scale;
        self->unk_0x248.y = scale;
        self->unk_0x248.z = scale;
        Mtx_copy(mtx, self->unk_0x254);
        self->unk_0x290 = lbl_8053C5D0;
        self->unk_0x294 = frame;
        self->unk_0x29C = 0;
        self->unk_0x2A0 = 1;
    }
}

void fn_8010F4DC(UnkActor_8010F4DC* self) {
    Mtx mtx;
    Mtx rotMtx;

    self->mAngle += lbl_8053C5C8;
    fn_80046CFC(mtx, self->mPos.x, self->mPos.y, self->mPos.z);
    Mtx_setRotate(mtx, lbl_8053C550, lbl_8053C55C, lbl_8053C55C, lbl_8053C5CC);
    Mtx_zero(rotMtx);
    Mtx_setRotate(rotMtx, lbl_8053C55C, lbl_8053C55C, lbl_8053C550, self->mAngle);
    fn_800468F8(mtx, rotMtx, mtx);
    self->mFrame++;
    if (self->mFrame >= 200) {
        self->mFrame = 0;
    }
    UnkStruct_801902C0_show(fn_801902C0(), mtx, self->mScale, self->mFrame);
}
