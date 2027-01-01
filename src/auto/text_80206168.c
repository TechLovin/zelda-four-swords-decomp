// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x344 - 0x48];
    /* 0x344 */ u32 mRupees; // rupees left to drop
} UnkActor;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053F870; // 1.0f
extern const f32 lbl_8053F878; // 2.0f
extern const f32 lbl_8053F890; // chance of a bigger rupee
extern const f32 lbl_8053F894; // horizontal speed
extern const f32 lbl_8053F898; // vertical speed

u8 fn_801CD2F8(s32 layer);
s32 fn_801CD664(s32 max); /* random integer in [0, max) */
void* fn_801F856C(void);  /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F8544(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params);

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053F870;
}

/* random number in [-1, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomSignedF(UnkStruct_8053AAF8* self) {
    return lbl_8053F878 * UnkStruct_8053AAF8_getRandomF(self) - lbl_8053F870;
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    dst->z = z;
    *(__vec2x32float__*)&dst->x = xy;
}

static inline void UnkActor_setRandomVelocity(UnkActor* self) {
    Vec3f velocity;

    velocity.z = lbl_8053F898 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
    velocity.y = lbl_8053F894 * UnkStruct_8053AAF8_getRandomSignedF(lbl_8053AAF8);
    velocity.x = lbl_8053F894 * UnkStruct_8053AAF8_getRandomSignedF(lbl_8053AAF8);
    Vec3f_copy(&self->mVelocity, &velocity);
}

static inline u32 minU32(u32 a, u32 b) {
    return a >= b ? b : a;
}

void fn_80206168(UnkActor* self) {
    u8 isSpecialLayer;
    u32 amount;

    if (self->mRupees == 0) {
        return;
    }

    isSpecialLayer = fn_801CD2F8(self->mLayer);
    amount = minU32(self->mRupees, fn_801CD664(31) + 20);
    if (isSpecialLayer && amount >= 20) {
        amount -= amount % 20;
    }
    self->mRupees -= amount;

    while (amount != 0) {
        s32 type;
        s32 id;

        if (amount >= 50) {
            type = 3;
            amount -= 50;
        } else if (amount >= 20 && (isSpecialLayer || UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) < lbl_8053F890)) {
            type = 2;
            amount -= 20;
        } else if (amount >= 5 && (isSpecialLayer || UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) < lbl_8053F890)) {
            type = 1;
            amount -= 5;
        } else {
            type = 0;
            amount -= 1;
        }

        id = fn_801F8544(fn_801F856C(), 'RUPY', self->mLayer, &self->mPos, type);
        if (id >= 0) {
            UnkActor* rupee = fn_801F666C(fn_801F856C(), id);

            if (rupee != NULL) {
                UnkActor_setRandomVelocity(rupee);
            }
        }
    }
}
