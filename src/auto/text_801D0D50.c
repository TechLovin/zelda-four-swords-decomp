/* Functions from 0x801D0D50 to 0x801D0DD4, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct Actor {
    /* 0x000 */ u8 unk_0x0[0x1AC];
    /* 0x1AC */ Vec3f unk_0x1AC[1]; // target positions, count unknown
} Actor;

static inline f32 square(f32 x) {
    return x * x;
}

u8 fn_801D0D50(Actor* actor, s32 index, const Vec3f* pos, f32 radius) {
    const Vec3f* target = &actor->unk_0x1AC[index];
    f32 dx = target->x - pos->x;
    f32 dy = target->y - pos->y;
    u8 result = FALSE;

    if (dx * dx + dy * dy <= radius * radius) {
        result = TRUE;
    }
    return result;
}

f32 fn_801D0DA0(Actor* actor, s32 index, const Vec3f* pos) {
    const Vec3f* target = &actor->unk_0x1AC[index];
    f32 dx = target->x - pos->x;
    f32 dy = target->y - pos->y;

    return dx * dx + dy * dy;
}

