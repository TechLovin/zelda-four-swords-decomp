// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

/* types and helpers as in text_801EE558.c */
#pragma cplusplus on
extern "C" {
extern f32 lbl_80539D44[];     /* __float_epsilon */
extern const f32 lbl_8053F740; /* 0.0f */
extern const f32 lbl_8053F748; /* 32.0f */
extern const f32 lbl_8053F74C; /* 0.5f */
extern const f32 lbl_8053F750; /* 3.0f */

u8 fn_8022D534(s32 player);
u8 fn_8022DCD8(s32 player);
u8 fn_8022F478(s32 player);
u8 fn_80230188(s32 player);
u8 fn_80236B50(s32 player);
s32 fn_8023DE58(s32 player); /* the player's layer */
u8 fn_8023F264(s32 player);
}

static inline f32 invSqrt(f32 x) {
    if (x <= lbl_8053F740) {
        return x;
    }
    f32 guess = __frsqrte(x);
    return lbl_8053F74C * guess * (lbl_8053F750 - x * (guess * guess));
}

static inline f32 squareRoot(f32 x) {
    if (x <= lbl_8053F740) {
        return x;
    }
    f32 guess = __frsqrte(x);
    return x * (lbl_8053F74C * guess * (lbl_8053F750 - x * (guess * guess)));
}

struct Vec3f {
    void set(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }

    void set(const Vec3f& other) {
        x = other.x;
        y = other.y;
        z = other.z;
    }

    void zero() { x = y = z = lbl_8053F740; }

    void sub(const Vec3f& a, const Vec3f& b) {
        *(__vec2x32float__*)&x = *(const __vec2x32float__*)&a.x - *(const __vec2x32float__*)&b.x;
        z = a.z - b.z;
    }

    void scale(f32 factor, const Vec3f& other) {
        *(__vec2x32float__*)&x = *(const __vec2x32float__*)&other.x * factor;
        z = other.z * factor;
    }

    f32 squared() const { return x * x + y * y + z * z; }

    /* returns the length of other */
    f32 normalize(const Vec3f& other) {
        f32 lengthSq = other.squared();

        if (lengthSq <= lbl_8053F748 * lbl_80539D44[0]) {
            zero();
            return lbl_8053F740;
        }
        f32 inverse = invSqrt(lengthSq);
        scale(inverse, other);
        return inverse * lengthSq;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

static inline bool isPlayerLayer(s32 layer, s32 player) {
    s32 playerLayer = fn_8023DE58(player);

    return playerLayer == layer;
}

struct UnkActor {
    /* same check as fn_801F329C */
    bool isShared(s32 player) const {
        bool result = false;
        if (fn_8023DE58(player) < 8 && mLayer == 8) {
            result = true;
        }
        return result;
    }

    /* same check as fn_801F320C */
    bool canReach(s32 player) const {
        bool result = false;
        if (isPlayerLayer(mLayer, player) || isShared(player)) {
            result = true;
        }
        return result;
    }

    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x1AC - 0x18];
    /* 0x1AC */ Vec3f mPlayerPos[4];
};
#pragma cplusplus reset
