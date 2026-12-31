// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 unk_0x4;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x3B4 - 0x14];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x3B8[0x3FC - 0x3B8];
    /* 0x03FC */ u8 mTimer;
    /* 0x03FD */ u8 unk_0x3FD[0xBEC - 0x3FD];
    /* 0x0BEC */ void* unk_0xBEC;
    /* 0x0BF0 */ u8 unk_0xBF0[0xCB0 - 0xBF0];
    /* 0x0CB0 */ Vec3f unk_0xCB0;
    /* 0x0CBC */ u8 unk_0xCBC[0xCD4 - 0xCBC];
    /* 0x0CD4 */ Vec3f unk_0xCD4;
    /* 0x0CE0 */ u8 unk_0xCE0[0xCE4 - 0xCE0];
    /* 0x0CE4 */ s32 unk_0xCE4;
    /* 0x0CE8 */ u8 unk_0xCE8[0x124D - 0xCE8];
    /* 0x124D */ u8 unk_0x124D;
} UnkPlayer;

extern const f32 lbl_8054061C;
extern const f32 lbl_80540620; // 128.0f

void fn_80241454(UnkPlayer* self, s32 arg1);
u8 fn_80251AEC(UnkPlayer* self, s32 state); /* requests a state change */
void fn_8030BD3C(void* arg0, s32 arg1);

static inline void Vec3f_copy(f32* dst, const f32* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)src;
    f32 z = src[2];

    *(__vec2x32float__*)dst = xy;
    dst[2] = z;
}

