// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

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

    void move(const TVec3f& offset) {
        move(offset.x, offset.y);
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
    /* 0x060 */ Rect mRect; // relative to the target's position
    /* 0x070 */ u8 unk_0x070[0x198 - 0x70];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x264 - 0x19C];
    /* 0x264 */ TVec3f mPlayerPos[4];
    /* 0x294 */ TVec3f mTargetPos[4];
    /* 0x2C4 */ u8 unk_0x2C4[0x330 - 0x2C4];
    /* 0x330 */ s32 mTurnTimer[4];
    /* 0x340 */ s32 mTargetDirection[4];
    /* 0x350 */ s32 mTargetFrame[4];
    /* 0x360 */ u8 unk_0x360[0x3A0 - 0x360];
    /* 0x3A0 */ s32 mTalkingTarget;
    /* 0x3A4 */ s32 mTalkingPlayer;
    /* 0x3A8 */ u8 mIsTalking;
    /* 0x3AC */ s32 unk_0x3AC;
};

extern "C" {
extern f32 lbl_80534C00[];        // atan table
extern const s32 lbl_80474F00[4]; // message of each target
extern const f32 lbl_80542DE4;    // 32768.0f / 3.1415927f
extern const f32 lbl_80542E40;

f32 fn_80047204(const TVec3f* a, const TVec3f* b); // distance
f32 fn_80093340(const f32* table, f32 y, f32 x);   // atan2, in radians
s32 fn_8022FD8C(s32 id);
void fn_8022FEB8(Rect* rect, s32 layer, s32 id, u8 arg3, u8 arg4);
void fn_8022FF8C(s32 player, Rect* rect, s32 layer, s32 id, u8 arg4, u8 arg5);
u8 fn_802300EC(s32 player);
u8 fn_80230534(s32 index);
u8 fn_8023077C(void);
s32 fn_80370200(UnkActor* self); // nearest target the player is facing
u8 fn_80388CAC(s32 player, s32 id);
u8 fn_8038BD08(s32 player, s32 message, s32 layer, TVec3f pos, s32 arg4);
}

static inline u16 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_80542DE4;
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80371A2C(UnkActor* self) {
    s32 i;
    s32 j;
    s32 player;
    f32 minDistance[4];
    Rect rect;

    minDistance[0] = lbl_80542E40;
    minDistance[1] = lbl_80542E40;
    minDistance[2] = lbl_80542E40;
    minDistance[3] = lbl_80542E40;

    for (i = 0; i < 4; i++) {
        if (self->mTurnTimer[i] == 0) {
            for (j = 0; j < 4; j++) {
                f32 distance = fn_80047204(&self->mPlayerPos[j], &self->mTargetPos[i]);

                if (distance < minDistance[i]) {
                    minDistance[i] = distance;

                    u32 angle = atan2Angle(self->mPlayerPos[j].y - self->mTargetPos[i].y,
                                           self->mPlayerPos[j].x - self->mTargetPos[i].x);
                    s32 frame;
                    s32 direction;

                    if (angle >= 0x2000 && angle < 0x6000) {
                        frame = 0x38E;
                        direction = 2;
                    } else if (angle >= 0x6000 && angle < 0xA000) {
                        frame = 0x38B;
                        direction = 1;
                    } else if (angle >= 0xA000 && angle < 0xE000) {
                        frame = 0x391;
                        direction = 3;
                    } else {
                        frame = 0x388;
                        direction = 0;
                    }

                    if (frame != self->mTargetFrame[i]) {
                        self->mTurnTimer[i] = 30;
                        self->mTargetFrame[i] = frame;
                        self->mTargetDirection[i] = direction;
                    }
                }
            }
        }
    }

    if (!self->mIsTalking) {
        if (self->unk_0x3AC == 0) {
            s32 target = fn_80370200(self);

            if (target != -1) {
                const TVec3f& pos = self->mTargetPos[target];

                rect.set(self->mRect);
                rect.move(pos.x, pos.y);
                fn_8022FEB8(&rect, self->mLayer, self->mId, 1, 0);

                player = fn_8022FD8C(self->mId);
                if (player >= 0 && fn_802300EC(player) &&
                    fn_8038BD08(player, lbl_80474F00[target], self->mLayer, pos, 0x22)) {
                    self->mTalkingPlayer = player;
                    self->mIsTalking = TRUE;
                    self->mTalkingTarget = target;
                    fn_8023077C();
                }
            }
        }
    } else if (self->mTalkingTarget != 4 && self->mTalkingTarget >= 0) {
        const TVec3f& pos = self->mTargetPos[self->mTalkingTarget];

        rect.set(self->mRect);
        rect.move(pos.x, pos.y);
        fn_8022FF8C(self->mTalkingPlayer, &rect, self->mLayer, self->mId, 1, 0);
        if (fn_80388CAC(self->mTalkingPlayer, self->mId)) {
            self->mTalkingPlayer = -1;
            self->mIsTalking = FALSE;
            fn_80230534(0);
            self->unk_0x3AC = 3;
            self->mTalkingTarget = -1;
        }
    }
}
#pragma cplusplus reset
