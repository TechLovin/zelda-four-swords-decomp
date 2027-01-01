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

struct Rect {
    Rect() {}

    void set(const Rect& other) {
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

    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
}; // size 0x10

// same object as in text_80370200.c
struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x60 - 0x8];
    /* 0x060 */ Rect mRect; // relative to unk_0x324
    /* 0x070 */ u8 unk_0x070[0x198 - 0x70];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x264 - 0x19C];
    /* 0x264 */ TVec3f mPlayerPos[4];
    /* 0x294 */ u8 unk_0x294[0x324 - 0x294];
    /* 0x324 */ TVec3f unk_0x324;
    /* 0x330 */ u8 unk_0x330[0x3A0 - 0x330];
    /* 0x3A0 */ s32 unk_0x3A0;
    /* 0x3A4 */ s32 mTalkingPlayer;
    /* 0x3A8 */ u8 mIsTalking;
    /* 0x3AC */ s32 unk_0x3AC;
};

extern "C" {
extern const f32 lbl_80542DDC; // 20.0f

f32 fn_80047204(const TVec3f* a, const TVec3f* b); // distance
s32 fn_8022FD8C(s32 id);
void fn_8022FEB8(Rect* rect, s32 layer, s32 id, u8 arg3, u8 arg4);
void fn_8022FF8C(s32 player, Rect* rect, s32 layer, s32 id, u8 arg4, u8 arg5);
u8 fn_802300EC(s32 player);
u8 fn_80230534(s32 index);
u8 fn_8023077C(void);
u8 fn_80388CAC(s32 player, s32 id);
u8 fn_8038BD08(s32 player, s32 message, s32 layer, TVec3f pos, s32 arg4);
void fn_80370020(UnkActor* self);
}

static inline void tryStartTalking(UnkActor* self) {
    s32 player = fn_8022FD8C(self->mId);

    if (player >= 0 && fn_802300EC(player) &&
        fn_80047204(&self->mPlayerPos[player], &self->unk_0x324) <= lbl_80542DDC &&
        fn_8038BD08(player, 0x510, self->mLayer, self->unk_0x324, 0x22)) {
        self->mTalkingPlayer = player;
        self->mIsTalking = TRUE;
        self->unk_0x3A0 = 4;
        fn_8023077C();
    }
}

void fn_80370020(UnkActor* self) {
    s32 player;
    Rect rect;

    if (!self->mIsTalking) {
        if (self->unk_0x3AC == 0) {
            rect.set(self->mRect);
            rect.move(self->unk_0x324.x, self->unk_0x324.y);
            fn_8022FEB8(&rect, self->mLayer, self->mId, 1, 0);

            player = fn_8022FD8C(self->mId);
            if (player >= 0 && fn_802300EC(player) &&
                fn_80047204(&self->mPlayerPos[player], &self->unk_0x324) <= lbl_80542DDC) {
                if (fn_8038BD08(player, 0x510, self->mLayer, self->unk_0x324, 0x22)) {
                    self->mTalkingPlayer = player;
                    self->mIsTalking = TRUE;
                    self->unk_0x3A0 = 4;
                    fn_8023077C();
                }
            }
        }
    } else if (self->unk_0x3A0 == 4) {
        rect.set(self->mRect);
        rect.move(self->unk_0x324.x, self->unk_0x324.y);
        fn_8022FF8C(self->mTalkingPlayer, &rect, self->mLayer, self->mId, 1, 0);
        if (fn_80388CAC(self->mTalkingPlayer, self->mId)) {
            self->mTalkingPlayer = -1;
            self->mIsTalking = FALSE;
            fn_80230534(0);
            self->unk_0x3AC = 3;
            self->unk_0x3A0 = -1;
        }
    }
}

#pragma cplusplus reset
