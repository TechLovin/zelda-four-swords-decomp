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

struct UnkActor_80442CC4 {
    s32 getPlayer() const {
        return mParams >> 28;
    }

    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ TVec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 mParams; // top 4 bits: player index
    /* 0x094 */ u8 unk_0x094[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x198 - 0x11D];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u32 mMessage;
};

struct UnkClass_8053AED0 {
    /* 0x000 */ u8 unk_0x000[0x1F0];
    /* 0x1F0 */ u8 unk_0x1F0[4]; // per player
};

extern "C" {
extern void* lbl_8053AD30;
extern UnkClass_8053AED0* lbl_8053AED0; /* global instance */

s32 fn_8022FD8C(s32 id);
void fn_8022FE80(s32 player, s32 layer, s32 id, u8 arg3, u8 arg4);
u8 fn_8023061C(s32 index, s32 arg1);
u32 fn_80309D24(void* self, s32 port, u32 mask); /* held */
u32 fn_80309D6C(void* self, s32 port, u32 mask); /* pressed */
s32 fn_8030AAF4(s32 player);
u8 fn_80388CAC(s32 player, s32 id);
u8 fn_8038C678(s32 player, s32 message, s32 id, s32 layer, TVec3f pos, s32 flags);
}

static inline u32 isHeld(s32 player, u32 mask) {
    return fn_80309D24(lbl_8053AD30, fn_8030AAF4(player), mask);
}

static inline u32 isPressed(s32 player, u32 mask) {
    return fn_80309D6C(lbl_8053AD30, fn_8030AAF4(player), mask);
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80442CC4(void* actor) {
    UnkActor_80442CC4* self = (UnkActor_80442CC4*)actor;
    s32 player = self->getPlayer();

    switch (self->mState) {
        case 0:
            if (fn_80309D24(lbl_8053AD30, fn_8030AAF4(player), 0x400) != 0 &&
                fn_80309D6C(lbl_8053AD30, fn_8030AAF4(player), 0x100) != 0) {
                lbl_8053AED0->unk_0x1F0[player] = 2;
                fn_8023061C(player, 0);
                self->unk_0x11C = 0;
                break;
            }

            if (fn_80309D24(lbl_8053AD30, fn_8030AAF4(player), 0x100) != 0) {
                if (fn_80309D24(lbl_8053AD30, fn_8030AAF4(player), 0x200) != 0) {
                    if (fn_80309D6C(lbl_8053AD30, fn_8030AAF4(player), 2) != 0) {
                        self->mMessage += 100;
                    } else if (fn_80309D6C(lbl_8053AD30, fn_8030AAF4(player), 1) != 0) {
                        if (self->mMessage > 100) {
                            self->mMessage -= 100;
                        } else {
                            self->mMessage = 1;
                        }
                    }
                } else {
                    if (fn_80309D6C(lbl_8053AD30, fn_8030AAF4(player), 2) != 0) {
                        self->mMessage += 10;
                    } else if (fn_80309D6C(lbl_8053AD30, fn_8030AAF4(player), 1) != 0) {
                        if (self->mMessage > 10) {
                            self->mMessage -= 10;
                        } else {
                            self->mMessage = 1;
                        }
                    }
                }
            } else {
                if (fn_80309D6C(lbl_8053AD30, fn_8030AAF4(player), 2) != 0) {
                    self->mMessage += 1;
                } else if (fn_80309D6C(lbl_8053AD30, fn_8030AAF4(player), 1) != 0) {
                    if (self->mMessage > 1) {
                        self->mMessage -= 1;
                    } else {
                        self->mMessage = 1;
                    }
                }
            }

            if (fn_80309D24(lbl_8053AD30, fn_8030AAF4(player), 0x20) != 0 &&
                fn_80309D24(lbl_8053AD30, fn_8030AAF4(player), 0x20) != 0 &&
                fn_80309D6C(lbl_8053AD30, fn_8030AAF4(player), 0x100) != 0) {
                self->mState = 1;
                fn_8023061C(player, 0);
            }
            break;
        case 1:
            fn_8022FE80(player, self->mLayer, self->mId, 0, 0);
            if (fn_8022FD8C(self->mId) == player) {
                if (fn_8038C678(player, self->mMessage, self->mId, self->mLayer, self->mPos, 0x10)) {
                    self->mState = 2;
                } else {
                    lbl_8053AED0->unk_0x1F0[player] = 2;
                    self->unk_0x11C = 0;
                }
            }
            break;
        case 2:
            fn_8022FE80(player, self->mLayer, self->mId, 0, 0);
            if (fn_80388CAC(player, self->mId)) {
                lbl_8053AED0->unk_0x1F0[player] = 2;
                self->unk_0x11C = 0;
            }
            break;
    }
}
#pragma cplusplus reset
