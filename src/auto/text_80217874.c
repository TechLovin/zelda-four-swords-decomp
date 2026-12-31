// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x5F4];
    /* 0x60C */ Vec3f unk_0x60C;
} UnkActor;

typedef struct UnkStruct_80217874 {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ JPABaseEmitter* unk_0x08;
    /* 0x0C */ JPABaseEmitter* unk_0x0C;
    /* 0x10 */ u8 unk_0x10[0x8];
    /* 0x18 */ UnkActor* mActor;
} UnkStruct_80217874;

extern f32 lbl_80539D44[]; // __float_epsilon
extern const f32 lbl_8053FC38; /* 1.0f */

u8 fn_8013CB44(JPABaseEmitter* emitter, const Vec3f* pos, s32 layer, s32 priority, u8 checkHeight);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

/* moves *value 1/steps of the way to target */
static inline void stepTowards(f32* value, f32 target, f32 steps) {
    if (steps < lbl_80539D44[0]) {
        *value = target;
    } else {
        *value += lbl_8053FC38 / steps * (target - *value);
    }
}

/* moves value 1/steps of the way to target */
static inline f32 approach(f32 value, f32 target, f32 steps) {
    if (steps < lbl_80539D44[0]) {
        return target;
    }
    return value + lbl_8053FC38 / steps * (target - value);
}

void fn_80217874(UnkStruct_80217874* self, f32 steps) {
    Vec3f pos;
    Vec3f target;

    Vec3f_copy(&pos, &self->mActor->mPos);
    Vec3f_copy(&target, &self->mActor->unk_0x60C);
    pos.x = approach(pos.x, target.x, steps);
    pos.y = approach(pos.y, target.y, steps);
    pos.z = approach(pos.z, target.z, steps);
    fn_8013CB44(self->unk_0x08, &pos, 1, 1, 1);
    fn_8013CB44(self->unk_0x0C, &pos, 1, 1, 1);
}
