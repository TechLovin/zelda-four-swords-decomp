// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

/* types and ring code as in text_800F953C.c */
typedef struct Vec3f {
    Vec3f() {}
    Vec3f(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    Vec3f(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(const __vec2x32float__*)&other.x;
        z = other.z;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

/* the actor this one circles around */
typedef struct UnkOwner_800F953C {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x2A8 - 0x18];
    /* 0x2A8 */ f32 mRadius;
    /* 0x2AC */ u8 mCount; /* children placed so far */
    /* 0x2AD */ u8 unk_0x2AD;
    /* 0x2AE */ u16 mAngle;
} UnkOwner_800F953C;

typedef struct UnkActor_800F953C {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0xA0 - 0x48];
    /* 0x0A0 */ s32 unk_0x0A0; /* id of another actor, -1: none */
    /* 0x0A4 */ u8 unk_0x0A4[0xB0 - 0xA4];
    /* 0x0B0 */ s32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x1A0 - 0xB4];
    /* 0x1A0 */ u32 mType;
    /* 0x1A4 */ u8 unk_0x1A4[0x234 - 0x1A4];
    /* 0x234 */ s32 mState;
    /* 0x238 */ u8 unk_0x238[0x240 - 0x238];
    /* 0x240 */ UnkOwner_800F953C* mOwner;
    /* 0x244 */ u16 mBounceAngle;
    /* 0x246 */ u8 unk_0x246[0x249 - 0x246];
    /* 0x249 */ u8 unk_0x249;
    /* 0x24A */ u8 unk_0x24A[0x24E - 0x24A];
    /* 0x24E */ u16 mTimer;
} UnkActor_800F953C;

extern f32 lbl_8049C634[];         /* radius of each ring */
extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern f32 lbl_80539D44[];         /* __float_epsilon */
extern const f32 lbl_8053BFA0;     /* 3.0f */
extern const f32 lbl_8053BFAC;     /* 0.0f */
extern const f32 lbl_8053BFB0;     /* 0.5f */
extern const f32 lbl_8053BFC8;     /* 0.8f */
extern const f32 lbl_8053BFE8;     /* 1.5f */
extern const f32 lbl_8053BFFC;     /* 10.0f */
extern const f32 lbl_8053C014;     /* 32.0f */
extern const f32 lbl_8053C01C;     /* 40.0f */
extern const f32 lbl_8053C020;     /* 25.0f */

extern "C" {
f32 fn_80047090(const Vec3f* v); /* PSVECMag */
void fn_801F0E34(UnkActor_800F953C* actor, u32 soundId, s32 arg2);
u8 fn_801F305C(UnkActor_800F953C* self);
s32 fn_801F3D94(UnkActor_800F953C* self, s32 arg1);
UnkActor_800F953C* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); /* actor manager */
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z = self->z + other->z;
}

static inline void Vec3f_sub(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x - *(const __vec2x32float__*)&other->x;
    self->z = self->z - other->z;
}

static inline void Vec3f_scale(Vec3f* self, f32 factor) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x * factor;
    self->z = self->z * factor;
}

static inline f32 Vec3f_squared(const Vec3f* self) {
    return self->x * self->x + self->y * self->y + self->z * self->z;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053BFAC) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_8053BFB0 * guess * (lbl_8053BFA0 - x * (guess * guess));
}

static inline void Vec3f_normalize(Vec3f* self) {
    f32 lengthSq = Vec3f_squared(self);

    if (!(lengthSq <= lbl_8053C014 * lbl_80539D44[0])) {
        Vec3f_scale(self, invSqrt(lengthSq));
    }
}

static inline f32 JMASSin(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 JMASCos(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

/* place of the next child on the rings around the owner */
static inline Vec3f getRingPos(UnkOwner_800F953C* owner) {
    u8 count = owner->mCount;
    s32 ring;
    s32 step;

    if (count < 8) {
        ring = 0;
        step = 0x2000;
    } else if (count < 16) {
        ring = 1;
        step = 0x2000;
    } else if (count < 21) {
        ring = 2;
        step = 0x3332;
    } else if (count < 24) {
        ring = 3;
        step = 0x5554;
    } else if (count < 26) {
        ring = 4;
        step = 0x8000;
    } else {
        ring = 5;
        step = 0x2000;
    }
    s32 offset = ring * 0x1000;
    offset = count * step + offset;
    u16 angle = owner->mAngle + offset;
    f32 scale = owner->mRadius;
    f32 radius = lbl_8049C634[ring];
    f32 x = scale * (radius * JMASSin(angle)) + owner->mPos.x;
    f32 y = scale * (radius * JMASCos(angle)) + owner->mPos.y;
    f32 z = (f32)(ring * 13) + (lbl_8053BFFC + owner->mPos.z);
    Vec3f pos(x, y, z);
    owner->mCount++;
    return pos;
}

extern "C" void fn_800F9170(UnkActor_800F953C* self) {
    Vec3f diff;
    s32 id;

    self->unk_0x249 = 1;
    getRingPos(self->mOwner); /* only counts this child, the position is not used */

    id = self->unk_0x0A0;
    if (id != -1) {
        UnkActor_800F953C* other = fn_801F666C(fn_801F856C(), id);

        if (other != NULL && other->mType == 'BOME') {
            self->mBounceAngle = 0x4000;
            self->mTimer = 0;
            return;
        }
    }

    if (fn_801F3D94(self, 1) == 0) {
        if (fn_801F305C(self)) {
            return;
        }

        self->unk_0x0B0 = 0x80002;
        self->mTimer++;

        Vec3f_copy(&diff, &self->mOwner->mPos);
        Vec3f_sub(&diff, &self->mPos);
        if (fn_80047090(&diff) < lbl_8053C01C && self->mTimer > 80) {
            self->mState = 1;
        }

        Vec3f_normalize(&diff);
        Vec3f_scale(&diff, lbl_8053BFC8);
        diff.z = lbl_8053BFAC;
        if (self->mPos.z < lbl_8053BFFC || self->mTimer < 80) {
            diff.x = diff.y = diff.z = lbl_8053BFAC;
        }
        self->mVelocity.x = diff.x;
        self->mVelocity.y = diff.y;
        self->mVelocity.z = diff.z;
        Vec3f_add(&self->mPos, &self->mVelocity);

        self->mBounceAngle += 0x480;
        self->mPos.z = lbl_8053C020 * __fabsf(JMASSin(self->mBounceAngle));
        if (self->mPos.z <= lbl_8053BFE8) {
            fn_801F0E34(self, 0x50083, 0);
        }
    }
}
