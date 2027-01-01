// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

/* same object as in text_801E1E08.c */
typedef struct UnkActor_8021FDB8 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ s32 unk_0x90;
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 unk_0x98; /* direction */
    /* 0x09C */ u8 unk_0x09C[0x280 - 0x9C];
    /* 0x280 */ s32 unk_0x280; /* animation frame */
    /* 0x284 */ u8 unk_0x284[0x2BC - 0x284];
    /* 0x2BC */ s32 mActorId; /* the actor held by this one */
} UnkActor_8021FDB8;

u8 fn_801E1D9C(UnkActor_8021FDB8* self);
void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); /* actor manager */

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}
