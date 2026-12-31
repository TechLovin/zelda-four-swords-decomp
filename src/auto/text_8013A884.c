/* Functions from 0x8013A884 to 0x8013A8B0, found by decomp-toolkit. */
#include "common.h"

typedef struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} GXColor; // size 0x4

typedef struct UnkStruct_8053AB10_2C {
    /* 0x00 */ u8 pad_0x00[0x4];
    /* 0x04 */ GXColor unk_0x04;
} UnkStruct_8053AB10_2C;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 pad_0x00[0x2C];
    /* 0x2C */ UnkStruct_8053AB10_2C* unk_0x2C;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;

#pragma cplusplus on
static inline void GXColor_copy(GXColor* __restrict dst, const GXColor* __restrict src) {
    dst->r = src->r;
    dst->g = src->g;
    dst->b = src->b;
    dst->a = src->a;
}
#pragma cplusplus reset

void fn_8013A884(const GXColor* __restrict color) {
    GXColor* __restrict dst = &lbl_8053AB10->unk_0x2C->unk_0x04;

    dst->r = color->r;
    dst->g = color->g;
    dst->b = color->b;
    dst->a = color->a;
}
