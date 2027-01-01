// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma gen_fsel on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

/* Built by fn_80212800 */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x54 - 0x18];
    /* 0x054 */ f32 mScaleX;
    /* 0x058 */ u8 unk_0x058[0x248 - 0x58];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C[0x3A4 - 0x24C];
    /* 0x3A4 */ f32 unk_0x3A4; // longest pull per call
} UnkActor;

extern f32 lbl_80539D44[];     /* __float_epsilon */
extern const f32 lbl_8053FAF8; /* 0.0f */
extern const f32 lbl_8053FAFC; /* 0.9f */
extern const f32 lbl_8053FB00; /* 16.0f */
extern const f32 lbl_8053FB04; /* 2.0f */
extern const f32 lbl_8053FB08; /* 32.0f */
extern const f32 lbl_8053FB0C; /* 0.5f */
extern const f32 lbl_8053FB10; /* 3.0f */

u8 fn_801D0B44(UnkActor* self, s32 player);
void fn_8022CD48(s32 index);
void fn_80230FD0(s32 index, s32 arg1);
u8 fn_8023513C(s32 index);
s32 fn_8023725C(s32 index);
s32 fn_802373EC(s32 index);
void fn_8023DFF4(s32 player, const Vec3f* offset);
Vec3f* fn_8023E724(s32 player); /* the player's position */

static inline f32 square(f32 x) {
    return x * x;
}

static inline f32 fastSqrt(f32 x) {
    if (x > lbl_8053FAF8) {
        f32 guess = __frsqrte(x);
        x = guess * x;
    }
    return x;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;
    f32 result;

    if (x <= lbl_8053FAF8) {
        return x;
    }
    guess = __frsqrte(x);
    result = lbl_8053FB0C * guess * (lbl_8053FB10 - x * (guess * guess));
    return result;
}

static inline f32 minf(f32 a, f32 b) {
    return a - b >= 0.0f ? b : a;
}

static inline void Vec3f_set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void Vec3f_sub(Vec3f* dst, const Vec3f* a, const Vec3f* b) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&a->x - *(const __vec2x32float__*)&b->x;
    dst->z = a->z - b->z;
}

static inline void Vec3f_scale(Vec3f* v, f32 scale) {
    *(__vec2x32float__*)&v->x = *(__vec2x32float__*)&v->x * scale;
    v->z *= scale;
}

static inline f32 Vec3f_lengthSq(const Vec3f* v) {
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline void Vec3f_normalize(Vec3f* v) {
    f32 lengthSq = Vec3f_lengthSq(v);

    if (!(lengthSq <= lbl_8053FB08 * lbl_80539D44[0])) {
        Vec3f_scale(v, invSqrt(lengthSq));
    }
}

/* same code as fn_80210E90 */
static inline void getPull(UnkActor* self, const Vec3f* pos, Vec3f* pull) {
    Vec3f_set(pull, lbl_8053FAF8, lbl_8053FAF8, lbl_8053FAF8);

    if (pos->z <= lbl_8053FAF8 && self->unk_0x248 != 0) {
        f32 radius = lbl_8053FAFC * (lbl_8053FB00 * self->mScaleX);

        if (radius > lbl_8053FB04) {
            f32 dx = pos->x - self->mPos.x;
            f32 dy = pos->y - self->mPos.y;
            f32 distance = fastSqrt(square(dx) + square(dy));

            if (lbl_8053FB04 < distance && distance <= radius) {
                Vec3f_sub(pull, &self->mPos, pos);
                pull->z = lbl_8053FAF8;
                Vec3f_normalize(pull);
                Vec3f_scale(pull, minf(distance - lbl_8053FB04, self->unk_0x3A4));
            }
        }
    }
}

/* same code as fn_80211000 */
static inline u8 isInside(UnkActor* self, const Vec3f* pos) {
    u8 result = FALSE;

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

void fn_80211EB0(UnkActor* self) {
    s32 i;

    if (self->unk_0x248 != 0) {
        for (i = 0; i < 4; i++) {
            if (fn_801D0B44(self, i) && isInside(self, fn_8023E724(i)) &&
                !(fn_802373EC(i) == 1 && fn_8023725C(i) == 2 && fn_8023513C(i))) {
                Vec3f pull;

                getPull(self, fn_8023E724(i), &pull);
                fn_8023DFF4(i, &pull);
                fn_8022CD48(i);
                fn_80230FD0(i, 0x20045);
            }
        }
    }
}
