// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
struct Vec3f {
    Vec3f(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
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

struct UnkCamera {
    /* 0x000 */ u8 unk_0x000[0x288];
    /* 0x288 */ s32 mPlayer;
    /* 0x28C */ u8 unk_0x28C[0x2A0 - 0x28C];
    /* 0x2A0 */ s32 mMaxX; // the free area around the player
    /* 0x2A4 */ s32 mMinX;
    /* 0x2A8 */ s32 mMaxY;
    /* 0x2AC */ s32 mMinY;
};

extern "C" {
u32 fn_80067334(f64 value);                   /* __cvt_fp2unsigned */
u16 fn_80226850(const Vec3f* pos, s32 layer); /* the tile at a position */
s32 fn_8023DE58(s32 player);                  /* the player's layer */
const Vec3f* fn_8023E724(s32 player);         /* the player's position */
}
#pragma cplusplus reset
