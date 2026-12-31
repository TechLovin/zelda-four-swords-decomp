// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x344 - 0x14];
    /* 0x0344 */ Vec3f mVelocity;
    /* 0x0350 */ u8 unk_0x350[0x3FC - 0x350];
    /* 0x03FC */ u8 unk_0x3FC; /* frame counter */
    /* 0x03FD */ u8 unk_0x3FD; /* animation frame */
    /* 0x03FE */ u8 unk_0x3FE[0xB9C - 0x3FE];
    /* 0x0B9C */ u8 unk_0xB9C;
    /* 0x0B9D */ u8 unk_0xB9D[0x124D - 0xB9D];
    /* 0x124D */ u8 unk_0x124D;
} UnkActor;

extern const f32 lbl_805400C4; /* 0.0f */
extern const f32 lbl_80540104;
extern const f32 lbl_80540108;

u8 fn_8025197C(UnkActor* self, u8 arg1);
u8 fn_80251AEC(UnkActor* self, s32 state); /* requests a state change */
void fn_80268B3C(UnkActor* self);

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}
