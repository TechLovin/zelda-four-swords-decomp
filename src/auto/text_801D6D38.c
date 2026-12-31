// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    f32 x;
    f32 y;
} Vec2f;

typedef struct UnkTimer {
    /* 0x00 */ f32 unk_0x00;
    /* 0x04 */ u16 unk_0x04;
    /* 0x06 */ u16 unk_0x06;
    /* 0x08 */ s16 unk_0x08;
    /* 0x0C */ f32 unk_0x0C;
    /* 0x10 */ f32 unk_0x10;
} UnkTimer;

typedef struct UnkStruct_801D6D38 {
    /* 0x00 */ UnkTimer unk_0x00;
    /* 0x14 */ UnkTimer unk_0x14;
} UnkStruct_801D6D38;

extern f32 lbl_80539D44[]; // __float_epsilon
extern const f32 lbl_8053F150; /* 0.0f */
extern const f32 lbl_8053F158;
extern const f32 lbl_8053F15C;
extern const f32 lbl_8053F160;
extern const f32 lbl_8053F164;
extern const f32 lbl_8053F168;

void fn_801E4AB0(UnkTimer* timer, u16 arg1, s16 arg2, f32 arg3);

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053F150) {
        return x;
    }
    guess = __frsqrte(x);
    x = lbl_8053F160 * guess * (lbl_8053F164 - x * (guess * guess));
    return x;
}

static inline void Vec2f_Set(Vec2f* v, f32 x, f32 y) {
    v->x = x;
    v->y = y;
}

static inline void Vec2f_Scale(Vec2f* v, f32 scale) {
    v->x *= scale;
    v->y *= scale;
}

static inline f32 Vec2f_LengthSq(const Vec2f* v) {
    return v->x * v->x + v->y * v->y;
}

static inline BOOL Vec2f_IsZero(const Vec2f* v) {
    return Vec2f_LengthSq(v) <= lbl_8053F158 * lbl_80539D44[0];
}

static inline void Vec2f_Normalize(Vec2f* v) {
    f32 lengthSq = Vec2f_LengthSq(v);

    if (lengthSq <= lbl_8053F158 * lbl_80539D44[0]) {
        return;
    }
    Vec2f_Scale(v, invSqrt(lengthSq));
}

void fn_801D6D38(UnkStruct_801D6D38* self, const Vec2f* direction) {
    f32 x = direction->x;
    f32 y = direction->y;
    f32 length = x * x + y * y;

    if (length <= lbl_8053F158 * lbl_80539D44[0]) {
        x = lbl_8053F150;
        y = lbl_8053F15C;
    } else if (!(length <= lbl_8053F158 * lbl_80539D44[0])) {
        length = invSqrt(length);
        x *= length;
        y *= length;
    }
    x *= lbl_8053F168;
    y *= lbl_8053F168;
    fn_801E4AB0(&self->unk_0x00, 60, 0x2000, x);
    fn_801E4AB0(&self->unk_0x14, 60, 0x2000, y);
}
