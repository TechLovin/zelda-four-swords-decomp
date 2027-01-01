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

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

struct UnkActorBase {
    virtual void unk_vt08();
    virtual void unk_vt0C();
    virtual void unk_vt10();
    virtual void unk_vt14();
    virtual void unk_vt18();
    virtual void unk_vt1C();
    virtual void unk_vt20();
    virtual void unk_vt24();
    virtual void unk_vt28();
    virtual void unk_vt2C();
    virtual void unk_vt30();
    virtual u8 isActive();
};

/* Same object as in text_80256410.c */
struct UnkActor : public UnkActorBase {
    /* 0x04 */ u8 unk_0x04[0xC - 0x4];
    /* 0x0C */ Vec3f mPos;
    /* 0x18 */ Vec3f mPrevPos;
    /* 0x24 */ u8 unk_0x24[0x90 - 0x24];
    /* 0x90 */ u32 mParams; /* bits 0-6: movement type */
};

extern "C" {
extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern f32 lbl_80534C00[];         /* atan table */
extern const f32 lbl_805400A0;     /* 0.0f */
extern const f32 lbl_805400A8;     /* 32768.0f / 3.1415927f */
extern const f32 lbl_805400AC;     /* 0.5f */
extern const f32 lbl_805400B0;     /* 3.0f */

f32 fn_80093340(const f32* table, f32 y, f32 x); /* atan2, in radians */
void fn_8023DF68(s32 player, const Vec3f& offset);
void fn_8023DFF4(s32 player, const Vec3f& velocity);
Vec3f* fn_8023E724(s32 player); /* the player's position */
void fn_80256410(UnkActor* self);
u8 fn_802565BC(UnkActor* self, s32 player); /* is the player on it? */
}

static inline s32 UnkActor_getMoveType(const UnkActor* self) {
    return self->mParams & 0x7F;
}

static inline f32 square(f32 x) {
    return x * x;
}

static inline f32 sqrtFast(f32 x) {
    f32 guess;

    if (x <= lbl_805400A0) {
        return x;
    }
    guess = __frsqrte(x);
    return x * (lbl_805400AC * guess * (lbl_805400B0 - x * (guess * guess)));
}

static inline s32 atan2Angle(f32 y, f32 x) {
    return fn_80093340(lbl_80534C00, y, x) * lbl_805400A8;
}

static inline f32 JMASSin(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 JMASCos(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

/* Moves the players standing on it along */
extern "C" void fn_802561D0(UnkActor* self) {
    s32 i;

    if (self->mParams >> 27 == 0 || self->isActive() == TRUE) {
        fn_80256410(self);
    }
    for (i = 0; i < 4; i++) {
        if (fn_802565BC(self, i) && (self->mParams >> 27 == 0 || self->isActive() == TRUE)) {
            fn_8023DF68(i, self->mPos - self->mPrevPos);
            if (UnkActor_getMoveType(self) < 6) {
                Vec3f rotated;
                Vec3f dir;
                s32 angle;
                f32 length;

                dir = self->mPos - *fn_8023E724(i);
                dir.z = lbl_805400A0;
                angle = atan2Angle(dir.y, dir.x);
                length = sqrtFast(square(dir.x) + square(dir.y));
                angle -= 0x40;
                rotated.x = length * JMASCos(angle);
                rotated.y = length * JMASSin(angle);
                rotated.z = lbl_805400A0;
                fn_8023DFF4(i, rotated - dir);
            }
        }
    }
}
#pragma cplusplus reset
