/* Functions from 0x80210E90 to 0x80211078, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 pad_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 pad_0x018[0x3C];
    /* 0x054 */ f32 mScaleX;
    /* 0x058 */ u8 pad_0x058[0x1F0];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 pad_0x24C[0x158];
    /* 0x3A4 */ f32 unk_0x3A4; // longest pull per call
} UnkActor;

extern f32 lbl_80539D44[]; // __float_epsilon
extern const f32 lbl_8053FAF8; /* 0.0f */
extern const f32 lbl_8053FAFC; /* 0.9f */
extern const f32 lbl_8053FB00; /* 16.0f */
extern const f32 lbl_8053FB04; /* 2.0f */
extern const f32 lbl_8053FB08; /* 32.0f */
extern const f32 lbl_8053FB0C; /* 0.5f */
extern const f32 lbl_8053FB10; /* 3.0f */

static inline f32 square(f32 x) {
    return x * x;
}

static inline f32 sqrtf(f32 x) {
    if (x > lbl_8053FAF8) {
        x = (f32)__frsqrte(x) * x;
    }
    return x;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053FAF8) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_8053FB0C * guess * (lbl_8053FB10 - x * (guess * guess));
}

static inline f32 minf(f32 a, f32 b) {
    return __fsel(a - b, b, a);
}

static inline void Vec3f_Sub(Vec3f* dst, const Vec3f* a, const Vec3f* b) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&a->x - *(const __vec2x32float__*)&b->x;
    f32 z = a->z - b->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_Scale(Vec3f* v, f32 scale) {
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline f32 Vec3f_LengthSq(const Vec3f* v) {
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline void Vec3f_Normalize(Vec3f* v) {
    f32 lengthSq = Vec3f_LengthSq(v);

    if (!(lengthSq <= lbl_8053FB08 * lbl_80539D44[0])) {
        Vec3f_Scale(v, invSqrt(lengthSq));
    }
}

static inline void Vec3f_Set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

void fn_80210E90(UnkActor* self, const Vec3f* pos, Vec3f* pull) {
    Vec3f_Set(pull, lbl_8053FAF8, lbl_8053FAF8, lbl_8053FAF8);

    if (pos->z <= lbl_8053FAF8 && self->unk_0x248 != 0) {
        f32 radius = lbl_8053FAFC * (lbl_8053FB00 * self->mScaleX);

        if (radius > lbl_8053FB04) {
            f32 dx = pos->x - self->mPos.x;
            f32 dy = pos->y - self->mPos.y;
            f32 distance = sqrtf(square(dx) + square(dy));

            if (distance > lbl_8053FB04 && distance <= radius) {
                Vec3f_Sub(pull, &self->mPos, pos);
                pull->z = lbl_8053FAF8;
                Vec3f_Normalize(pull);
                Vec3f_Scale(pull, minf(distance - lbl_8053FB04, self->unk_0x3A4));
            }
        }
    }
}

BOOL fn_80211000(UnkActor* self, const Vec3f* pos) {
    BOOL result = FALSE;

    if (pos->z <= lbl_8053FAF8 && self->unk_0x248 != 0) {
        f32 radius = lbl_8053FAFC * (lbl_8053FB00 * self->mScaleX);
        f32 dx = pos->x - self->mPos.x;
        f32 dy = pos->y - self->mPos.y;

        if (square(dx) + square(dy) <= square(radius)) {
            result = TRUE;
        }
    }
    return result;
}
