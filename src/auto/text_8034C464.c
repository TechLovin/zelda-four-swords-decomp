// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

/* The original is C++ (virtual call at slot 0x34). */
#pragma cplusplus on

struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
};

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

class UnkActor_8034C464 {
public:
    virtual void unk_vt08();
    virtual void unk_vt0C();
    virtual void unk_vt10();
    virtual void unk_vt14();
    virtual void unk_vt18();
    virtual void unk_vt1C();
    virtual void unk_vt20();
    virtual void unk_vt24();
    virtual void unk_vt28();
    virtual void unk_vt2C();
    virtual void unk_vt30();
    virtual u8 unk_vt34();

    /* 0x004 */ u8 unk_0x004[0xC - 0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ Vec2f unk_0x060;
    /* 0x068 */ Vec2f unk_0x068;
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0xB0 - 0x94];
    /* 0x0B0 */ s32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x108 - 0xB4];
    /* 0x108 */ s32 mHealth;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234; /* animation timer */
    /* 0x238 */ s32 unk_0x238; /* animation frame */
    /* 0x23C */ s32 mDirection;
    /* 0x240 */ u8 unk_0x240[0x244 - 0x240];
    /* 0x244 */ s32 mType;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ s32 unk_0x260[4];
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ s32 unk_0x274[4];
    /* 0x284 */ u8 unk_0x284[4];
    /* 0x288 */ u8 unk_0x288[4];
    /* 0x28C */ u8 unk_0x28C;
    /* 0x28D */ u8 unk_0x28D;
    /* 0x28E */ u8 unk_0x28E;
    /* 0x28F */ u8 unk_0x28F;
    /* 0x290 */ Vec3f mPlayerPos[4];
    /* 0x2C0 */ s32 unk_0x2C0;
};

extern "C" {
extern const f32 lbl_80534C00[]; /* atan table */
extern const s32 lbl_804720E8[4];
extern const s32 lbl_80542510[2];
extern const f32 lbl_8054252C;
extern const f32 lbl_8054254C;
extern const f32 lbl_80542558;
extern const f32 lbl_8054255C; /* 32768 / pi */
extern const f32 lbl_80542568;
extern const f32 lbl_8054256C;

f32 fn_80093340(const f32* table, f32 y, f32 x); /* atan2, in radians */
/* direction and distance to the nearest player, or to one player (number + 1) */
void fn_801EE558(UnkActor_8034C464* self, Vec3f* direction, f32* distance, s32 player);
Vec3f* fn_8023E724(s32 player); /* the player's position */
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline u16 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);

    return (s32)(radians * lbl_8054255C);
}

#pragma cplusplus reset
