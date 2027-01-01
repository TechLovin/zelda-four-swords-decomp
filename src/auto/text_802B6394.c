// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;

    Vec2f(const Vec3f& v) {
        x = v.x;
        y = v.y;
    }

    Vec2f(const Vec2f& v) {
        x = v.x;
        y = v.y;
    }

    Vec2f& operator-=(const Vec3f& v) {
        x -= v.x;
        y -= v.y;
        return *this;
    }
}; // size 0x8

struct Box2f {
    /* 0x0 */ f32 minX;
    /* 0x4 */ f32 minY;
    /* 0x8 */ f32 maxX;
    /* 0xC */ f32 maxY;
}; // size 0x10

class UnkActor {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ Box2f mBox; // relative to mPos
    /* 0x070 */ u8 unk_0x070[0x114 - 0x70];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x230 - 0x118];
    /* 0x230 */ s32 mState; // 0: waiting, 1: hopping aside, 2: landed, 3: chasing mPlayer
    /* 0x234 */ Vec3f mTargetVelocity;
    /* 0x240 */ f32 mAcceleration;
    /* 0x244 */ f32 mSpeed;
    /* 0x248 */ s32 mTimer;
    /* 0x24C */ s32 mPlayer;
};

extern "C" {
extern f32 lbl_80539D44[]; // __float_epsilon
extern const f32 lbl_80540A38; // 0.0f
extern const f32 lbl_80540A3C;
extern const f32 lbl_80540A40;
extern const f32 lbl_80540A44;
extern const f32 lbl_80540A48;
extern const f32 lbl_80540A4C;
extern const f32 lbl_80540A50;
extern const f32 lbl_80540A54;
extern const f32 lbl_80540A58; // 32.0f
extern const f32 lbl_80540A5C; // 0.5f
extern const f32 lbl_80540A60; // 3.0f
extern const f32 lbl_80540A64;

u8 fn_801F2618(UnkActor* actor, Vec3f* normal, s32 arg2);
u8 fn_801F2B20(UnkActor* self, s32 arg1);
u8 fn_801F2B7C(UnkActor* self, s32 arg1, s32 arg2, s32 arg3);
u8 fn_801F305C(UnkActor* self);
s32 fn_801F3D94(UnkActor* self, s32 arg1);
void fn_801F71A4(f32* value, f32 target, f32 scale, f32 maxStep);
s32 fn_8023AF14(const Box2f* box, s32 layer, f32 arg2, u8 arg3); /* index of the player in the box, or -1 */
Vec3f* fn_8023E724(s32 player); /* the player's position */
void fn_802B6394(UnkActor* self);
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline void Box2f_move(Box2f* box, f32 x, f32 y) {
    box->minX += x;
    box->minY += y;
    box->maxX += x;
    box->maxY += y;
}

static inline void Box2f_setMoved(Box2f* box, const Box2f* src, f32 x, f32 y) {
    box->minX = src->minX;
    box->minY = src->minY;
    box->maxX = src->maxX;
    box->maxY = src->maxY;
    Box2f_move(box, x, y);
}

static inline void UnkActor_getBox(const UnkActor* self, Box2f* box) {
    box->minX = self->mBox.minX;
    box->minY = self->mBox.minY;
    box->maxX = self->mBox.maxX;
    box->maxY = self->mBox.maxY;
    box->minX += self->mPos.x;
    box->minY += self->mPos.y;
    box->maxX += self->mPos.x;
    box->maxY += self->mPos.y;
}

static inline f32 lengthSquared(f32 x, f32 y) {
    return x * x + y * y;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_80540A38) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_80540A5C * guess * (lbl_80540A60 - x * (guess * guess));
}

static inline void Vec2f_normalize(Vec2f* v) {
    f32 squared = lengthSquared(v->x, v->y);

    if (!(squared <= lbl_80540A58 * lbl_80539D44[0])) {
        f32 scale = invSqrt(squared);

        v->x *= scale;
        v->y *= scale;
    }
}

