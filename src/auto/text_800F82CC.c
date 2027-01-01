// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

extern const f32 lbl_8053BFD0;
extern const f32 lbl_8053BFD4;

/* Moves *value towards target by step; TRUE once it's there. Both are rounded to 4 decimals. */
static inline BOOL stepTo(f32* value, f32 target, f32 step) {
    *value = lbl_8053BFD0 * (f32)(s32)(lbl_8053BFD4 * *value);
    target = lbl_8053BFD0 * (f32)(s32)(lbl_8053BFD4 * target);
    if (*value > target) {
        *value -= step;
        if (*value <= target) {
            *value = target;
            return TRUE;
        }
    } else {
        *value += step;
        if (*value >= target) {
            *value = target;
            return TRUE;
        }
    }
    return FALSE;
}

s8 fn_800F82CC(Vec3f* pos, Vec3f* target, f32 step) {
    u8 count = 0;

    count += stepTo(&pos->x, target->x, step);
    count += stepTo(&pos->y, target->y, step);
    count += stepTo(&pos->z, target->z, step);
    return count == 3;
}
