// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    f32 x;
    f32 y;
} Vec2f;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct SinCosEntry {
    f32 sin;
    f32 cos;
} SinCosEntry;

typedef struct UnkActor_801BFD08 {
    /* 0x000 */ u8 unk_0x000[0x14];
    /* 0x014 */ f32 unk_0x14;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x248 - 0x48];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 unk_0x24C; /* frames spent in the state */
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ f32 mSpeed;
    /* 0x258 */ u8 unk_0x258[0x2B2 - 0x258];
    /* 0x2B2 */ s16 mAngle;
    /* 0x2B4 */ u8 unk_0x2B4;
    /* 0x2B8 */ Vec2f mTargetPos;
    /* 0x2C0 */ f32 unk_0x2C0;
    /* 0x2C4 */ f32 unk_0x2C4;
    /* 0x2C8 */ Vec2f unk_0x2C8; /* extra velocity, fades out in state 5 */
} UnkActor_801BFD08;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern f32 lbl_80539D40[];         /* __float_max */
extern f32 lbl_80539D44[];         /* __float_epsilon */
extern const f32 lbl_8053ED30;     /* 1.0f */
extern const f32 lbl_8053ED34;     /* 0.0f */
extern const f32 lbl_8053ED40;
extern const f32 lbl_8053ED44;
extern const f32 lbl_8053ED48;

void fn_801D01A0(UnkActor_801BFD08* self, const Vec2f* target, Vec2f* out, f32 maxSpeed);

static inline f32 getSin(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 getCos(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline void addClampMax(f32* value, f32 step, f32 max) {
    *value += step;
    if (*value > max) {
        *value = max;
    }
}

static inline void subClampMin(f32* value, f32 step, f32 min) {
    *value -= step;
    if (*value < min) {
        *value = min;
    }
}

/* moves value towards target so that it gets there in the given number of frames */
static inline void approach(f32* value, f32 target, f32 frames) {
    if (frames < lbl_80539D44[0]) {
        *value = target;
    } else {
        *value += lbl_8053ED30 / frames * (target - *value);
    }
}

void fn_801BFD08(UnkActor_801BFD08* self) {
    Vec2f velocity;
    f32 frames;

    self->mVelocity.x = lbl_8053ED34;
    self->mVelocity.y = lbl_8053ED34;
    self->mVelocity.z = lbl_8053ED34;
    Vec2f_set(&velocity, lbl_8053ED34, lbl_8053ED34);
    switch (self->mState) {
    case 2:
    case 5:
        fn_801D01A0(self, &self->mTargetPos, &velocity, lbl_80539D40[0]);
        self->mVelocity.x = velocity.x;
        self->mVelocity.y = velocity.y;
        if (self->mState == 5) {
            frames = 20 - self->unk_0x24C;
            approach(&self->unk_0x2C8.x, lbl_8053ED34, frames);
            approach(&self->unk_0x2C8.y, lbl_8053ED34, frames);
            self->mVelocity.x += self->unk_0x2C8.x;
            self->mVelocity.y += self->unk_0x2C8.y;
        }
        break;
    case 4:
        Vec2f_set(&velocity, getSin(self->mAngle), getCos(self->mAngle));
        self->mVelocity.x = self->mSpeed * velocity.x;
        self->mVelocity.y = self->mSpeed * velocity.y;
        break;
    }
    switch (self->mState) {
    case 1:
        self->unk_0x14 += lbl_8053ED40;
        if (self->unk_0x14 > lbl_8053ED44) {
            self->unk_0x14 = lbl_8053ED44;
        }
        break;
    case 6:
        self->unk_0x14 -= lbl_8053ED48;
        if (self->unk_0x14 < lbl_8053ED30) {
            self->unk_0x14 = lbl_8053ED30;
        }
        break;
    }
}
