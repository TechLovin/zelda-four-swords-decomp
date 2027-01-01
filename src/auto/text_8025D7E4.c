// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x344 - 0x14];
    /* 0x0344 */ Vec3f mVelocity;
    /* 0x0350 */ u8 unk_0x350[0x3B4 - 0x350];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x3B8[0x3DC - 0x3B8];
    /* 0x03DC */ s32 mDirection;
    /* 0x03E0 */ u8 unk_0x3E0[0x458 - 0x3E0];
    /* 0x0458 */ u8 unk_0x458;
    /* 0x0459 */ u8 unk_0x459[0xB9C - 0x459];
    /* 0x0B9C */ u8 unk_0xB9C;
    /* 0x0B9D */ u8 unk_0xB9D[0x124D - 0xB9D];
    /* 0x124D */ u8 unk_0x124D;
} UnkActor;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
} UnkStruct_8053AB10;

extern const Vec3f lbl_8046AFE0[4]; /* velocity for each direction */
extern f32 lbl_80539D44[]; // __float_epsilon
extern void* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_805400C0; /* 0.5f */
extern const f32 lbl_805400C4; /* 0.0f */
extern const f32 lbl_805400D4;
extern const f32 lbl_805400D8; /* 32.0f */
extern const f32 lbl_805400E0;
extern const f32 lbl_805400FC; /* 3.0f */
extern const f32 lbl_80540130; /* -8.0f */

void fn_80134DE4(void* self, s32 arg1, s32 arg2);
void fn_8024F0E8(UnkActor* self, s32 arg1);
void* fn_802D6A9C(void);
void fn_802D79E8(void* self, s32 arg1, s32 arg2, f32 arg3, f32 arg4);
void fn_802F601C(void* self, Vec3f* pos, s32 type, Vec3f* direction, f32 arg4, f32 arg5);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline f32 Vec3f_lengthSq(const Vec3f* self) {
    return self->x * self->x + self->y * self->y + self->z * self->z;
}

static inline void Vec3f_scale(Vec3f* self, f32 scale) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x * scale;
    self->z *= scale;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_805400C4) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_805400C0 * guess * (lbl_805400FC - x * (guess * guess));
}

static inline void Vec3f_normalize(Vec3f* self) {
    f32 lengthSq = Vec3f_lengthSq(self);

    if (!(lengthSq <= lbl_805400D8 * lbl_80539D44[0])) {
        Vec3f_scale(self, invSqrt(lengthSq));
    }
}

void fn_8025D7E4(UnkActor* self) {
    Vec3f offset;
    Vec3f direction;
    Vec3f pos;
    Vec3f sum;

    self->unk_0x124D = 1;
    self->unk_0x458 = 0;
    self->mVelocity.x = lbl_8046AFE0[self->mDirection].x;
    self->mVelocity.y = lbl_8046AFE0[self->mDirection].y;
    self->mVelocity.z = lbl_8046AFE0[self->mDirection].z;
    fn_8024F0E8(self, 0x20010);
    if (lbl_805400C4 != self->mVelocity.y) {
        fn_802D79E8(fn_802D6A9C(), self->mLayer, lbl_805400E0, lbl_805400C4, 0);
    } else {
        fn_802D79E8(fn_802D6A9C(), self->mLayer, lbl_805400C4, lbl_805400E0, 0);
    }
    fn_80134DE4(lbl_8053AAF8, 1, 0);
    if (self->mDirection == 0 || self->mDirection == 1) {
        Vec3f_set(&offset, lbl_805400C4, lbl_80540130, lbl_805400C4);
    } else {
        offset.x = offset.y = offset.z = lbl_805400C4;
    }
    Vec3f_set(&direction, -self->mVelocity.x, -self->mVelocity.y, lbl_805400C4);
    Vec3f_normalize(&direction);
    Vec3f_copy(&sum, &self->mPos);
    Vec3f_add(&sum, &offset);
    Vec3f_copy(&pos, &sum);
    if (self->mLayer < 8) {
        fn_802F601C(lbl_8053AB10->unk_0x20, &pos, 3, &direction, lbl_805400D4, lbl_805400D4);
    }
    self->unk_0xB9C = 1;
}
