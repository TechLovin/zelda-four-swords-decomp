// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

#define FP_NAN 1
#define FP_INFINITE 2
#define FP_ZERO 3
#define FP_NORMAL 4
#define FP_SUBNORMAL 5

class JAISoundID {
public:
    JAISoundID(u32 id) { mId = id; }
    JAISoundID(const JAISoundID& other) { mId = other.mId; }

    /* 0x0 */ u32 mId;
};

/* see text_80409450.c */
class UnkSoundObject_8040E3A0 {
public:
    /* 0x0 */ u8 unk_0x0[0x8];

    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14(JAISoundID id); // starts a sound
};

struct UnkPos_8040B388 {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
};

/* same object as in text_8040B388.c */
struct UnkStruct_8040B388 {
    /* 0x000 */ u8 unk_0x000[0x2B8];
    /* 0x2B8 */ UnkSoundObject_8040E3A0* unk_0x2B8;
    /* 0x2BC */ u8 unk_0x2BC[0x340 - 0x2BC];
    /* 0x340 */ s32 unk_0x340;
    /* 0x344 */ u8 unk_0x344[0x348 - 0x344];
    /* 0x348 */ s32 unk_0x348;
    /* 0x34C */ u8 unk_0x34C[0x350 - 0x34C];
    /* 0x350 */ s32 unk_0x350; /* state */
    /* 0x354 */ u8 unk_0x354[0x360 - 0x354];
    /* 0x360 */ s32 unk_0x360; /* base frame of the walking direction (inferred) */
    /* 0x364 */ u8 unk_0x364[0x394 - 0x364];
    /* 0x394 */ f32 unk_0x394; /* position on the map */
    /* 0x398 */ f32 unk_0x398;
    /* 0x39C */ u8 unk_0x39C[0x42C - 0x39C];
    /* 0x42C */ s16 unk_0x42C; /* frame counter */
    /* 0x42E */ u8 unk_0x42E[0x664 - 0x42E];
    /* 0x664 */ u8 unk_0x664;
};

struct UnkStruct_8050DB0C {
    /* 0x000 */ u8 unk_0x000[0x2BA];
    /* 0x2BA */ s16 unk_0x2BA; /* added to the walking speed, in 1/100 */
}; /* only the start is known */

extern "C" {
extern UnkStruct_8050DB0C lbl_8050DB0C;
extern const UnkPos_8040B388 lbl_8048C95C[32];
extern f32 lbl_80534C00[]; /* atan table */
extern f32 lbl_80539D38[]; /* __float_nan */
extern const f32 lbl_80543968; /* 32768.0f / 3.1415927f */

f32 fn_80093340(const f32* table, f32 y, f32 x); /* atan2, in radians */
}

static inline int fpclassifyf(f32 x) {
    switch (*(s32*)&x & 0x7F800000) {
    case 0x7F800000:
        if (*(s32*)&x & 0x007FFFFF) {
            return FP_NAN;
        } else {
            return FP_INFINITE;
        }
        break;
    case 0:
        if (*(s32*)&x & 0x007FFFFF) {
            return FP_SUBNORMAL;
        } else {
            return FP_ZERO;
        }
        break;
    }
    return FP_NORMAL;
}

static inline f32 sqrtf(f32 x) {
    if (x > 0.0f) {
        f64 guess = __frsqrte(x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        return x * guess;
    } else if (x < 0.0) {
        return lbl_80539D38[0];
    } else if (fpclassifyf(x) == FP_NAN) {
        return lbl_80539D38[0];
    }
    return x;
}

static inline f32 getLength(f32 x, f32 y) {
    return sqrtf(x * x + y * y);
}

static inline s16 atan2s(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_80543968;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8040E3A0(UnkStruct_8040B388* self) {
    f32 x = lbl_8048C95C[self->unk_0x348 + self->unk_0x340 * 4].x;
    f32 y = lbl_8048C95C[self->unk_0x348 + self->unk_0x340 * 4].y;
    f32 speed = 3.4f + lbl_8050DB0C.unk_0x2BA / 100.0f;
    f32 dx = x - self->unk_0x394;
    f32 dy = y - self->unk_0x398;
    f32 distance = getLength(dx, dy);

    if (self->unk_0x664 != 0) {
        if (distance < 50.0f + speed) {
            self->unk_0x42C = 0;
            self->unk_0x350 = 9;
        } else {
            self->unk_0x394 += speed * dx / distance;
            self->unk_0x398 += speed * dy / distance;
            self->unk_0x2B8->unkVirtual_0x14(0x20064);
        }
    } else if (distance < speed) {
        self->unk_0x394 = x;
        self->unk_0x398 = y;
        self->unk_0x42C = 0;
        self->unk_0x350 = 9;
    } else {
        self->unk_0x394 += speed * dx / distance;
        self->unk_0x398 += speed * dy / distance;
        self->unk_0x2B8->unkVirtual_0x14(0x20064);
    }

    if (self->unk_0x394 == x) {
        self->unk_0x360 = 16;
    } else {
        u16 angle = atan2s(-dx, -dy);
        if (angle < 0x2000 || angle >= 0xE000) {
            self->unk_0x360 = 24;
        } else if (angle >= 0x2000 && angle < 0x6000) {
            self->unk_0x360 = 8;
        } else if (angle >= 0x6000 && angle <= 0xA000) {
            self->unk_0x360 = 16;
        } else {
            self->unk_0x360 = 0;
        }
    }
}
#pragma cplusplus reset
