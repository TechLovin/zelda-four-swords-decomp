// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ void* unk_0x04;
    /* 0x08 */ u8 unk_0x08[0x4];
    /* 0x0C */ Vec3f mPos;
} UnkActor;

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    dst->z = z;
    *(__vec2x32float__*)&dst->x = xy;
}

#pragma exceptions on
extern const f32 lbl_8053C9F4;
extern const f32 lbl_8053C9F8;
void fn_8013CC50(void* self, Vec3f* pos, s32 id, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, f32 scale);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
void fn_80121FA8(UnkActor* actor) {
    Vec3f pos;

    Vec3f_copy(&pos, &actor->mPos);
    pos.y += lbl_8053C9F4;
    fn_8013CC50(actor->unk_0x04, &pos, 0x33A, 0, 0, 0, 0, 1, lbl_8053C9F8);
    fn_801F0E34(actor, 0x400ED, 0);
}
