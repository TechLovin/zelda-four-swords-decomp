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

/* Same as fn_801CD8E4 (text_801CD8E4.c) */
static inline BOOL approachValue(f32* value, f32 target, f32 ratio, f32 threshold) {
    if (ratio > lbl_8053EF60) {
        ratio = lbl_8053EF60;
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

    Vec2() {}
    Vec2 operator-(const Vec2& other) const {
        Vec2 result;
        result.x = x - other.x;
        result.y = y - other.y;
        return result;
    }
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

#pragma cplusplus on
extern "C" bool fn_801CD754(Vec2* __restrict pos, const Vec2* target, f32 ratio, f32 minStep, f32 maxStep) {
    f32 distance;
    u8 reached;

    ratio = clamp(ratio, lbl_8053EF7C, lbl_8053EF60);
    Vec2 diff = *target - *pos;
    distance = sqrtf(square(diff.x) + square(diff.y));
    if (distance > lbl_8053EF7C) {
        if (distance * ratio < minStep) {
            ratio = clamp(minStep * (lbl_8053EF60 / distance), ratio, lbl_8053EF60);
        } else if (distance * ratio > maxStep) {
            ratio = clamp(maxStep * (lbl_8053EF60 / distance), lbl_8053EF7C, ratio);
        }
        f32 targetX = target->x;
        approach(&pos->x, targetX, ratio);
        f32 targetY = target->y;
        approach(&pos->y, targetY, ratio);
    }
    reached = *pos == *target;
    return !reached;
}
#pragma cplusplus reset
