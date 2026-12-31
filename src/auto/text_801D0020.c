/* Functions from 0x801D0020 to 0x801D0280, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor_801D0020 {
    /* 0x000 */ u8 unk_0x0[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x194];
    /* 0x1AC */ Vec3f mPlayerPos[4];
} UnkActor_801D0020;

extern f32 lbl_80539D44[]; // __float_epsilon
extern const f32 lbl_8053EFC4; // 0.0f
extern const f32 lbl_8053EFE0; // 32.0f
extern const f32 lbl_8053EFE4; // 0.5f
extern const f32 lbl_8053EFE8; // 3.0f

static inline f32 square(f32 x) {
    return x * x;
}

static inline f32 lengthSquared(f32 x, f32 y) {
    return x * x + y * y;
}

static inline f32 fastSqrt(f32 x) {
    if (x > lbl_8053EFC4) {
        f32 guess = __frsqrte(x);
        x = guess * x;
    }
    return x;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053EFC4) {
        return x;
    }
    guess = __frsqrte(x);
    x = lbl_8053EFE4 * guess * (lbl_8053EFE8 - x * (guess * guess));
    return x;
}

s32 fn_801D0020(UnkActor_801D0020* self, const Vec2f* pos, s32 player, u8 useShortAxis) {
    const Vec3f* target = &self->mPlayerPos[player];
    f32 dx = __fabsf(target->x - pos->x);
    f32 dy = __fabsf(target->y - pos->y);

    if ((dx > dy && useShortAxis == 0) || (dx <= dy && useShortAxis == 1)) {
        if (pos->x < target->x) {
            return 0;
        }
        return 1;
    }
    if (pos->y < target->y) {
        return 2;
    }
    return 3;
}

void fn_801D00B4(UnkActor_801D0020* self, s32 player, f32 maxSpeed, Vec2f* out) {
    const Vec3f* target = &self->mPlayerPos[player];
    f32 x = target->x - self->mPos.x;
    f32 y = target->y - self->mPos.y;
    f32 length = x * x + y * y;
    f32 dx;
    f32 dy;
    f32 distance;

    if (!(length <= lbl_8053EFE0 * lbl_80539D44[0])) {
        f32 scale = invSqrt(length);
        x *= scale;
        y *= scale;
    }
    dx = target->x - self->mPos.x;
    dy = target->y - self->mPos.y;
    out->x = x;
    out->y = y;
    distance = fastSqrt(square(dx) + square(dy));
    if (distance < maxSpeed) {
        maxSpeed = distance;
    }
    out->x *= maxSpeed;
    out->y *= maxSpeed;
}

void fn_801D01A0(UnkActor_801D0020* self, const Vec2f* target, Vec2f* out, f32 maxSpeed) {
    f32 x = target->x - self->mPos.x;
    f32 y = target->y - self->mPos.y;
    f32 length = x * x + y * y;
    f32 distance;

    if (!(length <= lbl_8053EFE0 * lbl_80539D44[0])) {
        if (!(length <= lbl_8053EFC4)) {
            f32 guess = __frsqrte(length);
            length = lbl_8053EFE4 * guess * (lbl_8053EFE8 - length * (guess * guess));
        }
        x *= length;
        y *= length;
    }
    distance = square(target->x - self->mPos.x) + square(target->y - self->mPos.y);
    out->x = x;
    out->y = y;
    distance = fastSqrt(distance);
    if (distance < maxSpeed) {
        maxSpeed = distance;
    }
    out->x *= maxSpeed;
    out->y *= maxSpeed;
}

