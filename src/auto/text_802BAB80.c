// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

struct TVec3f {
    TVec3f& operator=(const TVec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 z_ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = z_;
        return *this;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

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

    /* 0x004 */ u8 unk_0x004[0xC - 0x4];
    /* 0x00C */ TVec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x248 - 0x18];
    /* 0x248 */ TVec3f unk_0x248;
    /* 0x254 */ u8 unk_0x254[0x291 - 0x254];
    /* 0x291 */ u8 unk_0x291;
};

extern "C" void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
