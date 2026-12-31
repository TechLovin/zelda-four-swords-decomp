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

    if (x <= 0.0f) {
        return x;
    }
    guess = __frsqrte(x);
    return x * (0.5f * guess * (3.0f - x * (guess * guess)));
}

/* Same as fn_801CD8E4 (text_801CD8E4.c) */
static inline BOOL approachValue(f32* value, f32 target, f32 ratio, f32 threshold) {
    if (ratio > 1.0f) {
        ratio = 1.0f;
    }
    threshold = __fabsf(threshold);
    *value += ratio * (target - *value);
    if (__fabsf(*value - target) <= threshold) {
        return FALSE;
    }
    return TRUE;
}

#pragma cplusplus on

struct Vec2 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;

    Vec2(const Vec2& a, const Vec2& b) {
        x = a.x - b.x;
        y = a.y - b.y;
    }
    Vec2 operator-(const Vec2& other) const { return Vec2(*this, other); }
    f32 lengthSquared() const { return square(x) + square(y); }
    bool operator==(const Vec2& other) const { return x == other.x && y == other.y; }
    f32 length() const {
        return sqrtf(square(x) + square(y));
    }
};

#pragma cplusplus reset

static inline void approach(f32* value, f32 target, f32 ratio) {
    if (ratio > 1.0f) {
        ratio = 1.0f;
    }
    *value += ratio * (target - *value);
}

#pragma cplusplus on
extern "C" bool fn_801CD754(Vec2* __restrict pos, const Vec2* target, f32 ratio, f32 minStep, f32 maxStep) {
    f32 distance;
    u8 reached;

    ratio = clamp(ratio, 0.0f, 1.0f);
    distance = (*target - *pos).length();
    if (distance > 0.0f) {
        if (distance * ratio < minStep) {
            ratio = clamp(minStep * (1.0f / distance), ratio, 1.0f);
        } else if (distance * ratio > maxStep) {
            ratio = clamp(maxStep * (1.0f / distance), 0.0f, ratio);
        }
        approachValue(&pos->x, target->x, ratio, 0.0f);
        approachValue(&pos->y, target->y, ratio, 0.0f);
    }
    reached = *pos == *target;
    return !reached;
}
#pragma cplusplus reset
