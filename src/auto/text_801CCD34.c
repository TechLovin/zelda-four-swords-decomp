// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

extern const f32 lbl_8053EF98; /* 8.0f */

void fn_801CCD34(const Vec2f* __restrict pos, Vec2f* __restrict center) {
    center->x = lbl_8053EF98 + ((s32)pos->x & 0xFFFFFFF0);
    center->y = lbl_8053EF98 + ((s32)pos->y & 0xFFFFFFF0);
}
