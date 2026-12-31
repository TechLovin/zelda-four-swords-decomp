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
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 unk_0x4; /* player index */
    /* 0x0008 */ Vec3f unk_0x8; /* position */
    /* 0x0014 */ u8 unk_0x14[0x344 - 0x14];
    /* 0x0344 */ Vec3f unk_0x344; /* velocity */
    /* 0x0350 */ u8 unk_0x350[0x124D - 0x350];
    /* 0x124D */ u8 unk_0x124D;
} UnkActor;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x0[0x82];
    /* 0x82 */ u8 unk_0x82; /* one bit per player */
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80540360; /* 0.0f */
extern const f32 lbl_80540398;
extern const f32 lbl_80540404;

u8 fn_80240808(UnkActor* self);            /* has a leader */
u8 fn_80251AEC(UnkActor* self, s32 state); /* requests a state change */

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}



void fn_8028434C(UnkActor* self) {
    Vec3f_add(&self->unk_0x8, &self->unk_0x344);
    self->unk_0x344.z -= lbl_80540398;
    if (self->unk_0x344.z < lbl_80540404) {
        self->unk_0x344.z = lbl_80540404;
    }
    if (self->unk_0x344.z < lbl_80540360 && self->unk_0x8.z <= lbl_80540360) {
        self->unk_0x8.z = lbl_80540360;
        self->unk_0x124D = 0;
        if (!(lbl_8053AAF8->unk_0x82 & (u8)(1 << self->unk_0x4)) && !fn_80240808(self)) {
            fn_80251AEC(self, 0);
        } else {
            fn_80251AEC(self, 0xC);
        }
    }
}
