// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct Box2f {
    /* 0x0 */ f32 minX;
    /* 0x4 */ f32 minY;
    /* 0x8 */ f32 maxX;
    /* 0xC */ f32 maxY;
} Box2f; // size 0x10

typedef struct UnkActor UnkActor;

typedef struct UnkActorVtable {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ u8 (*unk_0x4C)(UnkActor* self, s32 layer, Vec3f* pos);
} UnkActorVtable;

struct UnkActor {
    /* 0x000 */ UnkActorVtable* mVtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ Box2f mBounds; // relative to the position
};

extern const Vec3f lbl_804722F0[4]; // step by direction: 24 units in x / y
extern const Vec3f lbl_80472320[4]; // offset by direction: 16 units in x / y
extern const f32 lbl_80542790;      // 0.0f

u8 fn_801F2618(UnkActor* actor, Vec3f* normal, s32 arg2);
u8 fn_8023B0F4(s32 player, const Box2f* box, s32 layer, f32 arg3, u8 arg4);
Vec3f* fn_8023E724(s32 player); /* the player's position */

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

static inline void Vec3f_add(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    *(__vec2x32float__*)&dst->x = *(__vec2x32float__*)&dst->x + *(const __vec2x32float__*)&src->x;
    dst->z += src->z;
}

static inline void Vec3f_set(Vec3f* dst, f32 x, f32 y, f32 z) {
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

#pragma exceptions on
#pragma use_lmw_stmw on
