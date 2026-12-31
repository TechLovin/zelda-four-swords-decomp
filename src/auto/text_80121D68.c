// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct PSVec3f {
    /* 0x0 */ __vec2x32float__ xy;
    /* 0x8 */ f32 z;
} PSVec3f;

typedef struct UnkStruct_800FE3EC {
    /* 0x00 */ u8 unk_0x00[0xC8];
} UnkStruct_800FE3EC;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x250];
    /* 0x268 */ UnkStruct_800FE3EC unk_0x268;
    /* 0x330 */ u8 unk_0x330[0x2C];
    /* 0x35C */ s32 unk_0x35C;
} UnkActor;

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

s32 fn_800FE3EC(UnkStruct_800FE3EC* self, s32 arg1, const Vec3f* pos, s32 arg3);

s32 fn_80121D68(UnkActor* actor) {
    Vec3f pos;

    Vec3f_copy(&pos, &actor->mPos);
    fn_800FE3EC(&actor->unk_0x268, actor->unk_0x35C, &pos, actor->unk_0x004);
    return 1;
}
