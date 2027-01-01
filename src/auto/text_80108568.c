// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

static inline void setVec3f(const f32* src, f32* dst) {
    __vec2x32float__ xy = *(const __vec2x32float__*)src;
    f32 z = src[2];

    dst[2] = z;
    *(__vec2x32float__*)dst = xy;
}

struct TVec3f {
    TVec3f(const TVec3f& other) {
        setVec3f(&other.x, &x);
    }

    f32 x;
    f32 y;
    f32 z;
};

struct Rect {
    Rect(const Rect& other) {
        left = other.left;
        top = other.top;
        right = other.right;
        bottom = other.bottom;
    }

    void move(const f32& x, const f32& y) {
        left += x;
        top += y;
        right += x;
        bottom += y;
    }

    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
};

struct UnkAnim;

struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ TVec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ Rect unk_0x060; // relative to mPos
    /* 0x070 */ u8 unk_0x070[0x198 - 0x70];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mPlayerIndex;
    /* 0x238 */ u8 mAnim[0x4]; // UnkAnim, size not known
};

extern "C" {
void fn_801D1C18(UnkAnim* anim);
void fn_801F5930(UnkActor* self);
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F7A08(void* manager, u32 type);
void* fn_801F856C(void); /* actor manager */
s32 fn_8022FD8C(s32 id);
void fn_8022FEB8(Rect* rect, s32 layer, s32 id, u8 arg3, u8 arg4);
void fn_8022FF8C(s32 player, Rect* rect, s32 layer, s32 id, u8 arg4, u8 arg5);
u8 fn_802300EC(s32 player);
void fn_80239914(Rect* rect, s32 layer, s32 id);
u8 fn_80388CAC(s32 player, s32 id);
u8 fn_80388EEC(s32 player);
u8 fn_8038AD24(s32 player, s32 message, s32 id, s32 layer, TVec3f pos, s32 flags);
}

static inline u8 isActorAlive(u32 type) {
    s32 id = fn_801F7A08(fn_801F856C(), type);
    if (id < 0) {
        return FALSE;
    }
    if (fn_801F666C(fn_801F856C(), id) == NULL) {
        return FALSE;
    }
    return TRUE;
}

#pragma cplusplus reset
