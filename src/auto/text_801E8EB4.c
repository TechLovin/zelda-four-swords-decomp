/* Functions from 0x801E8EB4 to 0x801E8EE8, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec2f {
    f32 x;
    f32 y;
} Vec2f;

typedef struct UnkActor_801E8EB4 {
    /* 0x000 */ u8 unk_0x000[0x2A8];
    /* 0x2A8 */ s32 unk_0x2A8; /* bit n set: unk_0x2B0[n] is valid */
    /* 0x2AC */ u8 unk_0x2AC[0x2B0 - 0x2AC];
    /* 0x2B0 */ Vec2f unk_0x2B0[4]; /* real length unknown */
} UnkActor_801E8EB4;

static inline void setVec2f(Vec2f* vec, f32 x, f32 y) {
    vec->x = x;
    vec->y = y;
}

void fn_801E8EB4(UnkActor_801E8EB4* __restrict self, u8 index, s32 unused, const Vec2f* __restrict pos) {
    self->unk_0x2A8 |= 1 << index;
    self->unk_0x2B0[index].x = pos->x;
    self->unk_0x2B0[index].y = pos->y;
}
