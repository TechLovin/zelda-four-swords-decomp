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

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

typedef struct UnkBF0 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u8 unk_0xB4;
} UnkBF0;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0000[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x0014[0x3B4 - 0x14];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x03B8[0x434 - 0x3B8];
    /* 0x0434 */ u8 unk_0x0434;
    /* 0x0435 */ u8 unk_0x0435[0xBF0 - 0x435];
    /* 0x0BF0 */ UnkBF0* unk_0x0BF0;
    /* 0x0BF4 */ u8 unk_0x0BF4[0x1215 - 0xBF4];
    /* 0x1215 */ u8 unk_0x1215;
    /* 0x1216 */ u8 unk_0x1216[0x122C - 0x1216];
    /* 0x122C */ s32 unk_0x122C;
} UnkPlayer;

extern "C" {
extern f32 lbl_80539D44[];     // __float_epsilon
extern const f32 lbl_8054035C; /* 32.0f */
extern const f32 lbl_80540360; /* 0.0f */
extern const f32 lbl_80540378; /* 1.5f */
extern const f32 lbl_8054037C; /* 0.5f */
extern const f32 lbl_80540380; /* 3.0f */

f32 fn_80047090(const Vec3f* vec); /* PSVECMag */
f32 fn_8022C6AC(s32 player);
s32 fn_8023DE58(s32 player);    /* the player's layer */
Vec3f* fn_8023E724(s32 player); /* the player's position */
s32 fn_80240644(UnkPlayer* player); // leader of a player
u8 fn_80240808(UnkPlayer* player);  // has a leader
s32 fn_802486A0(UnkPlayer* player);
u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */
void fn_80261480(UnkPlayer* player);
void fn_80268B3C(UnkPlayer* player);
void fn_80275D9C(UnkPlayer* player);
void fn_8027EB04(UnkPlayer* player);
void fn_8027EEB4(UnkPlayer* player);
void fn_8027FA08(UnkPlayer* player, Vec3f* pos); /* where the player should go */
void fn_802808E8(UnkPlayer* player, f32 speed);
}

static inline void Vec3f_copy(Vec3f* self, const Vec3f* other) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&other->x;
    f32 z = other->z;

    *(__vec2x32float__*)&self->x = xy;
    self->z = z;
}

static inline void Vec3f_addTo(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline void Vec3f_subFrom(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x - *(const __vec2x32float__*)&other->x;
    self->z -= other->z;
}

static inline Vec3f operator-(const Vec3f& a, const Vec3f& b) {
    Vec3f result(a);

    Vec3f_subFrom(&result, &b);
    return result;
}

static inline void Vec3f_sub(Vec3f* dst, const Vec3f* a, const Vec3f* b) {
    Vec3f temp;

    Vec3f_copy(&temp, a);
    Vec3f_subFrom(&temp, b);
    Vec3f_copy(dst, &temp);
}

static inline void Vec3f_scale(Vec3f* self, f32 scale) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x * scale;
    self->z *= scale;
}

static inline f32 Vec3f_squared(const Vec3f* self) {
    return self->x * self->x + self->y * self->y + self->z * self->z;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_80540360) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_8054037C * guess * (lbl_80540380 - x * (guess * guess));
}

static inline void Vec3f_normalize(Vec3f* self) {
    f32 squared = Vec3f_squared(self);

    if (!(squared <= lbl_8054035C * lbl_80539D44[0])) {
        Vec3f_scale(self, invSqrt(squared));
    }
}

extern "C" void fn_8028538C(UnkPlayer* self) {
    Vec3f goal;

    fn_8027FA08(self, &goal);
    if (lbl_80540360 == goal.z && lbl_80540360 != self->mPos.z && self->unk_0x0434 == 0) {
        self->mPos.z = lbl_80540360;
    }
    if (fn_80240808(self) && self->unk_0x1215 != 0) {
        self->mLayer = fn_8023DE58(fn_80240644(self));
        Vec3f_copy(&self->mPos, fn_8023E724(fn_80240644(self)));
        return;
    }

    fn_80275D9C(self);
    if (fn_802486A0(self) == 5 && self->unk_0x0BF0->unk_0xB4 != 0) {
        fn_802808E8(self, lbl_80540378);
    } else if (self->unk_0x122C <= 0) {
        Vec3f offset;
        Vec3f step;
        Vec3f target;

        fn_8027FA08(self, &target);
        Vec3f_sub(&offset, &target, &self->mPos);
        Vec3f_copy(&step, &offset);
        step.z = lbl_80540360;
        if (fn_80047090(&step) >= lbl_8054037C) {
            Vec3f_normalize(&step);
            Vec3f_scale(&step, lbl_8054037C);
            Vec3f_addTo(&self->mPos, &step);
        } else {
            self->mPos.x = target.x;
            self->mPos.y = target.y;
            self->mPos.z = target.z;
            if (fn_802486A0(self) != 5) {
                if (lbl_80540360 != fn_8022C6AC(self->mIndex)) {
                    fn_80251AEC(self, 2);
                } else {
                    fn_80251AEC(self, 0);
                }
            } else if (!fn_80240808(self)) {
                fn_80251AEC(self, 0);
            }
        }
    }

    fn_8027EB04(self);
    fn_8027EEB4(self);
    fn_80261480(self);
    fn_80268B3C(self);
}
