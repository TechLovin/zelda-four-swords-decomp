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

s32 fn_801CCE3C(const Vec2f* pos, s32 value) {
    f32 minDistance = lbl_80539D40[0];
    s32 nearest = -1;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (fn_8023F264(i) && value == fn_8023DE58(i) && !fn_8022F514(i)) {
            f32 distance = square(fn_8023E724(i)->x - pos->x) + square(fn_8023E724(i)->y - pos->y);
            if (distance < minDistance) {
                minDistance = distance;
                nearest = i;
            }
        }
    }
    return nearest;
}
