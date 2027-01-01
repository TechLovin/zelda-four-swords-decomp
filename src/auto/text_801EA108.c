// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    f32 x;
    f32 y;
} Vec2f;

typedef struct SinCosEntry {
    f32 sin;
    f32 cos;
} SinCosEntry;

#define GXWGFifo (*(volatile f32*)0xCC008000)

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */

void fn_8005C24C(s32 type, s32 fmt, u16 count); /* GXBegin */

static inline f32 getSin(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 getCos(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline f32 rotateX(f32 x, f32 y, s16 angle) {
    return x * getCos(angle) - y * getSin(angle);
}

static inline f32 rotateY(f32 x, f32 y, s16 angle) {
    return x * getSin(angle) + y * getCos(angle);
}

static inline void GXPosition3f32(f32 x, f32 y, f32 z) {
    GXWGFifo = x;
    GXWGFifo = y;
    GXWGFifo = z;
}

static inline void GXTexCoord2f32(f32 s, f32 t) {
    GXWGFifo = s;
    GXWGFifo = t;
}
