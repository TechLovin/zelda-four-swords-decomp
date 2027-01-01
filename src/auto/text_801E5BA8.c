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

typedef struct UnkPlayerEntry {
    /* 0x00 */ u8 unk_0x00;
    /* 0x01 */ u8 unk_0x01[0x17];
} UnkPlayerEntry; /* size = 0x18 */

typedef struct UnkPushEntry {
    /* 0x00 */ s32 unk_0x00; /* id of the other actor */
    /* 0x04 */ u8 unk_0x04;  /* in use */
    /* 0x05 */ u8 unk_0x05;  /* pushed */
    /* 0x08 */ Vec2f mVelocity;
    /* 0x10 */ f32 unk_0x10;
} UnkPushEntry; /* size = 0x14 */

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x198 - 0x18];
    /* 0x198 */ s32 unk_0x198; /* id */
    /* 0x19C */ u8 unk_0x19C[0x2A8 - 0x19C];
    /* 0x2A8 */ UnkPlayerEntry unk_0x2A8[4];
    /* 0x308 */ UnkPushEntry unk_0x308[16];
} UnkActor;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern f32 lbl_80539D44[];         /* __float_epsilon */
extern const f32 lbl_8053F578;     /* 0.0f */
extern const f32 lbl_8053F580;
extern const f32 lbl_8053F584;
extern const f32 lbl_8053F588;
extern const f32 lbl_8053F58C;
extern const f32 lbl_8053F590;
extern const f32 lbl_8053F594;
extern const f32 lbl_8053F598;

s32 fn_801D0280(UnkActor* self, s32 idx); /* angle to the target */
s32 fn_801D05F8(UnkActor* self, Vec3f* pos, f32 range);

static inline f32 lengthSquared(f32 x, f32 y) {
    return x * x + y * y;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053F578) {
        return x;
    }
    guess = __frsqrte(x);
    x = lbl_8053F584 * guess * (lbl_8053F588 - x * (guess * guess));
    return x;
}

static inline void Vec2f_Normalize(Vec2f* v) {
    f32 length = lengthSquared(v->x, v->y);

    if (!(length <= lbl_8053F580 * lbl_80539D44[0])) {
        length = invSqrt(length);
        v->x *= length;
        v->y *= length;
    }
}
