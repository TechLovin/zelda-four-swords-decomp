/* Functions from 0x80252BAC to 0x80252FC0, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

static inline void Vec3f_Copy(Vec3f *dst, const Vec3f *src) {
    __vec2x32float__ xy = *(const __vec2x32float__ *)&src->x;
    f32 z = src->z;

    dst->z = z;
    *(__vec2x32float__ *)&dst->x = xy;
}

void fn_80252F40(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0xD28) = arg1;
}

s32 fn_80252F48(s32 arg0) {
    return arg0 + 0x11B4;
}

void fn_80252F50(void *arg0, s32 arg1) {
    M2C_FIELD(M2C_FIELD(arg0, void **, 0xBEC), s32 *, 0x29C) = arg1;
}

void fn_80252F5C(void *arg0, s32 arg1) {
    M2C_FIELD(M2C_FIELD(arg0, void **, 0xBEC), s32 *, 0x298) = arg1;
}

s32 fn_80252F68(void *arg0) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0xBEC), s32 *, 0x294);
}

s32 fn_80252F74(void *arg0) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0xBEC), s32 *, 0x290);
}

void fn_80252FBC(void) {

}
