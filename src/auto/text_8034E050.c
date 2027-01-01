// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
struct Vec {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

static inline void Vec_copy(Vec* dst, const Vec& src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src.x;
    f32 z = src.z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

struct Vec3f : public Vec {
    Vec3f() {}
    Vec3f(const Vec3f& other) { Vec_copy(this, other); }
    Vec3f(const Vec& other) { Vec_copy(this, other); }

    Vec3f& operator=(const Vec3f& other) {
        Vec_copy(this, other);
        return *this;
    }

    Vec3f& operator-=(const Vec& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x - *(const __vec2x32float__*)&other.x;
        z -= other.z;
        return *this;
    }
};

static inline Vec3f operator-(const Vec3f& a, const Vec& b) {
    Vec3f diff(a);

    diff -= b;
    return diff;
}

struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec mPos;
    /* 0x018 */ u8 unk_0x018[0x238 - 0x18];
    /* 0x238 */ s32 mType;
    /* 0x23C */ u8 unk_0x23C[0x254 - 0x23C];
    /* 0x254 */ Vec mPlayerTargets[4]; /* where each player goes */
};

extern "C" {
extern const f32 lbl_804721C8[3]; /* y offset per type: -5.0f, -2.5f, 0.0f */
extern const f32 lbl_805425A0;    /* -60.0f */
extern const f32 lbl_805425A4;    /* 120.0f */
extern const f32 lbl_805425A8;    /* -8.0f */
extern const f32 lbl_805425AC;    /* 16.0f */
extern const f32 lbl_805425B0;    /* 255.0f */

Vec* fn_8023E724(s32 player);                /* the player's position */
f32 fn_80047204(const Vec* a, const Vec* b); /* distance */
}
#pragma cplusplus reset
