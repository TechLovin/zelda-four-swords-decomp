// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec3f {
    Vec3f() {}
    Vec3f(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    Vec3f(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
    }

    Vec3f& operator=(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(const __vec2x32float__*)&other.x;
        z = other.z;
        return *this;
    }

    Vec3f& operator+=(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x + *(const __vec2x32float__*)&other.x;
        z += other.z;
        return *this;
    }

    void set(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

static inline Vec3f operator+(const Vec3f& a, const Vec3f& b) {
    Vec3f sum(a);

    sum += b;
    return sum;
}

struct Box2f {
    Box2f(const Box2f& other) {
        minX = other.minX;
        minY = other.minY;
        maxX = other.maxX;
        maxY = other.maxY;
    }

    void move(const f32& x, const f32& y) {
        minX += x;
        minY += y;
        maxX += x;
        maxY += y;
    }

    /* 0x0 */ f32 minX;
    /* 0x4 */ f32 minY;
    /* 0x8 */ f32 maxX;
    /* 0xC */ f32 maxY;
}; // size 0x10

/* Same actor as in text_80373C38.c: a platform that rises while four players stand on it */
struct UnkActor_80373C38 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x24 - 0x18];
    /* 0x024 */ Vec3f mHomePos;
    /* 0x030 */ u8 unk_0x030[0x3C - 0x30];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ Box2f unk_0x060; /* relative to mPos */
    /* 0x070 */ u8 unk_0x070[0x198 - 0x70];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ Vec3f unk_0x230;
    /* 0x23C */ s32 unk_0x23C; /* frame shown, by height */
    /* 0x240 */ u8 mPressed;
    /* 0x244 */ f32 mHeight; /* 0-40, added to the home position */
    /* 0x248 */ s32 mTimer;
    /* 0x24C */ s32 mState;
    /* 0x250 */ s32 mFrame;
    /* 0x254 */ u8 mStarted;
};

extern "C" {
void fn_801F0E34(UnkActor_80373C38* actor, u32 soundId, s32 arg2);
s32 fn_80230498(s32 index, const Vec3f& pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
u8 fn_8023077C(void);
s32 fn_80238A68(s32 id);
s32 fn_80239470(const Box2f* box, s32 layer, s32 id);
void fn_80239914(Box2f* box, s32 layer, s32 id);
void fn_8023DFF4(s32 player, const Vec3f& offset);
Vec3f* fn_8023E724(s32 player); /* the player's position */
void fn_80373C38(UnkActor_80373C38* self);
}
#pragma cplusplus reset
