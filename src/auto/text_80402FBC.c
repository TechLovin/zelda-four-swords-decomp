// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x1C4];
    /* 0x1C4 */ Vec3f unk_0x1C4[4]; // indexed by fn_8022F340(player)
    /* 0x1F4 */ u8 unk_0x1F4[0x236 - 0x1F4];
    /* 0x236 */ u8 unk_0x236; // bit per entry of unk_0x1C4 that has been set
} UnkStruct_80529DEC;

extern UnkStruct_80529DEC lbl_80529DEC;

s32 fn_8022F340(s32 index);

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void setBit(u8* flags, s32 bit) {
    *flags |= (u8)(1 << bit);
}

static inline void Vec3f_set(Vec3f* dst, f32 x, f32 y, f32 z) {
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

void fn_80402FBC(s32 player, const Vec3f* pos) {
    Vec3f copy;
    Vec3f value;
    s32 index = fn_8022F340(player);
    u8 bit;

    Vec3f_copy(&copy, pos);
    Vec3f_copy(&value, &copy);
    Vec3f_set(&lbl_80529DEC.unk_0x1C4[index], value.x, value.y, value.z);
    bit = 1 << fn_8022F340(player);
    lbl_80529DEC.unk_0x236 |= bit;
}
