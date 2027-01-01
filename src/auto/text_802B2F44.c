// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;

    Vec3f() {}
    Vec3f(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    Vec3f& operator=(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        z = otherZ;
        *(__vec2x32float__*)&x = xy;
        return *this;
    }
}; // size 0xC

struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;

    void set(f32 left_, f32 top_, f32 right_, f32 bottom_) {
        left = left_;
        top = top_;
        right = right_;
        bottom = bottom_;
    }
}; // size 0x10

struct UnkActor_802B2F44 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ f32 mPosZ;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ UnkRect unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ UnkRect unk_0x080;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ f32 mHomeX;
    /* 0x238 */ f32 mHomeY;
    /* 0x23C */ f32 mHomeZ;
    /* 0x240 */ s32 mType; // params bits 7-11
    /* 0x244 */ u8 unk_0x244[0x248 - 0x244];
    /* 0x248 */ s32 mDirection; // params bits 0-6
    /* 0x24C */ s32 unk_0x24C; // params bits 12-16
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258; // animation frame
    /* 0x25C */ s32 unk_0x25C; // drawn when not 0
    /* 0x260 */ f32 unk_0x260;
    /* 0x264 */ f32 unk_0x264;
    /* 0x268 */ u8 unk_0x268[0x26C - 0x268];
    /* 0x26C */ f32 unk_0x26C;
    /* 0x270 */ f32 unk_0x270;
    /* 0x274 */ f32 unk_0x274;
    /* 0x278 */ f32 unk_0x278;
    /* 0x27C */ u8 unk_0x27C;
};

extern "C" {
extern const f32 lbl_805409C8[2]; /* 1.0f, -1.0f */

void fn_802B2F44(UnkActor_802B2F44* self);
}
