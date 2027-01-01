// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

/* same object as in text_801C0438.c */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x24 - 0x18];
    /* 0x024 */ Vec3f unk_0x24;
    /* 0x030 */ u8 unk_0x030[0x230 - 0x30];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 unk_0x24C; /* frames spent in the state */
    /* 0x250 */ u8 unk_0x250[0x2A8 - 0x250];
    /* 0x2A8 */ s32 unk_0x2A8; /* target player, -1: none */
    /* 0x2AC */ f32 mRadius;
    /* 0x2B0 */ s16 mTurnSpeed;
    /* 0x2B2 */ s16 mAngle;
    /* 0x2B4 */ u8 unk_0x2B4;
    /* 0x2B8 */ Vec2f mTargetPos;
    /* 0x2C0 */ Vec2f mCenter; /* mTargetPos circles around it */
} UnkActor;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern f32 lbl_80539D44[];         /* __float_epsilon */
extern const f32 lbl_8053ED30;     /* 1.0f */
extern const f32 lbl_8053ED34;     /* 0.0f */
extern const f32 lbl_8053ED6C;     /* 32.0f */
extern const f32 lbl_8053ED70;     /* 0.5f */
extern const f32 lbl_8053ED74;     /* 3.0f */
extern const f32 lbl_8053ED78;     /* 0.05f */
extern const f32 lbl_8053ED7C;     /* 0.001f */

BOOL fn_801CD8E4(f32* value, f32 target, f32 ratio, f32 threshold);
f32 fn_801D0DA0(UnkActor* self, s32 player, const Vec3f* pos); /* squared distance to the player */
Vec2f* fn_8023E724(s32 player);                                /* the player's position */

static inline f32 square(f32 x) {
    return x * x;
}

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline f32 lengthSquared(f32 x, f32 y) {
    return x * x + y * y;
}

static inline f32 fastSqrt(f32 x) {
    if (x > lbl_8053ED34) {
        f32 guess = __frsqrte(x);
        x = guess * x;
    }
    return x;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053ED34) {
        return x;
    }
    guess = __frsqrte(x);
    x = lbl_8053ED70 * guess * (lbl_8053ED74 - x * (guess * guess));
    return x;
}

static inline Vec2f Vec2f_add(const Vec2f* a, const Vec2f* b) {
    Vec2f result;

    result.x = a->x;
    result.y = a->y;
    result.x += b->x;
    result.y += b->y;
    return result;
}

static inline Vec2f Vec2f_sub(const Vec2f* a, const Vec2f* b) {
    Vec2f result;

    result.x = a->x;
    result.y = a->y;
    result.x -= b->x;
    result.y -= b->y;
    return result;
}
