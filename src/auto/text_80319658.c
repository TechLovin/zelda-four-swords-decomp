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

struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ TVec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x198 - 0x18];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x1A0 - 0x19C];
    /* 0x1A0 */ u32 mType;
    /* 0x1A4 */ u8 unk_0x1A4[0x230 - 0x1A4];
    /* 0x230 */ s32 mTalkState; // 1 while a player is talking to it
    /* 0x234 */ s32 mPlayerIndex;
    /* 0x238 */ u32 unk_0x238; // kind of 'SNPC'
    /* 0x23C */ u8 unk_0x23C[0x244 - 0x23C];
    /* 0x244 */ s32 mMessage;
    /* 0x248 */ Rect mTalkRect; // relative to mPos
    /* 0x258 */ s32 mPartnerId; // 'SNPC' actor
    /* 0x25C */ u8 unk_0x25C[0x264 - 0x25C];
    /* 0x264 */ s32 unk_0x264;
};

extern "C" {
void fn_801F35AC(UnkActor* self);
void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); /* actor manager */
s32 fn_8022FD8C(s32 id);
void fn_8022FEB8(Rect* rect, s32 layer, s32 id, u8 arg3, u8 arg4);
void fn_8022FF8C(s32 player, Rect* rect, s32 layer, s32 id, u8 arg4, u8 arg5);
u8 fn_802300EC(s32 player);
s32 fn_802373EC(s32 player);
u8 fn_80388CAC(s32 player, s32 id);
u8 fn_8038C678(s32 player, s32 message, s32 id, s32 layer, TVec3f pos, s32 flags);
}

static inline u8 startTalk(UnkActor* self, s32 player) {
    if (fn_8038C678(player, self->mMessage, self->mId, self->mLayer, self->mPos, 0x10)) {
        self->mPlayerIndex = player;
        self->mTalkState = 1;
        return TRUE;
    }
    return FALSE;
}

static inline UnkActor* getActor(s32 id) {
    return (UnkActor*)fn_801F666C(fn_801F856C(), id);
}

static inline void setTalkState(UnkActor* actor, s32 state) {
    if (actor != NULL && actor->mType == 'SNPC') {
        if (actor->unk_0x238 == 6 || actor->unk_0x238 == 7 || actor->unk_0x238 == 0 || actor->unk_0x238 == 8) {
            actor->unk_0x264 = state;
        }
    }
}

static inline void setPartnerState(s32 id, s32 state) {
    if (id >= 0) {
        setTalkState(getActor(id), state);
    }
}

static inline void waitForTalk(UnkActor* self, Rect* rect) {
    fn_8022FEB8(rect, self->mLayer, self->mId, 0, 0);

    s32 player = fn_8022FD8C(self->mId);
    if (player >= 0 && fn_802300EC(player) && fn_802373EC(player) == 6 && startTalk(self, player)) {
        setPartnerState(self->mPartnerId, 3);
    }
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80319658(UnkActor* self) {
    if (self->unk_0x264 == 2) {
        Rect rect(self->mTalkRect);
        rect.move(self->mPos.x, self->mPos.y);

        if (self->mTalkState != 1) {
            fn_8022FEB8(&rect, self->mLayer, self->mId, 0, 0);

            s32 player = fn_8022FD8C(self->mId);
            if (player >= 0 && fn_802300EC(player) && fn_802373EC(player) == 6 && startTalk(self, player)) {
                setPartnerState(self->mPartnerId, 3);
            }
        } else {
            fn_8022FF8C(self->mPlayerIndex, &rect, self->mLayer, self->mId, 1, 0);
            if (fn_80388CAC(self->mPlayerIndex, self->mId)) {
                setPartnerState(self->mPartnerId, 2);
                fn_801F35AC(self);
            }
        }
    }
}
#pragma cplusplus reset
