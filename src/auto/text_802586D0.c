// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkPlayer {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mId;
    /* 0x008 */ Vec3f mPos;
    /* 0x014 */ u8 unk_0x014[0x3B4 - 0x14];
    /* 0x3B4 */ s32 mLayer;
    /* 0x3B8 */ u8 unk_0x3B8[0x3DC - 0x3B8];
    /* 0x3DC */ s32 mDirection;
    /* 0x3E0 */ u8 unk_0x3E0[0x3FA - 0x3E0];
    /* 0x3FA */ u8 mAnimTimer;
    /* 0x3FB */ u8 mAnimFrame;
    /* 0x3FC */ u8 unk_0x3FC[0xB3C - 0x3FC];
    /* 0xB3C */ s32 mFireId;
} UnkPlayer;

s32 fn_802415CC(UnkPlayer* player);
u8 fn_80247594(UnkPlayer* player, s32 arg1);
u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */
void fn_80268B3C(UnkPlayer* player);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}
