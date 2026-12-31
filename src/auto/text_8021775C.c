// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    /* 0x000 */ u8 unk_0x000[0x600];
    /* 0x600 */ Vec3f unk_0x600;
    /* 0x60C */ Vec3f unk_0x60C;
} UnkActor;

typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ JPABaseEmitter* mEmitter1;
    /* 0x14 */ JPABaseEmitter* mEmitter2;
    /* 0x18 */ UnkActor* mActor;
} UnkStruct_8021775C;

extern s32 lbl_80539D44[]; // __float_epsilon
#define FLT_EPSILON (*(f32*)lbl_80539D44)
extern const f32 lbl_8053FC38; // 1.0f

u8 fn_8013CB44(JPABaseEmitter* emitter, const Vec3f* pos, s32 layer, s32 priority, u8 checkHeight);

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void stepToward(f32* value, f32 target, f32 steps) {
    if (steps < lbl_80539D44[0]) {
        *value = target;
    } else {
        *value += lbl_8053FC38 / steps * (target - *value);
    }
}

static inline f32 approach(f32 from, f32 to, f32 steps) {
    if (steps < lbl_80539D44[0]) {
        return to;
    }
    return from + lbl_8053FC38 / steps * (to - from);
}

void fn_8021775C(UnkStruct_8021775C* self, f32 steps) {
    Vec3f pos;
    Vec3f target;

    Vec3f_copy(&pos, &self->mActor->unk_0x60C);
    Vec3f_copy(&target, &self->mActor->unk_0x600);
    stepToward(&pos.x, target.x, steps);
    stepToward(&pos.y, target.y, steps);
    stepToward(&pos.z, target.z, steps);
    fn_8013CB44(self->mEmitter1, &pos, 1, 1, 1);
    fn_8013CB44(self->mEmitter2, &pos, 1, 1, 1);
}
