// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct Rect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} Rect;

typedef struct UnkStruct_80214900 UnkStruct_80214900;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ Vec3f mPrevPos;
    /* 0x024 */ u8 unk_0x024[0x60 - 0x24];
    /* 0x060 */ Rect unk_0x60;
    /* 0x070 */ Rect unk_0x70;
    /* 0x080 */ Rect unk_0x80;
    /* 0x090 */ u8 unk_0x090[0x230 - 0x90];
    /* 0x230 */ u32 flags;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248; // state
    /* 0x24C */ u8 unk_0x24C[0x4EC - 0x24C];
    /* 0x4EC */ u8 unk_0x4EC[0x52C - 0x4EC]; // UnkStruct_80214900
    /* 0x52C */ Rect unk_0x52C;
    /* 0x53C */ u8 unk_0x53C[0x55C - 0x53C];
    /* 0x55C */ u8 unk_0x55C;
    /* 0x55D */ u8 unk_0x55D;
    /* 0x55E */ u8 unk_0x55E[0x560 - 0x55E];
    /* 0x560 */ s32 unk_0x560; // direction, 4 if none
    /* 0x564 */ u8 unk_0x564[0x57C - 0x564];
    /* 0x57C */ s32 unk_0x57C; // layer of unk_0x580
    /* 0x580 */ Vec3f unk_0x580;
    /* 0x58C */ u8 unk_0x58C[0x598 - 0x58C];
    /* 0x598 */ u8 unk_0x598;
    /* 0x599 */ u8 unk_0x599[0x59B - 0x599];
    /* 0x59B */ u8 unk_0x59B;
} UnkActor;

extern const f32 lbl_8053EE14; /* 8.0f */
extern const f32 lbl_8053EE20; /* -8.0f */
extern const f32 lbl_8053EE28; /* 1.0f */
extern const f32 lbl_8053EE50; /* -1.0f */

s32 fn_801CD664(s32 max); /* random integer in [0, max) */
void fn_80214900(UnkStruct_80214900* self);

static inline void Rect_set(Rect* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

static inline void Rect_copy(Rect* self, const Rect* other) {
    self->left = other->left;
    self->top = other->top;
    self->right = other->right;
    self->bottom = other->bottom;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}
