// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor {
    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ Vec3f unk_0x8; /* position */
    /* 0x0014 */ u8 unk_0x14[0x2F4 - 0x14];
    /* 0x02F4 */ Vec3f unk_0x2F4;
    /* 0x0300 */ u8 unk_0x300[0x3DC - 0x300];
    /* 0x03DC */ s32 unk_0x3DC; /* direction */
    /* 0x03E0 */ u8 unk_0x3E0[0x3FC - 0x3E0];
    /* 0x03FC */ u8 unk_0x3FC; /* frame counter */
    /* 0x03FD */ u8 unk_0x3FD; /* animation frame */
} UnkActor;

extern const Vec3f lbl_8046B490[4 * 5]; /* offsets, 5 frames per direction */

u8 fn_80251AEC(UnkActor* self, s32 state); /* requests a state change */
u8 fn_8025EB18(UnkActor* self);
void fn_80268B3C(UnkActor* self);

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}
