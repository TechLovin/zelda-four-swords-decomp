/* Functions from 0x801583D4 to 0x80158400, found by decomp-toolkit. */
#include "common.h"
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;


void fn_801583D4(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

void fn_801583E4(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

