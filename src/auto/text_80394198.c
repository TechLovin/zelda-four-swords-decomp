// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct TVec3f {
    TVec3f(const TVec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 z_ = other.z;

        z = z_;
        *(__vec2x32float__*)&x = xy;
    }

    f32 x;
    f32 y;
    f32 z;
};

struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0xC - 0x8];
    /* 0x00C */ TVec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x90 - 0x18];
    /* 0x090 */ u32 mParams; // player index in the top 4 bits, message id below
    /* 0x094 */ u8 unk_0x94[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s16 mTimer;
};

extern "C" {
void* fn_802D6A9C(void);
u8 fn_802DCD0C(void* scene);
u8 fn_80384C58(s32 player, s32 id);
u8 fn_8038AD24(s32 player, s32 message, s32 id, s32 layer, TVec3f pos, s32 flags);
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80394198(UnkActor* self) {
    u32 params = self->mParams;
    s32 player = params >> 28;
    s32 message = params & 0x0FFFFFFF;

    switch (self->mState) {
    case 0:
        if (fn_8038AD24(player, message, self->unk_0x234, self->mLayer, self->mPos, 0x1004)) {
            self->mState = 1;
        } else {
            self->unk_0x11C = 0;
        }
        break;
    case 1:
        self->mTimer--;
        if (self->mTimer <= 0 || fn_802DCD0C(fn_802D6A9C())) {
            if (fn_80384C58(player, self->unk_0x234)) {
                self->unk_0x11C = 0;
            }
        }
        break;
    }
}
#pragma cplusplus reset
