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

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
}; // size 0x8

struct Rect {
    void set(const Rect& other) {
        min.x = other.min.x;
        min.y = other.min.y;
        max.x = other.max.x;
        max.y = other.max.y;
    }

    void move(const f32& x, const f32& y) {
        min.x += x;
        min.y += y;
        max.x += x;
        max.y += y;
    }

    /* 0x0 */ Vec2f min;
    /* 0x8 */ Vec2f max;
}; // size 0x10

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
    /* 0x238 */ u8 unk_0x238[0x244 - 0x238];
    /* 0x244 */ s32 mMessage;
    /* 0x248 */ Rect mTalkRect; // relative to mPos
    /* 0x258 */ u8 unk_0x258[0x25C - 0x258];
    /* 0x25C */ s32 mAnimFrame;
    /* 0x260 */ s32 mAnimTimer;
};

extern "C" {
s32 fn_8022FD8C(s32 id);
void fn_8022FEB8(Rect* rect, s32 layer, s32 id, u8 arg3, u8 arg4);
void fn_8022FF8C(s32 player, Rect* rect, s32 layer, s32 id, u8 arg4, u8 arg5);
u8 fn_802300EC(s32 player);
void fn_80239914(Rect* rect, s32 layer, s32 id);
u8 fn_80388CAC(s32 player, s32 id);
u8 fn_8038C678(s32 player, s32 message, s32 id, s32 layer, TVec3f pos, s32 flags);
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80318B84(UnkActor* self) {
    Rect rect;

    rect.set(self->unk_0x060);
    rect.move(self->mPos.x, self->mPos.y);
    fn_80239914(&rect, self->mLayer, self->mId);

    rect = self->mTalkRect;
    rect.move(self->mPos.x, self->mPos.y);

    if (self->mState != 1) {
        fn_8022FEB8(&rect, self->mLayer, self->mId, 1, 0);

        s32 player = fn_8022FD8C(self->mId);
        if (player >= 0 && fn_802300EC(player) &&
            fn_8038C678(player, self->mMessage, self->mId, self->mLayer, self->mPos, 0x10)) {
            self->mPlayerIndex = player;
            self->mState = 1;
        }
    } else {
        fn_8022FF8C(self->mPlayerIndex, &rect, self->mLayer, self->mId, 1, 0);
        if (fn_80388CAC(self->mPlayerIndex, self->mId)) {
            self->mPlayerIndex = -1;
            self->mState = 0;
        }
    }

    self->mAnimTimer++;
    if ((self->mAnimFrame == 0 && self->mAnimTimer >= 16) || (self->mAnimFrame == 1 && self->mAnimTimer >= 50)) {
        self->mAnimTimer = 0;
        self->mAnimFrame ^= 1;
    }
}
#pragma cplusplus reset
