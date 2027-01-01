// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry; // size 0x8

// Same actor as in text_80115BC4.c
typedef struct UnkActor {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ Vec3f mPos;
} UnkActor;

extern SinCosEntry lbl_8052EBC0[]; // JMath sin/cos table, 2048 entries
extern f32 lbl_80539D44[]; // __float_epsilon
extern const f32 lbl_8053C6D0; /* 0.0f */
extern const f32 lbl_8053C6E4; /* 100.0f */
extern const f32 lbl_8053C6F0; /* 0.5f */
extern const f32 lbl_8053C6F4; /* 32.0f */
extern const f32 lbl_8053C6F8; /* 3.0f */
extern const f32 lbl_8053C6FC;
extern const f32 lbl_8053C700;
extern const f32 lbl_8053C704;
extern const f32 lbl_8053C708;
extern const f32 lbl_8053C70C;

s32 fn_801CD950(f32* value, f32 target, f32 step);

static inline f32 square(f32 x) {
    return x * x;
}

static inline f32 sinS(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosS(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline void Vec2f_Rotate(Vec2f* dst, const Vec2f* src, s16 angle) {
    f32 cos = cosS(angle);
    f32 sin = sinS(angle);

    dst->x = src->x * cos - src->y * sin;
    dst->y = src->x * sin + src->y * cos;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053C6D0) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_8053C6F0 * guess * (lbl_8053C6F8 - x * (guess * guess));
}

static inline f32 sqrtf(f32 x) {
    f32 guess;

    if (x <= lbl_8053C6D0) {
        return x;
    }
    guess = __frsqrte(x);
    return x * (lbl_8053C6F0 * guess * (lbl_8053C6F8 - x * (guess * guess)));
}

static inline void Vec3f_Set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void Vec3f_Sub(Vec3f* dst, const Vec3f* a, const Vec3f* b) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&a->x - *(const __vec2x32float__*)&b->x;
    f32 z = a->z - b->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

void fn_80115D8C(UnkActor* self, const Vec3f* __restrict pos, Vec3f* __restrict offset) {
    Vec3f target;
    f32 length;

    Vec3f_Set(offset, lbl_8053C6D0, lbl_8053C6D0, lbl_8053C6D0);
    if (pos->z <= lbl_8053C6E4) {
        if (square(pos->x - self->mPos.x) + square(pos->y - self->mPos.y) <= lbl_8053C6FC) {
            Vec2f delta;
            Vec2f dir;
            f32 lengthSq;
            f32 cos;
            f32 sin;

            delta.x = pos->x - self->mPos.x;
            delta.y = pos->y - self->mPos.y;
            cos = cosS(-0x600);
            sin = sinS(-0x600);
            dir.x = delta.x * cos - delta.y * sin;
            dir.y = delta.x * sin + delta.y * cos;
            lengthSq = dir.x * dir.x + dir.y * dir.y;
            if (lengthSq <= lbl_8053C6F4 * lbl_80539D44[0]) {
                dir.x = lbl_8053C6D0;
                dir.y = lbl_8053C700;
            } else {
                length = sqrtf(lengthSq);
                fn_801CD950(&length, lbl_8053C704, lbl_8053C708);
                if (!(lengthSq <= lbl_8053C6F4 * lbl_80539D44[0])) {
                    f32 scale = dir.x * dir.x + dir.y * dir.y;

                    scale = invSqrt(scale);
                    dir.x *= scale;
                    dir.y *= scale;
                }
                dir.x *= length;
                dir.y *= length;
            }
            target.x = dir.x + self->mPos.x;
            target.y = dir.y + self->mPos.y;
            target.z = pos->z;
            Vec3f_Sub(offset, &target, pos);
            offset->z = lbl_8053C70C;
        }
    }
}
