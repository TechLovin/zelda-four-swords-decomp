// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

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
        f32 otherZ = other.z;
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;

        z = otherZ;
        *(__vec2x32float__*)&x = xy;
        return *this;
    }
}; // size 0xC

// Same actor as in text_801A4D74.c
class UnkActor {
public:
    virtual void unkVirtual_0x08();
    virtual void unkVirtual_0x0C();
    virtual void unkVirtual_0x10();
    virtual void unkVirtual_0x14();
    virtual void unkVirtual_0x18();
    virtual void unkVirtual_0x1C();
    virtual void unkVirtual_0x20();
    virtual void unkVirtual_0x24();
    virtual void unkVirtual_0x28();
    virtual void unkVirtual_0x2C();
    virtual void unkVirtual_0x30();
    virtual void unkVirtual_0x34();
    virtual void unkVirtual_0x38();
    virtual void unkVirtual_0x3C();
    virtual void unkVirtual_0x40();
    virtual void unkVirtual_0x44();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0xB0 - 0x48];
    /* 0x0B0 */ u32 unk_0x0B0; // how the actor reacts to each kind of hit
    /* 0x0B4 */ u8 unk_0x0B4[0xD4 - 0xB4];
    /* 0x0D4 */ u8 unk_0x0D4; // 1: start the hop, 2: in the air
    /* 0x0D5 */ u8 unk_0x0D5[0x108 - 0xD5];
    /* 0x108 */ s32 mHealth;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
};

#define FP_NAN 1
#define FP_INFINITE 2
#define FP_ZERO 3
#define FP_NORMAL 4
#define FP_SUBNORMAL 5

extern "C" {
extern f32 lbl_80539D38[]; // __float_nan
extern s32 lbl_8053A100;
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053E5D0; /* 1.0f */
extern const f32 lbl_8053E5D4; /* 0.0f */
extern const f32 lbl_8053E5E8; /* 2.0f */
extern const f32 lbl_8053E5F8; /* 50.0f */
extern const f32 lbl_8053E5FC; /* 777.0f */
extern const f64 lbl_8053E600; /* 0.5 */
extern const f64 lbl_8053E608; /* 3.0 */
extern const f64 lbl_8053E610; /* 0.0 */
extern const f32 lbl_8053E618; /* 5.0f */
extern const f32 lbl_8053E61C; /* 0.5f */

void fn_801F3780(UnkActor* self, s32 arg1);
s32 fn_8023725C(s32 player);
Vec3f* fn_8023A478(s32 player);
u8 fn_8023A51C(s32 player);
s32 fn_8023DE58(s32 player); /* the player's layer */
u8 fn_8023F264(s32 player);
s32 fn_801A4FB4(UnkActor* self);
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

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053E5D0;
}

/* random number in (-1, 1] */
static inline f32 getRandomSigned(void) {
    return lbl_8053E5D0 - lbl_8053E5E8 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
}

static inline bool isPlayerInLayer(s32 player, s32 layer) {
    return layer == fn_8023DE58(player);
}

static inline void react(UnkActor* self, s32 player) {
    if (player >= 0) {
        lbl_8053A100 = player;
    }
    self->unkVirtual_0x44();
}

s32 fn_801A4FB4(UnkActor* self) {
    s32 reaction = (self->unk_0x0B0 >> 12) & 0xF;

    if (reaction == 0) {
        return 0;
    }

    if (self->unk_0x0D4 == 0) {
        f32 range = lbl_8053E5D4;

        for (s32 i = 0; i < 4; i++) {
            if (fn_8023F264(i) && self->mLayer == fn_8023DE58(i) && fn_8023A51C(i) && self->mPos.z == lbl_8053E5D4) {
                if (fn_8023725C(i) == 1) {
                    range = lbl_8053E5F8;
                } else if (fn_8023725C(i) == 2) {
                    range = lbl_8053E5FC;
                }
                if (range > lbl_8053E5D4) {
                    f32 dx = fn_8023A478(i)->x - self->mPos.x;
                    f32 dy = fn_8023A478(i)->y - self->mPos.y;

                    if (getLength(dx, dy) < range || lbl_8053E5FC == range) {
                        self->unk_0x0D4 = 1;
                        react(self, i);
                    }
                }
            }
        }
    }

    f32 speed = lbl_8053E5D4;
    if (self->unk_0x0D4 == 1) {
        switch (reaction) {
        case 1:
            speed = lbl_8053E618 + getRandomSigned();
            break;
        case 2:
            speed = lbl_8053E5E8 + getRandomSigned();
            break;
        case 3:
            if (self->mHealth - 10 <= 0) {
                self->mHealth = 0;
            }
            self->unk_0x0D4 = 0;
            break;
        }
        self->mVelocity = Vec3f(self->mVelocity.x, self->mVelocity.y, speed);
        self->unk_0x0D4 = 2;
    }

    if (self->unk_0x0D4 == 2) {
        self->mPos = Vec3f(self->mPos.x, self->mPos.y, self->mPos.z + self->mVelocity.z);
        self->mVelocity = Vec3f(self->mVelocity.x, self->mVelocity.y, self->mVelocity.z - lbl_8053E61C);
        if (self->mPos.z <= lbl_8053E5D4) {
            self->mVelocity = Vec3f(self->mVelocity.x, self->mVelocity.y, lbl_8053E5D4);
            self->mPos = Vec3f(self->mPos.x, self->mPos.y, lbl_8053E5D4);
            self->unk_0x0D4 = 0;
            if ((s32)((self->unk_0x0B0 >> 16) & 0xFF) == 1) {
                fn_801F3780(self, 300);
            }
        }
    }
    return self->unk_0x0D4;
}
