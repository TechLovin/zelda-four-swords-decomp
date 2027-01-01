// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

// One per player, built by fn_80207B2C.
typedef struct UnkStruct_80207B2C {
    /* 0x00 */ s32 unk_0x0;  // actor id
    /* 0x04 */ u8 unk_0x4;   // set once the player is registered
    /* 0x08 */ s32 unk_0x8;  // player
    /* 0x0C */ s32 unk_0xC;
    /* 0x10 */ Vec3f unk_0x10;
    /* 0x1C */ s32 unk_0x1C;
    /* 0x20 */ u8 unk_0x20;  // set by fn_802075D8
} UnkStruct_80207B2C; /* size 0x24 */

typedef struct UnkTarget_802075D8 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ Vec3f mPos;
    /* 0x18 */ u8 unk_0x18[0x3C - 0x18];
    /* 0x3C */ Vec3f mVelocity;
} UnkTarget_802075D8;

extern f32 lbl_80539D44[];     // __float_epsilon
extern const f32 lbl_8053F8CC; // 32.0f
extern const f32 lbl_8053F8D0; // 0.0f
extern const f32 lbl_8053F8D4; // 0.5f
extern const f32 lbl_8053F8D8; // 3.0f
extern const f32 lbl_8053F8DC; // speed of the rupee

#define FLT_TOLERANCE (lbl_8053F8CC * lbl_80539D44[0])

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053F8D0) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_8053F8D4 * guess * (lbl_8053F8D8 - x * (guess * guess));
}

/* The original is C++: this is a virtual call, which C function pointers don't reproduce. */
#pragma cplusplus on

class UnkActor_802075D8 {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual u8 unkVirtual_0x4C(s32 layer, const Vec3f* pos);

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x2A8 - 0x18];
    /* 0x2A8 */ u8 unk_0x2A8;
    /* 0x2A9 */ u8 unk_0x2A9; /* bits picked at random, see fn_80207830 */
    /* 0x2AA */ u8 unk_0x2AA;
    /* 0x2AC */ s32 unk_0x2AC;
    /* 0x2B0 */ UnkStruct_80207B2C unk_0x2B0[4];
};

extern "C" {
void* fn_801F856C(void); /* actor manager */
UnkTarget_802075D8* fn_801F666C(void* manager, s32 id);
s32 fn_801CB434(s32 layer, const Vec3f* pos, u8 arg2); /* spawns a rupee */
void fn_801F3668(UnkActor_802075D8* self);
s32 fn_8023DE58(s32 player); /* the player's layer */
const Vec3f* fn_8023E724(s32 player); /* the player's position */
}

#pragma cplusplus reset
