// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* Offsets from the player's position and buttons, by direction */
const f32 lbl_8046BDA8[4][3] = { { 10.0f, 0.0f, 0.0f }, { -10.0f, 0.0f, 0.0f }, { 0.0f, 10.0f, 0.0f }, { 0.0f, -10.0f, 0.0f } };
const f32 lbl_8046BDD8[4][3] = { { 12.0f, 0.0f, 0.0f }, { -12.0f, 0.0f, 0.0f }, { 0.0f, 12.0f, 0.0f }, { 0.0f, -12.0f, 0.0f } };
const u32 lbl_8046BE08[4] = { 2, 1, 4, 8 };
const f32 lbl_8046BE18[4][3] = { { 10.0f, 0.0f, 0.0f }, { -10.0f, 0.0f, 0.0f }, { 0.0f, 10.0f, 0.0f }, { 0.0f, -10.0f, 0.0f } };
const f32 lbl_8046BE48[4][3] = { { -10.0f, 0.0f, 0.0f }, { 10.0f, 0.0f, 0.0f }, { 0.0f, -10.0f, 0.0f }, { 0.0f, 10.0f, 0.0f } };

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
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x + *(const __vec2x32float__*)&other.x;
        z += other.z;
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
}; // size 0xC

static inline Vec3f operator-(const Vec3f& a, const Vec3f& b) {
    Vec3f diff(a);

    diff -= b;
    return diff;
}

/* Partial player layout: only the fields used here */
struct UnkPlayer {
    /* 0x000 */ u8 unk_0x000[0x8];
    /* 0x008 */ Vec3f mPos;
    /* 0x014 */ u8 unk_0x014[0x3B4 - 0x14];
    /* 0x3B4 */ s32 mLayer;
    /* 0x3B8 */ u8 unk_0x3B8[0x3DC - 0x3B8];
    /* 0x3DC */ s32 mDirection;
    /* 0x3E0 */ u8 unk_0x3E0[0x3F8 - 0x3E0];
    /* 0x3F8 */ u8 mFrameTimer;
    /* 0x3F9 */ u8 mFrame;
    /* 0x3FA */ u8 unk_0x3FA[0xDA4 - 0x3FA];
    /* 0xDA4 */ s32 unk_0xDA4; /* actor id, -1 if none */
};

struct UnkActor {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ Vec3f mPos;
    /* 0x18 */ Vec3f mPrevPos;
    /* 0x24 */ u8 unk_0x24[0x3C - 0x24];
    /* 0x3C */ Vec3f unk_0x3C;
};

extern "C" {
extern const f32 lbl_805403B8; /* 0.1f */

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
u16 fn_8022461C(const Vec3f* pos, s32 layer); /* the tile type at a position */
u8 fn_802265DC(const Vec3f* pos, s32 layer, s32 arg2);
f32 fn_80047090(const Vec3f& v); /* PSVECMag */
u8 fn_802456FC(UnkPlayer* player);
u32 fn_80246D1C(UnkPlayer* player, u32 mask);
void fn_8024F0E8(UnkPlayer* player, s32 arg1);
u8 fn_8024F63C(UnkPlayer* player);
u8 fn_8024FEFC(UnkPlayer* player);
s32 fn_8024FF6C(UnkPlayer* player);
s32 fn_8024FF84(UnkPlayer* player);
u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */
u8 fn_802684A4(UnkPlayer* player, const Vec3f* pos, s32 layer);
void fn_80268B3C(UnkPlayer* player);
}
#pragma cplusplus reset
