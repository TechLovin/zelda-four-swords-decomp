// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

/* same class as in text_80282ACC.c */
typedef struct UnkPlayer {
    /* 0x0000 */ void* vtable;
    /* 0x0004 */ s32 mId;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x0014[0x3B4 - 0x14];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x03B8[0x3F8 - 0x3B8];
    /* 0x03F8 */ u8 unk_0x3F8; /* animation timer */
    /* 0x03F9 */ u8 unk_0x3F9; /* animation step */
    /* 0x03FA */ u8 unk_0x3FA; /* time without a button press */
    /* 0x03FB */ u8 unk_0x3FB;
    /* 0x03FC */ u8 unk_0x3FC; /* button presses, or the timer of type 2 */
    /* 0x03FD */ u8 unk_0x3FD; /* animation frame */
    /* 0x03FE */ u8 unk_0x03FE[0xBEC - 0x3FE];
    /* 0x0BEC */ void* unk_0xBEC;
    /* 0x0BF0 */ u8 unk_0x0BF0[0xCD4 - 0xBF0];
    /* 0x0CD4 */ Vec3f unk_0xCD4; /* position to return to */
    /* 0x0CE0 */ s32 unk_0xCE0;
    /* 0x0CE4 */ s32 unk_0xCE4; /* layer to return to */
    /* 0x0CE8 */ u8 unk_0xCE8;
    /* 0x0CE9 */ u8 unk_0x0CE9[0x1178 - 0xCE9];
    /* 0x1178 */ s32 unk_0x1178; /* type */
    /* 0x117C */ u8 unk_0x117C[0x124D - 0x117C];
    /* 0x124D */ u8 unk_0x124D;
} UnkPlayer;

extern void* lbl_8053AAF8; /* global instance */

s32 fn_80138A30(void* arg0);                  /* number of players */
u8 fn_80240808(UnkPlayer* player);            /* has a leader */
s32 fn_8024189C(UnkPlayer* player);
u32 fn_80246D1C(UnkPlayer* player, u32 mask); /* pressed buttons */
u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */
void fn_8027EB04(UnkPlayer* player);
void fn_80290D58(UnkPlayer* player);
void fn_80290E90(UnkPlayer* player);
u8 fn_80303750(s32 playerId);
void fn_8030BD3C(void* arg0, s32 playerId);

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

/* next animation step every `duration` frames */
static inline void UnkPlayer_stepAnimation(UnkPlayer* self, u8 duration) {
    self->unk_0x3F8++;
    if (self->unk_0x3F8 >= duration) {
        self->unk_0x3F8 = 0;
        self->unk_0x3F9++;
    }
}
