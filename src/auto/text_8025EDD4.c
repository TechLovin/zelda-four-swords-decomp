/* Functions from 0x8025EDD4 to 0x8025EE48, found by decomp-toolkit. */
#include "common.h"

typedef struct {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct {
    /* 0x000 */ u8 pad_0x0[0x300];
    /* 0x300 */ Vec3f unk_0x300;
    /* 0x30C */ u8 pad_0x30C[0xD68 - 0x30C];
    /* 0xD68 */ s32 unk_0xD68;
    /* 0xD6C */ u8 pad_0xD6C[0xD78 - 0xD6C];
    /* 0xD78 */ Vec3f unk_0xD78;
} UnkStruct_8025EDD4;

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

void fn_8025EE0C(UnkStruct_8025EDD4* __restrict self, s32 arg1, const Vec3f* __restrict pos) {
    if (self->unk_0xD68 == arg1) {
        self->unk_0x300.x = pos->x;
        self->unk_0x300.y = pos->y;
        self->unk_0x300.z = pos->z;
    }
}

BOOL fn_8025EE34(UnkStruct_8025EDD4* self, s32 arg1) {
    return self->unk_0xD68 == arg1;
}
