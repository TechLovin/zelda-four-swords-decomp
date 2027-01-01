// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
extern "C" {
extern f32 lbl_80539D44[];     /* __float_epsilon */
extern const f32 lbl_80540034; /* 0.0f */
extern const f32 lbl_80540038; /* 0.05f */
extern const f32 lbl_8054003C; /* 0.15f */
extern const f32 lbl_80540040; /* 32.0f */
extern const f32 lbl_80540044; /* 0.5f */
extern const f32 lbl_80540048; /* 3.0f */
extern const f32 lbl_8054004C; /* 2.0f */
}

static inline f32 invSqrt(f32 x) {
    if (x <= lbl_80540034) {
        return x;
    }
    f32 guess = __frsqrte(x);
    return lbl_80540044 * guess * (lbl_80540048 - x * (guess * guess));
}

struct Vec3f {
    void zero() {
        x = lbl_80540034;
        y = lbl_80540034;
        z = lbl_80540034;
    }

    void add(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x + *(const __vec2x32float__*)&other.x;
        z += other.z;
    }

    void scale(f32 factor) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x * factor;
        z *= factor;
    }

    f32 squared() const { return x * x + y * y + z * z; }

    void normalize() {
        f32 lengthSq = squared();

        if (!(lengthSq <= lbl_80540040 * lbl_80539D44[0])) {
            scale(invSqrt(lengthSq));
        }
    }

    void setLength(f32 length) {
        normalize();
        scale(length);
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

/* Partial player layout: only the fields used here */
struct UnkPlayer {
    /* 0x000 */ u8 unk_0x000[0x8];
    /* 0x008 */ Vec3f mPos;
    /* 0x014 */ u8 unk_0x014[0x3B4 - 0x14];
    /* 0x3B4 */ s32 mLayer;
    /* 0x3B8 */ u8 unk_0x3B8[0x414 - 0x3B8];
    /* 0x414 */ Vec3f unk_0x414; // push of the conveyor tiles
};

extern "C" {
f32 fn_80047090(const Vec3f* vec);           /* PSVECMag */
u16 fn_80226850(const Vec3f* pos, s32 layer); /* the tile at a position */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80242DAC(UnkPlayer* player) {
    f32 speed;
    u16 tile = fn_80226850(&player->mPos, player->mLayer);

    if (tile == 0xB7) {
        player->unk_0x414.x += lbl_80540038;
    } else {
        speed = fn_80047090(&player->unk_0x414);
        speed -= lbl_80540038;
        if (speed <= lbl_80540034) {
            player->unk_0x414.zero();
        } else {
            player->unk_0x414.setLength(speed);
        }
        player->mPos.add(player->unk_0x414);
        return;
    }

    speed = fn_80047090(&player->unk_0x414);
    if (tile == 0x98 || tile == 0x97 || tile == 0x96 || tile == 0x95) {
        if (speed >= lbl_8054004C) {
            player->unk_0x414.setLength(lbl_8054004C);
        }
    } else if (speed >= lbl_80540044) {
        player->unk_0x414.setLength(lbl_80540044);
    }
    player->mPos.add(player->unk_0x414);
}
#pragma cplusplus reset
