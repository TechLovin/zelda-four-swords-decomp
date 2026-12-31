/* Functions from 0x801F349C to 0x801F34DC, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_801F349C {
    /* 0x000 */ u8 unk_0x000[0x30];
    /* 0x030 */ Vec3f unk_0x030;
    /* 0x03C */ u8 unk_0x03C[0x138];
    /* 0x174 */ s32 unk_0x174;
    /* 0x178 */ s32 unk_0x178;
    /* 0x17C */ u8 unk_0x17C;
} UnkStruct_801F349C;

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}
