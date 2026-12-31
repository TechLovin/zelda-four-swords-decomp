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

    Vec2(f32 newX, f32 newY) {
        x = newX;
        y = newY;
    }
    Vec2 operator-(const Vec2& other) const {
        f32 dx = x - other.x;
        f32 dy = y - other.y;
        return Vec2(dx, dy);
    }
    bool operator==(const Vec2& other) const { return x == other.x && y == other.y; }
    f32 length() const {
        f32 squareX = square(x);
        f32 squareY = square(y);
        return sqrtf(squareX + squareY);
    }
};

#pragma cplusplus reset

static inline void approach(f32* value, f32 target, f32 ratio) {
    f32 current;

    if (ratio > lbl_8053EF60) {
        ratio = lbl_8053EF60;
    }
    current = *value;
    *value = current + ratio * (target - current);
}

#pragma cplusplus on
extern "C" bool fn_801CD754(Vec2* __restrict pos, const Vec2* target, f32 ratio, f32 minStep, f32 maxStep) {
    f32 distance;
    u8 reached;

    ratio = clamp(ratio, lbl_8053EF7C, lbl_8053EF60);
    distance = (*target - *pos).length();
    if (distance > lbl_8053EF7C) {
        if (distance * ratio < minStep) {
            ratio = clamp(minStep * (lbl_8053EF60 / distance), ratio, lbl_8053EF60);
        } else if (distance * ratio > maxStep) {
            ratio = clamp(maxStep * (lbl_8053EF60 / distance), lbl_8053EF7C, ratio);
        }
        approach(&pos->x, target->x, ratio);
        approach(&pos->y, target->y, ratio);
    }
    reached = *pos == *target;
    return !reached;
}
#pragma cplusplus reset
