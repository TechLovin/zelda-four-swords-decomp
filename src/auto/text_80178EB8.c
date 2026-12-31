/* Functions from 0x80178EB8 to 0x80178F2C, found by decomp-toolkit. */
#include "common.h"
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ Vec3f unk_0xA4;
} UnkStruct_80178EB8;

typedef struct {
    /* 0x00 */ u8 unk_0x00[0x18];
    /* 0x18 */ Vec3f unk_0x18;
} UnkStruct_80178EE4;

void fn_80178EB8(UnkStruct_80178EB8* __restrict self, const Vec3f* __restrict src) {
    self->unk_0xA4.x = src->x;
    self->unk_0xA4.y = src->y;
    self->unk_0xA4.z = src->z;
}

void fn_80178ED4(Vec3s* vec, s16 x, s16 y, s16 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

void fn_80178EE4(UnkStruct_80178EE4* __restrict self, const Vec3f* __restrict src) {
    self->unk_0x18.x = src->x;
    self->unk_0x18.y = src->y;
    self->unk_0x18.z = src->z;
}

void fn_80178F00(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

void fn_80178F10(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

