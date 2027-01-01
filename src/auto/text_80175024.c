// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

struct Vec3f {
    Vec3f() {}

    void set(f32 newX, f32 newY, f32 newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
}; // size 0x8

struct UnkBox {
    /* 0x0 */ Vec2f from;
    /* 0x8 */ Vec2f to;
}; // size 0x10

struct UnkRect {
    void set(f32 newLeft, f32 newTop, f32 newRight, f32 newBottom) {
        left = newLeft;
        top = newTop;
        right = newRight;
        bottom = newBottom;
    }

    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
}; // size 0x10

struct UnkScene {
    const UnkBox& getLayerBox(int layer) const { return layer < 8 ? unk_0xCC : unk_0xDC; }

    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC; // layers 0-7
    /* 0xDC */ UnkBox unk_0xDC; // layers 8 and up
};

/* the 'SLR4' actor */
struct UnkChild {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 mParams; // 7, or 8 if the parent is on layer 8 and up
    /* 0x094 */ s16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0x98 - 0x96];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x114 - 0x9C];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x238 - 0x118];
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ u8 unk_0x240[0x280 - 0x240];
    /* 0x280 */ s32 unk_0x280;
};

struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ UnkRect unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x114 - 0x9C];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x198 - 0x118];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x238 - 0x19C];
    /* 0x238 */ s32 mChildId; // actor id, -1 if none
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ u8 unk_0x240[0x264 - 0x240];
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ u8 unk_0x268[0x280 - 0x268];
    /* 0x280 */ s32 unk_0x280;
    /* 0x284 */ u8 unk_0x284[0x29C - 0x284];
    /* 0x29C */ s32 mState;
};

extern "C" {
extern f32 lbl_804A0A58[8][4]; // rects by direction
extern const f32 lbl_8053DB48;

void* fn_801F856C(void); /* actor manager */
UnkChild* fn_801F666C(void* manager, s32 id);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
u8 fn_801F2B7C(UnkActor* self, s32 arg1, s32 arg2, s32 arg3); /* returns a mask of players */
UnkScene* fn_802D6A9C(void);
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

static inline UnkChild* getChild(s32 id) {
    return fn_801F666C(fn_801F856C(), id);
}
#pragma cplusplus reset
