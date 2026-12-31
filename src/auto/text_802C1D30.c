// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0x14];
    /* 0x14 */ s32 unk_0x14; // room column
    /* 0x18 */ s32 unk_0x18; // room row
} UnkScene;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x260];
    /* 0x260 */ Vec3f unk_0x260;
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ u8 unk_0x270[0x2AA - 0x270];
    /* 0x2AA */ u16 unk_0x2AA; // room: column << 8 | row
} UnkActor;

UnkScene* fn_802D6A9C(void);

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}
