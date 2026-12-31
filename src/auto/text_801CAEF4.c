// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

extern const f32 lbl_8053EF38; /* 7.0f */

u8 fn_801F15BC(void* self, s32 layer, const Vec3f* pos);

static inline Vec3f* Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
    return self;
}

BOOL fn_801CAEF4(void* self, const Vec3f* pos, s32 layer) {
    Vec3f upperLeft;
    Vec3f upperRight;
    Vec3f lowerLeft;
    Vec3f lowerRight;
    BOOL result = FALSE;

    if (fn_801F15BC(self, layer, pos) ||
        fn_801F15BC(self, layer, Vec3f_set(&upperLeft, pos->x - 7.0f, pos->y - 7.0f, pos->z)) ||
        fn_801F15BC(self, layer, Vec3f_set(&upperRight, 7.0f + pos->x, pos->y - 7.0f, pos->z)) ||
        fn_801F15BC(self, layer, Vec3f_set(&lowerLeft, pos->x - 7.0f, 7.0f + pos->y, pos->z)) ||
        fn_801F15BC(self, layer, Vec3f_set(&lowerRight, 7.0f + pos->x, 7.0f + pos->y, pos->z))) {
        result = TRUE;
    }
    return result;
}
