/* Functions from 0x8017EC38 to 0x8017ED1C, found by decomp-toolkit. */
#include "common.h"
typedef struct {
    f32 x;
    f32 y;
} Vec2f;

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect;

typedef struct UnkStruct_8053AB10_20 {
    /* 0x000 */ u8 pad_0x000[0x216];
    /* 0x216 */ u8 unk_0x216;
} UnkStruct_8053AB10_20;

typedef struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 pad_0x000[0x178];
    /* 0x178 */ u8 unk_0x178;
    /* 0x179 */ u8 unk_0x179;
    /* 0x17A */ u8 pad_0x17A[0x5A];
    /* 0x1D4 */ f32 unk_0x1D4;
    /* 0x1D8 */ f32 unk_0x1D8;
    /* 0x1DC */ u8 pad_0x1DC[0x664];
    /* 0x840 */ u8 unk_0x840;
    /* 0x844 */ Vec2f unk_0x844;
    /* 0x84C */ Vec2f unk_0x84C;
    /* 0x854 */ f32 unk_0x854;
} UnkStruct_8053AB10_24;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 pad_0x00[0x20];
    /* 0x20 */ UnkStruct_8053AB10_20* unk_0x20;
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
} UnkStruct_8053AB10;

typedef struct UnkColor_8017ECF4 {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} UnkColor_8017ECF4;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053DDC8; /* -1.0f */

static inline u8 startCameraMove(UnkStruct_8053AB10_24* __restrict camera, const Vec2f* __restrict pos, f32 arg2) {
    u8 result = FALSE;

    if (camera->unk_0x840 == 0) {
        camera->unk_0x840 = result = TRUE;
        camera->unk_0x844.x = camera->unk_0x84C.x = pos->x;
        camera->unk_0x844.y = camera->unk_0x84C.y = pos->y;
        camera->unk_0x854 = arg2;
        camera->unk_0x1D8 = camera->unk_0x1D4 = lbl_8053DDC8;
    }
    return result;
}

void fn_8017EC38(UnkRect* __restrict dst, const UnkRect* __restrict src) {
    *dst = *src;
}

BOOL fn_8017EC70(const Vec2f* pos, f32 arg1) {
    UnkStruct_8053AB10_24* camera = lbl_8053AB10->unk_0x24;
    u8 result = FALSE;

    if (camera->unk_0x840 == 0) {
        f32 y;
        f32 x;

        x = pos->x;
        y = pos->y;
        camera->unk_0x840 = result = TRUE;
        camera->unk_0x844.x = camera->unk_0x84C.x = x;
        camera->unk_0x844.y = camera->unk_0x84C.y = y;
        camera->unk_0x854 = arg1;
        camera->unk_0x1D8 = camera->unk_0x1D4 = lbl_8053DDC8;
    }
    return result;
}

BOOL fn_8017ECC0(void) {
    UnkStruct_8053AB10_24* camera = lbl_8053AB10->unk_0x24;
    u8 result = FALSE;

    if (camera->unk_0x179 == 0) {
        camera->unk_0x178 = result = TRUE;
    }
    return result;
}

void fn_8017ECE8(Vec2f* vec, f32 x, f32 y) {
    vec->x = x;
    vec->y = y;
}

void fn_8017ECF4(UnkColor_8017ECF4* color, u8 r, u8 g, u8 b, u8 a) {
    color->r = r;
    color->g = g;
    color->b = b;
    color->a = a;
}

void fn_8017ED08(void) {
    lbl_8053AB10->unk_0x20->unk_0x216 = 1;
}

