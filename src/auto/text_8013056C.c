// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct TVec3f {
    TVec3f(const TVec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 tmpZ = other.z;
        *(__vec2x32float__*)&x = xy;
        z = tmpZ;
    }

    f32 x;
    f32 y;
    f32 z;
};

struct UnkTarget_8013056C {
    /* 0x00 */ u8 unk_0x0[0x98];
    /* 0x98 */ s32 unk_0x98;
};

struct UnkActor_8013056C {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0xC - 0x8];
    /* 0x00C */ TVec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x234 - 0x18];
    /* 0x234 */ s32 unk_0x234; /* actor id */
    /* 0x238 */ s32 unk_0x238; /* actor id */
};

extern "C" void fn_80125C58(UnkTarget_8013056C* self, u8 arg1);
extern "C" void* fn_801F856C(void); /* actor manager */
extern "C" void* fn_801F666C(void* manager, s32 id);
extern "C" void fn_8022FE80(s32 player, s32 layer, s32 id, u8 arg3, u8 arg4);
extern "C" u8 fn_8038BD08(s32 player, u16 message, s32 layer, TVec3f pos, s32 arg4);

static inline UnkTarget_8013056C* getTarget(s32 id) {
    return (UnkTarget_8013056C*)fn_801F666C(fn_801F856C(), id);
}
#pragma cplusplus reset
