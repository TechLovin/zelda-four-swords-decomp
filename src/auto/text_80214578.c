// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkEffect UnkEffect;

typedef struct UnkActor {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ s32 mLayer;
    /* 0x08 */ u8 unk_0x08[0x4];
    /* 0x0C */ Vec3f mPos;
    /* 0x18 */ u8 unk_0x18[0x98 - 0x18];
    /* 0x98 */ s32 mDirection;
} UnkActor;

typedef struct UnkState {
    /* 0x00 */ u8 unk_0x00[0x34];
    /* 0x34 */ UnkActor* mActor;
} UnkState;

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    dst->z = z;
    *(__vec2x32float__*)&dst->x = xy;
}

extern const f32 lbl_8053FBA4;
extern const f32 lbl_8053FBA8;
extern const f32 lbl_8053FBAC;
extern const f32 lbl_8053FBB0;
extern const f32 lbl_8053FBB4;
extern const f32 lbl_8053FBB8;

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
