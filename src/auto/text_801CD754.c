// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

extern const f32 lbl_8053EF60; /* 1.0f */
extern const f32 lbl_8053EF7C; /* 0.0f */
extern const f32 lbl_8053EF8C; /* 0.5f */
extern const f32 lbl_8053EF90; /* 3.0f */

static inline f32 square(f32 x) {
    return x * x;
}

static inline f32 clamp(f32 value, f32 min, f32 max) {
    if (value > max) {
        value = max;
    } else if (value < min) {
        value = min;
    }
    return value;
}

static inline f32 sqrtf(f32 x) {
    f32 guess;

    if (x <= lbl_8053EF7C) {
        return x;
    }
    guess = __frsqrte(x);
    return x * (lbl_8053EF8C * guess * (lbl_8053EF90 - x * (guess * guess)));
}

#pragma cplusplus on

struct Vec2 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;

    Vec2(f32 newX, f32 newY) {
        x = newX;
        y = newY;
    }
    Vec2 operator-(const Vec2& other) const { return Vec2(x - other.x, y - other.y); }
    bool operator==(const Vec2& other) const { return x == other.x && y == other.y; }
    f32 length() const { return sqrtf(square(x) + square(y)); }
};

#pragma cplusplus reset

static inline void approach(f32* value, f32 target, f32 ratio) {
    if (ratio > lbl_8053EF60) {
        ratio = lbl_8053EF60;
    }
    *value += ratio * (target - *value);
}

BOOL fn_801CD754(Vec2f* pos, const Vec2f* target, f32 ratio, f32 minStep, f32 maxStep) {
    Vec2f diff;
    f32 distance;

    ratio = clamp(ratio, lbl_8053EF7C, lbl_8053EF60);
    Vec2f_sub(&diff, target, pos);
    distance = Vec2f_length(&diff);
    if (distance > lbl_8053EF7C) {
        if (distance * ratio < minStep) {
            ratio = clamp(minStep * (lbl_8053EF60 / distance), ratio, lbl_8053EF60);
        } else if (distance * ratio > maxStep) {
            ratio = clamp(maxStep * (lbl_8053EF60 / distance), lbl_8053EF7C, ratio);
        }
        approach(&pos->x, target->x, ratio);
        approach(&pos->y, target->y, ratio);
    }
    return !Vec2f_equals(pos, target);
}
