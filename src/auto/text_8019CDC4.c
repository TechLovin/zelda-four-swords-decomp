/* Functions from 0x8019CDC4 to 0x8019CF08, found by decomp-toolkit. */
#include "common.h"
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;


void fn_8019CEAC(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0xB0) = arg1;
}

s32 fn_8019CEB4(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0xB0);
}

void fn_8019CEBC(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x28C) = arg1;
}

void fn_8019CEC4(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x2F8) = arg1;
}

void fn_8019CECC(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

