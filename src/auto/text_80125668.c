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
    TVec3f(const TVec3f& other) { setVec3f(&other.x, &x); }

    f32 x;
    f32 y;
    f32 z;
};

class UnkActor {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual void unkVirtual_0x50();
    /* 0x54 */ virtual u8 unkVirtual_0x54();
    /* 0x58 */ virtual u8 unkVirtual_0x58();
    /* 0x5C */ virtual void unkVirtual_0x5C();
    /* 0x60 */ virtual void unkVirtual_0x60();
    /* 0x64 */ virtual void unkVirtual_0x64();
    /* 0x68 */ virtual void unkVirtual_0x68();
    /* 0x6C */ virtual void setState(s32 state);

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ TVec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x198 - 0x18];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x33C - 0x19C];
    /* 0x33C */ s32 mState;
    /* 0x340 */ u8 unk_0x340[0x3D0 - 0x340];
    /* 0x3D0 */ s32 mPrevState;
};

struct UnkSingleton;

extern "C" {
s32 fn_8012285C(UnkActor* self);
UnkSingleton* fn_8012FF9C(void);
u8 fn_80130030(UnkSingleton* self, s32* arg1);
s32 fn_8022EA0C(s32 player);
s32 fn_8022FD8C(s32 id);
void fn_8022FE80(s32 player, s32 layer, s32 id, u8 arg3, u8 arg4);
u8 fn_8038AD24(s32 player, s32 message, s32 id, s32 layer, TVec3f pos, s32 flags);
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" s32 fn_80125668(UnkActor* self, s32* arg1) {
    if (self->mState == 0x11) {
        return 3;
    }
    if (!self->unkVirtual_0x54()) {
        return 0;
    }
    if (!fn_80130030(fn_8012FF9C(), arg1)) {
        switch (self->mState) {
        case 0:
        case 3:
            break;
        default: {
            s32 player;

            fn_8022FE80(fn_8022EA0C(fn_8012285C(self)), self->mLayer, self->mId, 0, 0);
            player = fn_8022FD8C(self->mId);
            if (player >= 0 && fn_8038AD24(player, 0x442, self->mId, self->mLayer, self->mPos, 0x28)) {
                self->mPrevState = self->mState;
                self->setState(3);
            }
            break;
        }
        }
        return 1;
    }
    if (self->unkVirtual_0x58()) {
        return 2;
    }
    return 1;
}
#pragma cplusplus reset
