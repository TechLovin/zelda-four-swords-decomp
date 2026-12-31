// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

extern f32 lbl_80539D40[]; /* __float_max */

u8 fn_8022F514(s32 player);
s32 fn_8023DE58(s32 player);
Vec2f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8023F264(s32 player);

static inline f32 square(f32 x) {
    return x * x;
}

