// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkTarget_80113358 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ Vec3f mPos;
} UnkTarget_80113358;

typedef struct UnkActor_80113358 {
    /* 0x000 */ u8 unk_0x000[0x254];
    /* 0x254 */ Vec3f unk_0x254;
} UnkActor_80113358;

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

void* fn_801F856C(void);
s32 fn_801F7A08(void* manager, u32 type);
void* fn_801F666C(void* manager, s32 id);

#pragma push
#pragma peephole off
void fn_80113358(UnkActor_80113358* self) {
    s32 id = fn_801F7A08(fn_801F856C(), 'DMGL');
    UnkTarget_80113358* target = fn_801F666C(fn_801F856C(), id);

    if (target != NULL) {
        Vec3f_copy(&self->unk_0x254, &target->mPos);
    }
}
