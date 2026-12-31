/* Functions from 0x801D6CEC to 0x801D6D08, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef f32 Mtx[3][4];

extern const f32 lbl_8053F150; /* 0.0f */

void fn_801D6CEC(const Mtx mtx, Vec3f* __restrict scale) {
    scale->x = mtx[0][0];
    scale->y = mtx[1][1];
    scale->z = lbl_8053F150;
}
