// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x3C];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x248 - 0x48];
    /* 0x248 */ s32 mState; /* set by fn_801B91A8 */
    /* 0x24C */ s32 unk_0x24C; /* frames spent in the state */
    /* 0x250 */ s32 unk_0x250; /* timer */
} UnkActor;

extern s32 lbl_80539D44[]; // __float_epsilon
#define FLT_EPSILON (*(f32*)lbl_80539D44)

extern const f32 lbl_8053EB20; /* 0.0f */
extern const f32 lbl_8053EB24; /* 1.0f */
extern const f32 lbl_8053EB30; /* 32.0f */
extern const f32 lbl_8053EB34; /* 0.5f */
extern const f32 lbl_8053EB38; /* 3.0f */
extern const f32 lbl_8053EB3C;
extern const f32 lbl_8053EB40;
extern const f32 lbl_8053EFB8; /* -0.2f */

void fn_801CE4E8(UnkActor* self);

/* moves value towards target so that it gets there in the given number of frames */
static inline void approach(f32* value, f32 target, s32 frames) {
    if ((f32)frames < FLT_EPSILON) {
        *value = target;
    } else {
        *value += lbl_8053EB24 / (f32)frames * (target - *value);
    }
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline f32 Vec3f_lengthSq(const Vec3f* self) {
    return self->x * self->x + self->y * self->y + self->z * self->z;
}

static inline void Vec3f_scale(Vec3f* self, f32 scale) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x * scale;
    self->z *= scale;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053EB20) {
        return x;
    }
    guess = __frsqrte(x);
    x = lbl_8053EB34 * guess * (lbl_8053EB38 - x * (guess * guess));
    return x;
}

static inline void Vec3f_normalize(Vec3f* self) {
    f32 lengthSq = Vec3f_lengthSq(self);

    if (!(lengthSq <= lbl_8053EB30 * FLT_EPSILON)) {
        Vec3f_scale(self, invSqrt(lengthSq));
    }
}

void fn_801B89DC(UnkActor* self) {
    if (self->mState == 5) {
        s32 frames;

        self->mVelocity.z += lbl_8053EFB8;
        frames = self->unk_0x250 - self->unk_0x24C;
        if (frames > 0 && frames < 30) {
            approach(&self->mVelocity.x, lbl_8053EB20, frames);
            approach(&self->mVelocity.y, lbl_8053EB20, frames);
        } else {
            Vec3f velocity;

            Vec3f_set(&velocity, self->mVelocity.x, self->mVelocity.y, lbl_8053EB20);
            if (Vec3f_lengthSq(&velocity) < lbl_8053EB3C) {
                if (Vec3f_lengthSq(&velocity) <= lbl_8053EB30 * FLT_EPSILON) {
                    self->mVelocity.x = lbl_8053EB20;
                    self->mVelocity.y = lbl_8053EB40;
                } else {
                    Vec3f_normalize(&velocity);
                    Vec3f_scale(&velocity, lbl_8053EB40);
                    self->mVelocity.x = velocity.x;
                    self->mVelocity.y = velocity.y;
                }
            }
        }
    } else {
        fn_801CE4E8(self);
    }
}
