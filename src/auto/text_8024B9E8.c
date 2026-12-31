/* Functions from 0x8024B9E8 to 0x8024BAEC, found by decomp-toolkit. */
#include "common.h"

#define HISTORY_COUNT 49

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkTarget_8024B9E8 {
    /* 0x00 */ u8 pad_0x0[0xB4];
    /* 0xB4 */ u8 unk_0xB4;
} UnkTarget_8024B9E8;

typedef struct UnkStruct_8024B9E8 {
    /* 0x0000 */ u8 pad_0x0[0x8];
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 pad_0x14[0x38 - 0x14];
    /* 0x0038 */ Vec3f posHistory[HISTORY_COUNT];
    /* 0x0284 */ u8 unkHistory_0x284[HISTORY_COUNT];
    /* 0x02B5 */ u8 pad_0x2B5[0xBF0 - 0x2B5];
    /* 0x0BF0 */ UnkTarget_8024B9E8* unk_0xBF0;
    /* 0x0BF4 */ u8 pad_0xBF4[0x1216 - 0xBF4];
    /* 0x1216 */ u8 unk_0x1216;
} UnkStruct_8024B9E8;

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}
