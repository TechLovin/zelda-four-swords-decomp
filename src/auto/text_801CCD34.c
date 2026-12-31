// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

extern const f32 lbl_8053EF98; /* 8.0f */

static inline void Vec2f_set(Vec2f* vec, f32 x, f32 y) {
    vec->x = x;
    vec->y = y;
}

void fn_801CCD34(const Vec2f* pos, Vec2f* center) {
    u32 x = (s32)pos->x & 0xFFFFFFF0;
    u32 y = (s32)pos->y & 0xFFFFFFF0;

    center->x = lbl_8053EF98 + x;
    center->y = lbl_8053EF98 + y;
}
