// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on

struct Vec3f {
    void set(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    Vec3f& operator=(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(const __vec2x32float__*)&other.x;
        z = other.z;
        return *this;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0xBB];
    /* 0xBB */ u8 mAlpha; /* name inferred */
};

/* Actor followed by a trail of effects (names inferred) */
struct Actor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x274 - 0x18];
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ u8 unk_0x278[0x284 - 0x278];
    /* 0x284 */ u16 mAngle;
    /* 0x286 */ u8 unk_0x286[0x294 - 0x286];
    /* 0x294 */ f32 mAlpha;
    /* 0x298 */ u8 unk_0x298[0x2AC - 0x298];
    /* 0x2AC */ u16 mPartAngles[8];
    /* 0x2BC */ u8 unk_0x2BC[0x2C0 - 0x2BC];
    /* 0x2C0 */ Vec3f mPartPos[8];
    /* 0x320 */ u8 unk_0x320[0x338 - 0x320];
    /* 0x338 */ u16 mAngleHistory[80];
    /* 0x3D8 */ Vec3f mPosHistory[80];
    /* 0x798 */ JPABaseEmitter* mBodyEmitters[10];
    /* 0x7C0 */ JPABaseEmitter* mTailEmitters[2];
};

extern "C" {
extern const s32 lbl_8049F640[14]; /* history index of each part, 7 per type */
extern const f32 lbl_8053D0B4;     /* 1.0f */
extern const f32 lbl_8053D0BC;
extern const f32 lbl_8053D118; /* 0.25f */

u8 fn_8013CB44(JPABaseEmitter* emitter, const Vec3f* pos, s32 layer, s32 priority, u8 checkHeight);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
}

#pragma cplusplus reset
