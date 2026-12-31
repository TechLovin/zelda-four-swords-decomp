/* Functions from 0x801CC29C to 0x801CC350, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct Rectf {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} Rectf; // size 0x10

extern const f32 lbl_8053EF7C; /* 0.0f */
BOOL fn_801CC29C(const Rectf* bounds, const Rectf* inner, Vec2f* __restrict offset) {
    BOOL isOutside = FALSE;
    f32 diff;

    offset->x = lbl_8053EF7C;
    offset->y = lbl_8053EF7C;
    diff = bounds->left - inner->left;
    if (diff > lbl_8053EF7C) {
        offset->x += diff;
        isOutside = TRUE;
    }
    diff = inner->right - bounds->right;
    if (diff > lbl_8053EF7C) {
        offset->x -= diff;
        isOutside = TRUE;
    }
    diff = bounds->top - inner->top;
    if (diff > lbl_8053EF7C) {
        offset->y += diff;
        isOutside = TRUE;
    }
    diff = inner->bottom - bounds->bottom;
    if (diff > lbl_8053EF7C) {
        offset->y -= diff;
        isOutside = TRUE;
    }
    return isOutside;
}
