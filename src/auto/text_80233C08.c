/* Functions from 0x80233C08 to 0x80233DA4, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct Rect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} Rect; // size 0x10

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0x43F];
    /* 0x43F */ u8 unk_0x43F;
    /* 0x440 */ u8 unk_0x440[0xCAC - 0x440];
    /* 0xCAC */ u8 unk_0xCAC;
} UnkPlayer;

typedef struct UnkPlayerManager {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ UnkPlayer* unk_0x4[4];
} UnkPlayerManager;

extern UnkPlayerManager* lbl_8053AC90;
extern f32 lbl_80539D44[]; // __float_epsilon
extern const f32 lbl_80540008; /* 0.0f */
extern const f32 lbl_8054000C;
extern const f32 lbl_80540014;
extern const f32 lbl_80540018;

static inline u8 isPlayerActive(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (index < 0) {
        return 0;
    }
    if (index >= 4) {
        return 0;
    }
    if (lbl_8053AC90->unk_0x4[index] == NULL) {
        return 0;
    }
    return lbl_8053AC90->unk_0x4[index]->unk_0xCAC;
}

static inline void setMax(f32* value, f32 other) {
    if (*value <= other) {
        *value = other;
    }
}

static inline void setMin(f32* value, f32 other) {
    if (*value >= other) {
        *value = other;
    }
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_80540008) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_80540014 * guess * (lbl_80540018 - x * (guess * guess));
}

static inline f32 Vec3f_LengthSq(const Vec3f* v) {
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline void Vec3f_Scale(Vec3f* v, f32 scale) {
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

f32 fn_80233C08(Vec3f* v) {
    f32 lengthSq = Vec3f_LengthSq(v);
    f32 invLength;

    if (lengthSq <= lbl_8054000C * lbl_80539D44[0]) {
        return lbl_80540008;
    }
    invLength = invSqrt(lengthSq);
    Vec3f_Scale(v, invLength);
    return invLength * lengthSq;
}

BOOL fn_80233C9C(const Rect* a, const Rect* b) {
    f32 left = a->left;
    f32 top = a->top;
    f32 right = a->right;
    f32 bottom = a->bottom;
    BOOL result;

    if (left <= b->left) {
        left = b->left;
    }
    if (top <= b->top) {
        top = b->top;
    }
    if (right >= b->right) {
        right = b->right;
    }
    if (bottom >= b->bottom) {
        bottom = b->bottom;
    }
    result = FALSE;
    if (right >= left && bottom >= top) {
        result = TRUE;
    }
    return result;
}

u8 fn_80233D20(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (isPlayerActive(index)) {
        return lbl_8053AC90->unk_0x4[index]->unk_0x43F;
    }
    return 0;
}

