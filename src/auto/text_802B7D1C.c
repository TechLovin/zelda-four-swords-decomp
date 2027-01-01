// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

struct Vec2f {
    Vec2f() {}
    Vec2f(const Vec2f& other) {
        x = other.x;
        y = other.y;
    }
    Vec2f(const Vec3f& other) {
        x = other.x;
        y = other.y;
    }
    Vec2f& operator=(const Vec2f& other) {
        x = other.x;
        y = other.y;
        return *this;
    }
    Vec2f& operator-=(const Vec3f& other) {
        x -= other.x;
        y -= other.y;
        return *this;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
};

/* the difference on the ground */
static inline Vec2f operator-(const Vec3f& a, const Vec3f& b) {
    return Vec2f(a) -= b;
}

/* same actor as in text_802B8C44.c */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x114 - 0x48];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x11C - 0x118];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 mState;
    /* 0x234 */ Vec3f unk_0x234; /* copy of mPos */
    /* 0x240 */ u8 unk_0x240[0x244 - 0x240];
    /* 0x244 */ s32 mTimer;
    /* 0x248 */ u8 unk_0x248[0x250 - 0x248];
    /* 0x250 */ s32 unk_0x250; /* which way it faces: 1, 2 or 4 */
    /* 0x254 */ Vec2f mTargetVelocity;
    /* 0x25C */ u8 unk_0x25C[0x260 - 0x25C];
    /* 0x260 */ f32 mAcceleration[2];
    /* 0x268 */ f32 mSpeed[2];
    /* 0x270 */ u8 unk_0x270[0x280 - 0x270];
    /* 0x280 */ s32 unk_0x280;
    /* 0x284 */ Vec2f mDirection;
    /* 0x28C */ u8 unk_0x28C[0x298 - 0x28C];
    /* 0x298 */ s32 mPlayer; /* the player it follows */
} UnkActor;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

extern "C" {
extern s32 lbl_804A8858[5]; /* player mask >> 1 to player index */
extern f32 lbl_80539D44[];  // __float_epsilon
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80540AB8; /* 32.0f */
extern const f32 lbl_80540ABC;
extern const f32 lbl_80540AC0;
extern const f32 lbl_80540AC4;
extern const f32 lbl_80540AC8; /* 0.3f */
extern const f32 lbl_80540ACC; /* 1.0f */
extern const f32 lbl_80540AD0;

void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
u8 fn_801F2B7C(UnkActor* self, s32 arg1, s32 arg2, s32 arg3); /* returns a mask of players */
void fn_801F71A4(f32* value, f32 target, f32 scale, f32 maxStep);
u8 fn_80236B50(s32 player);
s32 fn_80237774(s32 player);
s32 fn_8023DE58(s32 player);    /* the player's layer */
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8023F264(s32 player);

void fn_802B7D1C(UnkActor* self, s32 index, s32 state);
}

static inline f32 absf(f32 x) {
    return (f32)__fabs(x);
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_80540ABC) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_80540AC0 * guess * (lbl_80540AC4 - x * (guess * guess));
}

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline void Vec2f_scale(Vec2f* self, f32 scale) {
    self->x *= scale;
    self->y *= scale;
}

static inline void Vec2f_normalize(Vec2f* self) {
    if (!(self->x * self->x + self->y * self->y <= lbl_80540AB8 * lbl_80539D44[0])) {
        Vec2f_scale(self, invSqrt(self->x * self->x + self->y * self->y));
    }
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    f32 z = src->z;
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;

    dst->z = z;
    *(__vec2x32float__*)&dst->x = xy;
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

/* leaves the player one health point */
static inline s32 getNonLethalDamage(s32 player) {
    s32 health = fn_80237774(player);

    if (health > 1) {
        return health - 1;
    }
    return 0;
}

static inline s32 UnkActor_getLayer(const UnkActor* self) {
    return self->mLayer;
}

void fn_802B7D1C(UnkActor* self, s32 index, s32 state) {
    Vec3f playerPos;
    s32 damage;
    s32 damageType;
    s32 mask;

    Vec3f_copy(&playerPos, fn_8023E724(self->mPlayer));
    if ((s32)absf(self->mPos.x - playerPos.x) < 40) {
        self->unk_0x250 = 1;
    } else if (self->mPos.x < playerPos.x) {
        self->unk_0x250 = 2;
    } else {
        self->unk_0x250 = 4;
    }
    fn_801F0E34(self, 0x40040, 0);

    if (fn_8023DE58(self->mPlayer) == UnkActor_getLayer(self)) {
        self->mDirection = *fn_8023E724(self->mPlayer) - self->mPos;
        Vec2f_normalize(&self->mDirection);
        self->mTargetVelocity.x = self->mDirection.x * self->mSpeed[index];
        self->mTargetVelocity.y = self->mDirection.y * self->mSpeed[index];
        fn_801F71A4(&self->mVelocity.x, self->mTargetVelocity.x, lbl_80540AC8, self->mAcceleration[index]);
        fn_801F71A4(&self->mVelocity.y, self->mTargetVelocity.y, lbl_80540AC8, self->mAcceleration[index]);
        fn_801F71A4(&self->mAcceleration[index], lbl_80540ACC, lbl_80540AD0, lbl_80540AD0);
        Vec3f_add(&self->mPos, &self->mVelocity);

        damage = self->unk_0x114;
        damageType = 18;
        if (lbl_8053AAF8->unk_0x7F == 0) {
            s32 health = fn_80237774(self->mPlayer);

            /* leaves the player one health point */
            if (health > 1) {
                damage = health - 1;
                damageType = 4;
            } else {
                damage = 0;
                damageType = 4;
            }
        }

        if (fn_8023F264(self->mPlayer) == 1 && !fn_80236B50(self->mPlayer)) {
            mask = fn_801F2B7C(self, damage, -1, damageType);
            if (mask) {
                fn_801F0E34(self, 0x40041, 0);
                self->mTimer = 140;
                Vec3f_copy(&self->unk_0x234, &self->mPos);
                if (self->mPlayer == lbl_804A8858[mask >> 1]) {
                    self->mState = state;
                    self->unk_0x250 = 0;
                }
                self->unk_0x280 = 100;
                if (lbl_8053AAF8->unk_0x7E == 0) {
                    self->unk_0x11C = 0;
                    fn_801F0E34(self, 0x40041, 0);
                }
            }
        } else {
            self->mTimer = 180;
            self->mState = state;
            self->unk_0x250 = 0;
        }
    } else {
        self->mTimer = 180;
        Vec3f_copy(&self->unk_0x234, &self->mPos);
        self->mState = 3;
        self->unk_0x250 = 0;
    }
}
