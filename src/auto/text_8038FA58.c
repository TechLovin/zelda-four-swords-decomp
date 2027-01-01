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
    Rect(f32 left_, f32 top_, f32 right_, f32 bottom_) {
        set(left_, top_, right_, bottom_);
    }

    void set(f32 left_, f32 top_, f32 right_, f32 bottom_) {
        left = left_;
        top = top_;
        right = right_;
        bottom = bottom_;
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

struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; // by layer
};

struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ TVec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ Rect unk_0x060; // relative to mPos
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x198 - 0x11D];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mPlayerIndex;
};

extern "C" {
extern const f32 lbl_80543158; // 0.0f
extern const f32 lbl_8054315C; // 32.0f
extern const f32 lbl_80543160; // 2.0f

u16 fn_80226850(TVec3f* pos, s32 layer); /* the tile at a position */
s32 fn_8022FD8C(s32 id);
void fn_8022FEB8(Rect* rect, s32 layer, s32 id, u8 arg3, u8 arg4);
s32 fn_80230CFC(s32 player);     /* the player's direction */
TVec3f* fn_8023E724(s32 player); /* the player's position */
UnkScene* fn_802D6A9C(void);
u8 fn_80388CAC(s32 player, s32 id);
u8 fn_8038C678(s32 player, s32 message, s32 id, s32 layer, TVec3f pos, s32 flags);
}

static inline u8 UnkScene_getUnk131DF(const UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

#pragma cplusplus reset
