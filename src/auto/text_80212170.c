// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_800FE3EC {
    /* 0x00 */ u8 unk_0x00[0xC8];
} UnkStruct_800FE3EC; // size 0xC8

typedef struct UnkStruct_80212170 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x218];
    /* 0x230 */ u32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x88];
    /* 0x2BC */ u8 unk_0x2BC;
    /* 0x2BD */ u8 unk_0x2BD[0x3];
    /* 0x2C0 */ UnkStruct_800FE3EC unk_0x2C0;
} UnkStruct_80212170;

static inline Vec3f* Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
    return dst;
}

s32 fn_800FE3EC(UnkStruct_800FE3EC* self, s32 arg1, const Vec3f* pos, s32 arg3);

void fn_80212170(UnkStruct_80212170* arg0) {
    if ((arg0->unk_0x230 & 0x8000) && arg0->unk_0x2BC != 0) {
        Vec3f pos;

        fn_800FE3EC(&arg0->unk_0x2C0, arg0->unk_0x2BC, Vec3f_copy(&pos, &arg0->mPos), arg0->unk_0x004);
    }
}
