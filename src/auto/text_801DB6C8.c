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

typedef struct Actor {
    /* 0x000 */ u8 unk_0x000[0x16C];
    /* 0x16C */ s32 unk_0x16C;
    /* 0x170 */ u8 unk_0x170[0x1AC - 0x170];
    /* 0x1AC */ Vec3f unk_0x1AC[4]; /* player positions (inferred) */
    /* 0x1DC */ u8 unk_0x1DC[0x230 - 0x1DC];
    /* 0x230 */ u32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x2A8 - 0x234];
    /* 0x2A8 */ s32 unk_0x2A8; /* player followed, -1 if none */
    /* 0x2AC */ u8 unk_0x2AC[0x2B4 - 0x2AC];
    /* 0x2B4 */ Vec2f unk_0x2B4; /* offset added to the target */
    /* 0x2BC */ Vec2f unk_0x2BC; /* center of the circle the actor moves on */
    /* 0x2C4 */ Vec2f unk_0x2C4; /* target without a player */
    /* 0x2CC */ Vec2f unk_0x2CC; /* offset of 0x2C4 */
    /* 0x2D4 */ f32 unk_0x2D4;   /* radius */
    /* 0x2D8 */ f32 unk_0x2D8;
    /* 0x2DC */ s16 unk_0x2DC; /* angle */
    /* 0x2DE */ s16 unk_0x2DE; /* angle speed */
    /* 0x2E0 */ f32 unk_0x2E0; /* speed of the center */
} Actor;

extern f32 lbl_80539D44[];     // __float_epsilon
extern const f32 lbl_8053F2E4; /* 0.0f */
extern const f32 lbl_8053F2EC; /* 0.5f */
extern const f32 lbl_8053F2FC; /* 32.0f */
extern const f32 lbl_8053F300; /* -1.0f */
extern const f32 lbl_8053F304; /* 3.0f */

s32* fn_801DAC6C(void);
u8 fn_801DACAC(s32* idPtr, Vec3f* pos); /* position of the actor with this id */

static inline void Vec2f_set(Vec2f* v, f32 x, f32 y) {
    v->x = x;
    v->y = y;
}

static inline f32 lengthSquared(f32 x, f32 y) {
    return x * x + y * y;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053F2E4) {
        return x;
    }
    guess = __frsqrte(x);
    x = lbl_8053F2EC * guess * (lbl_8053F304 - x * (guess * guess));
    return x;
}

static inline f32 sqrtf(f32 x) {
    f32 guess;

    if (x <= lbl_8053F2E4) {
        return x;
    }
    guess = __frsqrte(x);
    return x * (lbl_8053F2EC * guess * (lbl_8053F304 - x * (guess * guess)));
}

void fn_801DB6C8(Actor* self) {
    Vec2f target;
    Vec2f delta;

    if (self->unk_0x16C == -1) {
        Vec3f pos;

        if (fn_801DACAC(fn_801DAC6C(), &pos)) {
            self->unk_0x2C4.x = pos.x;
            self->unk_0x2C4.y = pos.y;
            self->unk_0x2C4.x += self->unk_0x2CC.x;
            self->unk_0x2C4.y += self->unk_0x2CC.y;
        }
    }
    if (self->unk_0x2A8 == -1) {
        target.x = self->unk_0x2C4.x;
        target.y = self->unk_0x2C4.y;
        target.x += self->unk_0x2B4.x;
        target.y += self->unk_0x2B4.y;
    } else {
        const Vec3f* pos = &self->unk_0x1AC[self->unk_0x2A8];
        Vec2f playerPos;
        Vec2f direction;

        playerPos.x = pos->x;
        playerPos.y = pos->y;
        Vec2f_set(&direction, self->unk_0x2BC.x - playerPos.x, self->unk_0x2BC.y - playerPos.y);
        if (direction.x * direction.x + direction.y * direction.y <= lbl_8053F2FC * lbl_80539D44[0]) {
            direction.x = lbl_8053F2E4;
            direction.y = lbl_8053F300;
        } else {
            f32 scale = lengthSquared(direction.x, direction.y);

            if (!(scale <= lbl_8053F2FC * lbl_80539D44[0])) {
                scale = invSqrt(scale);
                direction.x *= scale;
                direction.y *= scale;
            }
        }
        direction.x *= self->unk_0x2D4;
        direction.y *= self->unk_0x2D4;
        target.x = playerPos.x + direction.x;
        target.y = playerPos.y + direction.y;
        target.x += self->unk_0x2B4.x;
        target.y += self->unk_0x2B4.y;
    }
    Vec2f_set(&delta, target.x - self->unk_0x2BC.x, target.y - self->unk_0x2BC.y);
    if (!(delta.x * delta.x + delta.y * delta.y <= lbl_8053F2FC * lbl_80539D44[0])) {
        f32 speed = self->unk_0x2E0;
        f32 distance = sqrtf(lengthSquared(delta.x, delta.y));

        if (distance < speed) {
            speed = distance;
        }
        if (!(delta.x * delta.x + delta.y * delta.y <= lbl_8053F2FC * lbl_80539D44[0])) {
            f32 scale = lengthSquared(delta.x, delta.y);

            scale = invSqrt(scale);
            delta.x *= scale;
            delta.y *= scale;
        }
        delta.x *= speed;
        delta.y *= speed;
        self->unk_0x2BC.x += delta.x;
        self->unk_0x2BC.y += delta.y;
    }
    if (self->unk_0x230 & 0x2000) {
        self->unk_0x2DC -= self->unk_0x2DE;
    } else {
        self->unk_0x2DC += self->unk_0x2DE;
    }
}
