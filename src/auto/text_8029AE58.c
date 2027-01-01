// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on

struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
};

struct Vec3f {
    Vec3f() {}
    Vec3f(const Vec3f& other) {
        __vec2x32float__ otherXY = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = otherXY;
        z = otherZ;
    }

    Vec3f& operator=(const Vec3f& other) {
        __vec2x32float__ otherXY = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = otherXY;
        z = otherZ;
        return *this;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

struct TBox2 {
    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
};

/* 'WARP' actor, as in text_80298978.c; also used for the 'DOOR' actors, which share the start */
struct UnkWarp {
    /* layer the warp leads to, from its spawn parameters */
    s32 getDestLayer() const {
        s32 layer = (mParams >> 24) & 7;

        return layer == 0 ? layer : layer + 7;
    }

    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x244 - 0x94];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
};

/* same actor as in text_80298978.c and text_8029B2EC.c */
struct UnkActor {
    s32 getDestLayer() const {
        s32 layer = (mParams >> 7) & 0x1F;

        return layer == 0 ? 0 : layer + 7;
    }

    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ TBox2 mBox; /* relative to mPos */
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x244 - 0x94];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ u8 unk_0x248[0x25C - 0x248];
    /* 0x25C */ s32 mWarpIds[4];     /* warps from the other layer to this one */
    /* 0x26C */ s32 mExitWarpIds[4]; /* warps from this layer to the other one */
    /* 0x27C */ s32 mFlameIds[4];
    /* 0x28C */ s32 mDoorIds[4];
    /* 0x29C */ s32 mWarpCount;
    /* 0x2A0 */ s32 mExitWarpCount;
    /* 0x2A4 */ s32 mFlameCount;
    /* 0x2A8 */ s32 mDoorCount;
    /* 0x2AC */ u8 unk_0x2AC[0x2B5 - 0x2AC];
    /* 0x2B5 */ u8 unk_0x2B5;
    /* 0x2B6 */ u8 unk_0x2B6[0x2DC - 0x2B6];
    /* 0x2DC */ Vec2f mWarpPos[4];
    /* 0x2FC */ u8 unk_0x2FC[0x320 - 0x2FC];
    /* 0x320 */ u16 unk_0x320[6][6]; /* tiles under the actor, layer 1 */
    /* 0x368 */ u16 unk_0x368[6][6]; /* tiles under the actor, layer 0 */
    /* 0x3B0 */ u16 unk_0x3B0[6][6]; /* tiles */
};

struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0x14];
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ s32 unk_0x18;
};

extern "C" {
extern const f32 lbl_80540674; /* 0.0f */
extern const f32 lbl_80540678; /* 8.0f */
extern const f32 lbl_8054067C; /* 16.0f */
extern const f32 lbl_8054068C; /* 2.0f */

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F78F4(void* manager, u32 name, s32 prevId); /* next actor id with that name, -1 if none */
u16 fn_80226850(const Vec3f* pos, s32 layer);         /* the tile at a position */
UnkScene* fn_802D6A9C(void);
}

static inline bool isInside(const Vec3f& pos, f32 left, f32 top, f32 right, f32 bottom) {
    return pos.x >= left && pos.y >= top && pos.x < right && pos.y < bottom;
}
#pragma cplusplus reset
