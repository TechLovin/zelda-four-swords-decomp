// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

/* See text_801DB6C8.c */
typedef struct Actor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x16C - 0x18];
    /* 0x16C */ s32 unk_0x16C;
    /* 0x170 */ u8 unk_0x170[0x230 - 0x170];
    /* 0x230 */ u32 unk_0x230; /* flags, 0x2000: the angle decreases */
    /* 0x234 */ u8 unk_0x234[0x2B0 - 0x234];
    /* 0x2B0 */ f32 unk_0x2B0;
    /* 0x2B4 */ Vec2f unk_0x2B4;
    /* 0x2BC */ Vec2f unk_0x2BC; /* center of the circle the actor moves on */
    /* 0x2C4 */ Vec2f unk_0x2C4; /* target without a player */
    /* 0x2CC */ Vec2f unk_0x2CC; /* offset of 0x2C4 */
    /* 0x2D4 */ f32 unk_0x2D4;   /* radius */
    /* 0x2D8 */ f32 unk_0x2D8;
    /* 0x2DC */ s16 unk_0x2DC; /* angle */
    /* 0x2DE */ s16 unk_0x2DE; /* angle speed */
} Actor;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern f32 lbl_80534C00[];         /* atan table */
extern f32 lbl_80539D44[];         // __float_epsilon
extern const f32 lbl_8053F2E4;     /* 0.0f */
extern const f32 lbl_8053F2EC;     /* 0.5f */
extern const f32 lbl_8053F2FC;     /* 32.0f */
extern const f32 lbl_8053F304;     /* 3.0f */
extern const f32 lbl_8053F308;     /* 32768.0f / 3.1415927f */
extern const f32 lbl_8053F30C;     /* 0.1f / (2.0f * 3.1415927f) */
extern const f32 lbl_8053F310;     /* 65536.0f */
extern const f32 lbl_8053F314;     /* 96.0f */
extern const f32 lbl_8053F318;     /* 192.0f */
extern const f32 lbl_8053F31C;     /* 288.0f */

f32 fn_80093340(const f32* table, f32 y, f32 x); /* atan2, in radians */
s32 fn_801CD664(s32 max);                        /* random integer in [0, max) */
s32* fn_801DAC6C(void);
u8 fn_801DACAC(s32* idPtr, Vec3f* pos); /* position of the actor with this id */

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline s32 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_8053F308;
}

static inline f32 Vec2f_lengthSq(const Vec2f* v) {
    f32 xSq = v->x * v->x;
    f32 ySq = v->y * v->y;

    return xSq + ySq;
}

static inline BOOL Vec2f_isZero(const Vec2f* v) {
    return Vec2f_lengthSq(v) <= lbl_8053F2FC * lbl_80539D44[0];
}

static inline f32 lengthSquared(f32 x, f32 y) {
    f32 xSq = x * x;
    f32 ySq = y * y;

    return xSq + ySq;
}

static inline BOOL isZero(f32 x, f32 y) {
    return lengthSquared(x, y) <= lbl_8053F2FC * lbl_80539D44[0];
}

static inline void Vec2f_set(Vec2f* v, f32 x, f32 y) {
    v->x = x;
    v->y = y;
}

static inline void Vec2f_scale(Vec2f* v, f32 scale) {
    v->x *= scale;
    v->y *= scale;
}

static inline void Vec2f_setRotated(Vec2f* dst, f32 x, f32 y, s16 angle) {
    f32 cos = cosShort(angle);
    f32 sin = sinShort(angle);

    dst->x = x * cos - y * sin;
    dst->y = x * sin + y * cos;
}

static inline f32 sqrtf(f32 x) {
    f32 guess;

    if (x <= lbl_8053F2E4) {
        return x;
    }
    guess = __frsqrte(x);
    x *= lbl_8053F2EC * guess * (lbl_8053F304 - x * (guess * guess));
    return x;
}

static inline void Vec2f_rotate(Vec2f* dst, const Vec2f* src, s16 angle) {
    f32 cos = cosShort(angle);
    f32 sin = sinShort(angle);

    dst->x = src->x * cos - src->y * sin;
    dst->y = src->x * sin + src->y * cos;
}

void fn_801DB9CC(Actor* self) {
    Vec2f offset;

    if (fn_801CD664(2) == 0) {
        self->unk_0x230 &= ~0x2000;
    } else {
        self->unk_0x230 |= 0x2000;
    }
    self->unk_0x2D8 = fn_801CD664(31) + 30;
    self->unk_0x2DE = 0;
    self->unk_0x2DC = fn_801CD664(0x10000);
    if (self->unk_0x16C == -1) {
        Vec2f velocity;

        velocity.x = self->unk_0x2B4.x;
        velocity.y = self->unk_0x2B4.y;
        if (Vec2f_isZero(&velocity) == FALSE) {
            Vec2f direction;

            if (velocity.x < lbl_8053F2E4) {
                self->unk_0x230 |= 0x2000;
                Vec2f_rotate(&direction, &velocity, -0x4000);
            } else {
                self->unk_0x230 &= ~0x2000;
                Vec2f_rotate(&direction, &velocity, 0x4000);
            }
            if (fn_801CD664(2) == 0) {
                direction.x = -direction.x;
                direction.y = -direction.y;
                self->unk_0x230 ^= 0x2000;
            }
            self->unk_0x2DC = atan2Angle(direction.x, direction.y);
            self->unk_0x2DE = lbl_8053F30C * (lbl_8053F310 * sqrtf(Vec2f_lengthSq(&self->unk_0x2B4)));
        }
    }
    offset.x = -sinShort(self->unk_0x2DC);
    offset.y = -cosShort(self->unk_0x2DC);
    offset.x *= self->unk_0x2D4;
    offset.y *= self->unk_0x2D4;
    self->unk_0x2BC.x = self->mPos.x;
    self->unk_0x2BC.y = self->mPos.y;
    self->unk_0x2BC.x += offset.x;
    self->unk_0x2BC.y += offset.y;
    self->unk_0x2C4.x = self->unk_0x2BC.x;
    self->unk_0x2C4.y = self->unk_0x2BC.y;
    if (self->unk_0x16C == -1) {
        Vec3f pos;

        if (fn_801DACAC(fn_801DAC6C(), &pos)) {
            self->unk_0x2CC.x = self->unk_0x2C4.x;
            self->unk_0x2CC.y = self->unk_0x2C4.y;
            self->unk_0x2CC.x -= pos.x;
            self->unk_0x2CC.y -= pos.y;
        }
        switch (fn_801CD664(3)) {
        case 0:
            self->unk_0x2B0 = lbl_8053F314;
            break;
        case 1:
            self->unk_0x2B0 = lbl_8053F318;
            break;
        default:
            self->unk_0x2B0 = lbl_8053F31C;
            break;
        }
    } else {
        self->unk_0x2B0 = lbl_8053F2E4;
    }
}
