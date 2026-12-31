// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct TVec3f {
    TVec3f(const TVec3f& other) {
        f32 otherZ = other.z;
        __vec2x32float__ xy = *(const __vec2x32float__*)&other;
        z = otherZ;
        *(__vec2x32float__*)this = xy;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkStruct_800FE3EC {
    /* 0x00 */ u8 unk_0x00[0xC8];
}; // size 0xC8

extern "C" s32 fn_800FE3EC(UnkStruct_800FE3EC* self, s32 arg1, TVec3f pos, s32 arg3);

extern "C" s32 fn_8021425C(UnkStruct_800FE3EC* entries, u8 index, s32 arg2, const TVec3f* pos, s32 arg4) {
    return fn_800FE3EC(&entries[index], arg2, *pos, arg4);
}
#pragma cplusplus reset
