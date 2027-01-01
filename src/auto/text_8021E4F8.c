// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec2f {
    Vec2f() {}
    Vec2f(const Vec2f& other) {
        x = other.x;
        y = other.y;
    }

    Vec2f& operator+=(const Vec2f& other) {
        x += other.x;
        y += other.y;
        return *this;
    }
    Vec2f& operator-=(const Vec2f& other) {
        x -= other.x;
        y -= other.y;
        return *this;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
};

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

/* same object as in text_8021DC44.c */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x24];
    /* 0x024 */ Vec3f unk_0x24;
    /* 0x030 */ u8 unk_0x030[0x230 - 0x30];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 mTimer;
    /* 0x250 */ u8 unk_0x250[0x2B4 - 0x250];
    /* 0x2B4 */ s32 mPlayerIndex; /* negative = none */
    /* 0x2B8 */ u8 unk_0x2B8[0x2BC - 0x2B8];
    /* 0x2BC */ f32 mRadius;
    /* 0x2C0 */ Vec2f mTargetPos; /* circles around mCenter */
    /* 0x2C8 */ Vec2f mCenter;
} UnkActor;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern f32 lbl_80539D44[];         /* __float_epsilon */
extern const f32 lbl_8053FD58;     /* 0.0f */
extern const f32 lbl_8053FD5C;     /* 1.0f */
extern const f32 lbl_8053FDA0;     /* 18.0f */
extern const f32 lbl_8053FDA4;     /* 32.0f */
extern const f32 lbl_8053FDA8;     /* 0.5f */
extern const f32 lbl_8053FDAC;     /* 3.0f */
extern const f32 lbl_8053FDB0;     /* 0.3f */
extern const f32 lbl_8053FDB4;     /* 4.0f */
extern const f32 lbl_8053FDB8;     /* 0.001f */
extern const f32 lbl_8053FDBC;     /* 1570.0f */

extern "C" {
bool fn_801CD754(Vec2f* pos, const Vec2f* target, f32 ratio, f32 minStep, f32 maxStep);
BOOL fn_801CD8E4(f32* value, f32 target, f32 ratio, f32 threshold);
Vec2f* fn_8023E724(s32 player); /* the player's position */
}

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline void scale(Vec2f& v, f32 factor) {
    v.x *= factor;
    v.y *= factor;
}

static inline f32 lengthSquared(f32 x, f32 y) {
    return x * x + y * y;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053FD58) {
        return x;
    }
    guess = __frsqrte(x);
    x = lbl_8053FDA8 * guess * (lbl_8053FDAC - x * (guess * guess));
    return x;
}

static inline f32 sqrtf(f32 x) {
    f32 guess;

    if (x <= lbl_8053FD58) {
        return x;
    }
    guess = __frsqrte(x);
    return x * (lbl_8053FDA8 * guess * (lbl_8053FDAC - x * (guess * guess)));
}

/* moves value so that it reaches target in the given number of frames */
static inline void approach(f32* value, f32 target, f32 frames) {
    if (frames < lbl_80539D44[0]) {
        *value = target;
    } else {
        *value += lbl_8053FD5C / frames * (target - *value);
    }
}

static inline u8 isFollowingPlayer(UnkActor* self) {
    u8 result = FALSE;

    if (self->mPlayerIndex >= 0 && (self->mFlags & 0x30000)) {
        result = TRUE;
    }
    return result;
}
