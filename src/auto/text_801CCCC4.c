// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    f32 x, y;
} Vec2f;

extern const f32 lbl_8053EF98; /* 8.0f */

void fn_801CCCC4(Vec2f* pos) {
    pos->x = lbl_8053EF98 + ((s32)pos->x & 0xFFFFFFF0);
    pos->y = lbl_8053EF98 + ((s32)pos->y & 0xFFFFFFF0);
}
