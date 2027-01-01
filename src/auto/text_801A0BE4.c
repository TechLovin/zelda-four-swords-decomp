// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry; // size 0x8

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x11C - 0x48];
    /* 0x11C */ u8 unk_0x11C; /* cleared to remove the actor */
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mTimers[10];
    /* 0x25C */ u8 unk_0x25C[0x27C - 0x25C];
    /* 0x27C */ s32 unk_0x27C[4]; /* per player, < 0 if unused */
    /* 0x28C */ u8 unk_0x28C[0x2AC - 0x28C];
    /* 0x2AC */ s32 unk_0x2AC[4]; /* per player, set when a part reaches the player */
    /* 0x2BC */ u8 unk_0x2BC[0x320 - 0x2BC];
    /* 0x320 */ s32 mParentId;
    /* 0x324 */ u8 unk_0x324[0x340 - 0x324];
    /* 0x340 */ f32 mScale;
} UnkActor;

typedef struct UnkStruct_8053AB10 {
    u8 unk_0x00[0x24];
    void* unk_0x24;
} UnkStruct_8053AB10;

#define FP_NAN 1
#define FP_INFINITE 2
#define FP_ZERO 3
#define FP_NORMAL 4
#define FP_SUBNORMAL 5

extern SinCosEntry lbl_8052EBC0[]; // JMath sin/cos table, 2048 entries
extern f32 lbl_80534C00[];         // atan table
extern f32 lbl_80539D38[];         // __float_nan
extern UnkStruct_8053AB10* lbl_8053AB10;

f32 fn_80093340(const f32* table, f32 y, f32 x); // atan2, in radians
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
void* fn_801F666C(void* manager, s32 id);
void fn_801F71A4(f32* value, f32 target, f32 scale, f32 maxStep);
void* fn_801F856C(void);         // actor manager
Vec3f* fn_8023E724(s32 player); // the player's position
u8 fn_8030C210(void* self, Vec3f* pos);

static inline int fpclassifyf(f32 x) {
    switch (*(s32*)&x & 0x7F800000) {
    case 0x7F800000:
        if (*(s32*)&x & 0x007FFFFF) {
            return FP_NAN;
        } else {
            return FP_INFINITE;
        }
        break;
    case 0:
        if (*(s32*)&x & 0x007FFFFF) {
            return FP_SUBNORMAL;
        } else {
            return FP_ZERO;
        }
        break;
    }
    return FP_NORMAL;
}

static inline f32 sqrtf(f32 x) {
    if (x > 0.0f) {
        f64 guess = __frsqrte(x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        return x * guess;
    } else if (x < 0.0) {
        return lbl_80539D38[0];
    } else if (fpclassifyf(x) == FP_NAN) {
        return lbl_80539D38[0];
    }
    return x;
}

static inline f32 getLength(f32 x, f32 y) {
    return sqrtf(x * x + y * y);
}

static inline s16 atan2s(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * (32768.0f / 3.1415927f);
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

/* Starts the fall that ends with the actor's removal. */
static inline void UnkActor_drop(UnkActor* self) {
    self->mTimers[2] = 50;
    self->mVelocity.x = 0.0f;
    self->mVelocity.y = 5.0f;
    self->mVelocity.z = 3.0f;
    fn_801F0E34(self, 0x3004D, 0);
    self->mState = 19;
}
