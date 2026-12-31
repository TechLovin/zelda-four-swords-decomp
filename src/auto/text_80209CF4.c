/* Functions from 0x80209CF4 to 0x80209D54, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec2f {
    f32 x;
    f32 y;
} Vec2f; // size 0x8

typedef struct UnkStruct_80209CF4 {
    /* 0x000 */ u8 unk_0x0[0x230];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x2AC - 0x234];
    /* 0x2AC */ s32 unk_0x2AC;
    /* 0x2B0 */ u8 unk_0x2B0;
    /* 0x2B1 */ u8 unk_0x2B1[0x2C8 - 0x2B1];
    /* 0x2C8 */ Vec2f unk_0x2C8;
} UnkStruct_80209CF4;

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}
