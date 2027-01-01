// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

struct Box2f {
    /* 0x0 */ f32 minX;
    /* 0x4 */ f32 minY;
    /* 0x8 */ f32 maxX;
    /* 0xC */ f32 maxY;
};

struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ Vec3f unk_0x018;
    /* 0x024 */ u8 unk_0x024[0x3C - 0x24];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ Box2f mBounds;
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ s32 mParams;
    /* 0x094 */ u8 unk_0x094[0x198 - 0x94];
    /* 0x198 */ s32 unk_0x198;
};

extern "C" {
extern const Vec3f lbl_8046C1B0[4]; /* one step by direction: (20, 0, 0), (-20, 0, 0), ... */
extern const Vec3f lbl_8046C1E0[4];
extern const f32 lbl_80540504; /* 0.0f */

u8 fn_801F2618(UnkActor* actor, Vec3f* normal, s32 arg2);
s32 fn_8022CAF8(s32 index);
u8 fn_8022F478(s32 index);
s32 fn_80238CB4(s32 index);
u8 fn_8023B0F4(s32 index, const Box2f* box, s32 layer, f32 arg3, u8 arg4);
u8 fn_8028C518(UnkActor* self, u8 direction);
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}
