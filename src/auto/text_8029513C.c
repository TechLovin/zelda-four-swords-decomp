// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0000[0x4];
    /* 0x0004 */ s32 unk_0x0004; /* player number */
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x0014[0x344 - 0x14];
    /* 0x0344 */ Vec3f mVelocity;
    /* 0x0350 */ u8 unk_0x0350[0x3FC - 0x350];
    /* 0x03FC */ u8 unk_0x03FC; /* timer */
    /* 0x03FD */ u8 unk_0x03FD[0xCE0 - 0x3FD];
    /* 0x0CE0 */ s32 unk_0x0CE0;
    /* 0x0CE4 */ s32 unk_0x0CE4;
    /* 0x0CE8 */ u8 unk_0x0CE8[0x124D - 0xCE8];
    /* 0x124D */ u8 unk_0x124D;
} UnkPlayer;

extern const f32 lbl_805405B4;
extern const f32 lbl_8054060C;
extern const f32 lbl_80540618;

u8 fn_80240670(UnkPlayer* player);
void fn_80241454(UnkPlayer* player, s8 arg1);
s32 fn_8024189C(UnkPlayer* player);
u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */
u8 fn_80303750(s32 player);

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}
