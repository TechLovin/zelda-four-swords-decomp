/* Functions from 0x8018A684 to 0x8018A6B4, found by decomp-toolkit. */
#include "common.h"
typedef struct {
    f32 x;
    f32 y;
} Vec2f;


void fn_8018A6A0(Vec2f* vec, f32 x, f32 y) {
    vec->x = x;
    vec->y = y;
}

s32 fn_8018A6AC(void) {
    extern s32 lbl_8053AF80;
    return lbl_8053AF80;
}