void fn_802B6394(UnkActor* self) {
    switch (self->mState) {
        case 0: {
            Box2f box;

            Box2f_setMoved(&box, &self->mBox, self->mPos.x, self->mPos.y);
            self->mPlayer = fn_8023AF14(&box, self->mLayer, lbl_80540A38, 0);
            if (self->mPlayer >= 0) {
                Vec3f playerPos;

                self->mTargetVelocity.x = self->mTargetVelocity.y = self->mTargetVelocity.z = lbl_80540A38;
                Vec3f_copy(&playerPos, fn_8023E724(self->mPlayer));
                if (__fabsf(playerPos.x - self->mPos.x) > __fabsf(playerPos.y - self->mPos.y)) {
                    if (playerPos.x < self->mPos.x) {
                        self->mTargetVelocity.x = lbl_80540A40;
                    } else {
                        self->mTargetVelocity.x = lbl_80540A44;
                    }
                } else if (playerPos.y < self->mPos.y) {
                    self->mTargetVelocity.y = lbl_80540A40;
                } else {
                    self->mTargetVelocity.y = lbl_80540A44;
                }
                self->mVelocity.x = self->mVelocity.y = self->mVelocity.z = lbl_80540A38;
                self->mVelocity.z = lbl_80540A48;
                self->mState = 1;
            }
            break;
        }
        case 1:
            fn_801F71A4(&self->mVelocity.x, self->mTargetVelocity.x, lbl_80540A4C, lbl_80540A3C);
            fn_801F71A4(&self->mVelocity.y, self->mTargetVelocity.y, lbl_80540A4C, lbl_80540A3C);
            Vec3f_add(&self->mPos, &self->mVelocity);
            if (self->mPos.z > lbl_80540A38) {
                self->mVelocity.z -= lbl_80540A4C;
            } else if (self->mPos.z <= lbl_80540A38) {
                self->mPos.z = lbl_80540A38;
                self->mTimer = 20;
                self->mState = 2;
            }
            break;
        case 2:
            self->mTimer--;
            if (self->mTimer == 0) {
                self->mState = 3;
                self->mSpeed = lbl_80540A48;
                self->mVelocity.x = self->mVelocity.y = self->mVelocity.z = lbl_80540A38;
                self->mVelocity.z = lbl_80540A40;
                self->mBox.minX = lbl_80540A50;
                self->mBox.minY = lbl_80540A50;
                self->mBox.maxX = lbl_80540A54;
                self->mBox.maxY = lbl_80540A54;
            }
            break;
        case 3: {
            Vec3f prevPos;
            Vec2f direction(*fn_8023E724(self->mPlayer));

            direction -= self->mPos;
            Vec2f_normalize(&direction);
            self->mTargetVelocity.x = direction.x * self->mSpeed;
            self->mTargetVelocity.y = direction.y * self->mSpeed;
            fn_801F71A4(&self->mVelocity.x, self->mTargetVelocity.x, lbl_80540A4C, self->mAcceleration);
            fn_801F71A4(&self->mVelocity.y, self->mTargetVelocity.y, lbl_80540A4C, self->mAcceleration);
            fn_801F71A4(&self->mAcceleration, lbl_80540A3C, lbl_80540A64, lbl_80540A64);
            self->mVelocity.z -= lbl_80540A64;
            Vec3f_add(&self->mPos, &self->mVelocity);
            Vec3f_copy(&prevPos, &self->mPos);
            if (fn_801F3D94(self, 1) != 0 || fn_801F305C(self)) {
                self->unkVirtual_0x24();
            } else if (fn_801F2618(self, 0, 0)) {
                Vec3f_copy(&self->mPos, &prevPos);
                self->unkVirtual_0x24();
            } else if (self->mPos.z < lbl_80540A38) {
                self->unkVirtual_0x24();
            } else if (fn_801F2B7C(self, self->unk_0x114, -1, 4) || fn_801F2B20(self, 0)) {
                self->unkVirtual_0x24();
            }
            break;
        }
    }
}
