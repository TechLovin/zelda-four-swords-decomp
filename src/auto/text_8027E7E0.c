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

    Vec3f& operator=(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
        return *this;
    }

    Vec3f& operator-=(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x - *(const __vec2x32float__*)&other.x;
        z -= other.z;
        return *this;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

static inline Vec3f operator-(const Vec3f& a, const Vec3f& b) {
    Vec3f diff(a);

    diff -= b;
    return diff;
}

/* Partial player layout: only the fields used here */
struct UnkPlayer {
    s32 getLayer() const {
        return mLayer;
    }

    /* 0x0000 */ u8 unk_0x0000[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x0014[0x3B4 - 0x14];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x03B8[0x3DC - 0x3B8];
    /* 0x03DC */ s32 mDirection;
    /* 0x03E0 */ u8 unk_0x03E0[0x3E8 - 0x3E0];
    /* 0x03E8 */ s32 unk_0x3E8; // set together with mDirection
    /* 0x03EC */ u8 unk_0x03EC[0x11FC - 0x3EC];
    /* 0x11FC */ s32 mTarget; // index of the player it faces, -1: none
};

extern "C" {
extern f32 lbl_80534C00[];     /* atan table */
extern const f32 lbl_80540350; /* 60.0f */
extern const f32 lbl_80540354;
extern const f32 lbl_80540358; /* radians to s16 angle */

f32 fn_80047090(const Vec3f& vec);                       /* PSVECMag */
f32 fn_80093340(const f32* table, f32 y, f32 x);         /* atan2, in radians */
u8 fn_80235580(s32 player);
s32 fn_8023DE58(s32 player);    /* the player's layer */
Vec3f* fn_8023E724(s32 player); /* the player's position */
s32 fn_80240888(UnkPlayer* player);
s32 fn_802486A0(UnkPlayer* player);
s32 fn_80248778(UnkPlayer* player);
}

static inline f32 getDistance(const UnkPlayer* self, s32 player) {
    return fn_80047090(*fn_8023E724(player) - self->mPos);
}

static inline s16 atan2Angle(f32 y, f32 x) {
    return fn_80093340(lbl_80534C00, y, x) * lbl_80540358;
}

static inline void setDirection(UnkPlayer* self, s32 direction) {
    self->mDirection = direction;
    self->unk_0x3E8 = direction;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8027E7E0(UnkPlayer* self) {
    f32 nearest;
    s32 i;

    if (self->mTarget >= 0 && (fn_80235580(self->mTarget) || self->mLayer != fn_8023DE58(self->mTarget) ||
                               getDistance(self, self->mTarget) > lbl_80540350)) {
        self->mTarget = -1;
    }

    if (self->mTarget >= 0) {
        nearest = getDistance(self, self->mTarget);
    } else {
        nearest = lbl_80540350;
    }

    for (i = 0; i < 4; i++) {
        if (i != self->mIndex && (fn_802486A0(self) != 4 || fn_80240888(self) == fn_80248778(self)) &&
            getDistance(self, i) < nearest - lbl_80540354) {
            self->mTarget = i;
            nearest = getDistance(self, i);
        }
    }

    if (self->mTarget < 0) {
        setDirection(self, 2);
    } else {
        Vec3f diff;
        s16 angle;

        diff = *fn_8023E724(self->mTarget) - self->mPos;
        angle = atan2Angle(diff.y, diff.x);
        if (angle < -0x6000) {
            setDirection(self, 1);
        } else if (angle < -0x2000) {
            setDirection(self, 3);
        } else if (angle < 0x2000) {
            setDirection(self, 0);
        } else if (angle < 0x6000) {
            setDirection(self, 2);
        } else {
            setDirection(self, 1);
        }
    }
}
#pragma cplusplus reset
