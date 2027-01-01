// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec3f {
    Vec3f() {}
    Vec3f(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
    }

    Vec3f& operator+=(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(const __vec2x32float__*)&x + *(const __vec2x32float__*)&other.x;
        z += other.z;
        return *this;
    }
    Vec3f& operator-=(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(const __vec2x32float__*)&x - *(const __vec2x32float__*)&other.x;
        z -= other.z;
        return *this;
    }
    Vec3f& operator*=(f32 scale) {
        *(__vec2x32float__*)&x = *(const __vec2x32float__*)&x * scale;
        z *= scale;
        return *this;
    }

    void set(f32 newX, f32 newY, f32 newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }
    f32 squared() const { return x * x + y * y + z * z; }
    void normalize();

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

static inline Vec3f operator-(const Vec3f& a, const Vec3f& b) {
    Vec3f diff(a);

    diff -= b;
    return diff;
}

struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0x8];
    /* 0x008 */ Vec3f mPos;
    /* 0x014 */ u8 unk_0x14[0x344 - 0x14];
    /* 0x344 */ Vec3f mVelocity;
    /* 0x350 */ u8 unk_0x350[0x3E8 - 0x350];
    /* 0x3E8 */ s32 unk_0x3E8; // direction
    /* 0x3EC */ u8 unk_0x3EC[0x3FF - 0x3EC];
    /* 0x3FF */ u8 unk_0x3FF; // frames since fn_80245238 was true, 0 when not counting
    /* 0x400 */ u8 unk_0x400[0x410 - 0x400];
    /* 0x410 */ f32 unk_0x410;
}; // size unknown here

extern "C" {
extern const Vec3f lbl_8046BF38[]; // by direction
extern f32 lbl_80539D44[];         // __float_epsilon
extern const f32 lbl_8054035C;     // 32.0f
extern const f32 lbl_80540360;     // 0.0f
extern const f32 lbl_8054036C;
extern const f32 lbl_8054037C; // 0.5f
extern const f32 lbl_80540380; // 3.0f
extern const f32 lbl_80540388;
extern const f32 lbl_8054038C;
extern const f32 lbl_80540390;
extern const f32 lbl_80540394;
extern const f32 lbl_80540398;

f32 fn_80047090(const Vec3f& vec);   // PSVECMag
u8 fn_80240808(UnkPlayer* player);   // has a leader
s32 fn_80240888(UnkPlayer* player);
bool fn_80244FFC(UnkPlayer* player);
bool fn_80245238(UnkPlayer* player);
u32 fn_80246B10(UnkPlayer* player, u32 mask);
f32 fn_80246F28(UnkPlayer* player); // stick magnitude
s32 fn_802486A0(UnkPlayer* player); // mode of the player's group
s32 fn_80248778(UnkPlayer* player);
void fn_8024F0E8(UnkPlayer* player, s32 sound);
void fn_8027FA08(UnkPlayer* player, Vec3f* pos); // where the player should go
}

static inline f32 invSqrt(f32 x) {
    if (x <= lbl_80540360) {
        return x;
    }
    f32 guess = __frsqrte(x);
    return lbl_8054037C * guess * (lbl_80540380 - x * (guess * guess));
}

inline void Vec3f::normalize() {
    f32 lengthSq = squared();

    if (!(lengthSq <= lbl_8054035C * lbl_80539D44[0])) {
        *this *= invSqrt(lengthSq);
    }
}

static inline void moveForward(UnkPlayer* self, f32 speed) {
    const Vec3f& direction = lbl_8046BF38[self->unk_0x3E8];

    self->mVelocity.set(direction.x, direction.y, direction.z);
    self->mVelocity *= speed;
    self->mPos += self->mVelocity;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80280074(UnkPlayer* self) {
    u8 followLeader = fn_80240808(self);

    if (fn_802486A0(self) == 4) {
        s32 leaderIndex = fn_80248778(self);
        s32 index = fn_80240888(self);

        if (index == leaderIndex) {
            followLeader = false;
        }
    }

    if (followLeader) {
        Vec3f goal;

        fn_8027FA08(self, &goal);
        Vec3f step = goal - self->mPos;
        step.z = 0.0f;
        if (fn_80047090(step) >= 4.5f) {
            step.normalize();
            step *= 4.5f;
            self->mPos += step;
        } else {
            self->mPos.x = goal.x;
            self->mPos.y = goal.y;
            self->mPos.z = goal.z;
        }

        if (self->unk_0x3FF == 0) {
            if (fn_80245238(self)) {
                self->unk_0x3FF = 1;
                fn_8024F0E8(self, 0x20039);
            }
        } else {
            self->unk_0x3FF++;
            if (self->unk_0x3FF >= 33) {
                self->unk_0x3FF = 0;
            }
        }
    } else if (fn_80246B10(self, 0x40) == 0) {
        if (self->unk_0x3FF == 0) {
            if (fn_80245238(self)) {
                self->unk_0x3FF = 1;
                fn_8024F0E8(self, 0x20039);
            } else {
                f32 speed = fn_80047090(self->mVelocity);

                if (fn_80244FFC(self)) {
                    speed -= 0.025f;
                    if (speed < 1.2f) {
                        speed = 1.2f;
                    }
                } else if (fn_80246F28(self) > 0.0f) {
                    speed -= 0.025f;
                    if (speed < 1.0f) {
                        speed = 1.0f;
                    }
                } else {
                    speed -= 0.025f;
                    if (speed < 0.0f) {
                        speed = 0.0f;
                    }
                }
                moveForward(self, speed);
            }
        } else {
            f32 speed;

            if (self->unk_0x3FF < 10) {
                speed = fn_80047090(self->mVelocity);
            } else if (self->unk_0x3FF == 10) {
                self->unk_0x410 = -0.6f;
                speed = 1.0f;
            } else if (self->unk_0x3FF < 16) {
                speed = fn_80047090(self->mVelocity);
                speed += 0.25f;
            } else {
                speed = fn_80047090(self->mVelocity);
                speed -= 0.025f;
                if (speed < 1.2f) {
                    speed = 1.2f;
                }
            }
            moveForward(self, speed);

            if (self->unk_0x3FF >= 33) {
                self->unk_0x3FF = 0;
            } else {
                self->unk_0x3FF++;
            }
        }
    }
}
#pragma cplusplus reset
