/* Functions from 0x803291D4 to 0x80329244, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkBox {
    /* 0x0 */ f32 unk_0x0;
    /* 0x4 */ f32 unk_0x4;
    /* 0x8 */ f32 unk_0x8;
    /* 0xC */ f32 unk_0xC;
} UnkBox; // size 0x10

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x48];
    /* 0x060 */ UnkBox unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x10];
    /* 0x080 */ UnkBox unk_0x080;
    /* 0x090 */ u8 unk_0x090[0x78];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x8];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x118];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u8 unk_0x238;
    /* 0x239 */ u8 unk_0x239;
    /* 0x23A */ u8 unk_0x23A;
    /* 0x23B */ u8 unk_0x23B;
    /* 0x23C */ Vec3f unk_0x23C;
} UnkActor;

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void UnkBox_set(UnkBox* box, f32 a, f32 b, f32 c, f32 d) {
    box->unk_0x0 = a;
    box->unk_0x4 = b;
    box->unk_0x8 = c;
    box->unk_0xC = d;
}
