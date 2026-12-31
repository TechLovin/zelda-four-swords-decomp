/* Functions from 0x80363F7C to 0x80363FFC, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor_80363F7C {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x24];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x214];
    /* 0x25C */ s32 mFrameTimer;
    /* 0x260 */ u8 unk_0x260[0x4];
    /* 0x264 */ s32 mFrame;
    /* 0x268 */ s32 mFrameIndex;
} UnkActor_80363F7C;

extern const s32 lbl_80474B88[6];
extern const s32 lbl_80474BA0[6];

static inline void Vec3f_add(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    *(__vec2x32float__*)&dst->x = *(__vec2x32float__*)&dst->x + *(const __vec2x32float__*)&src->x;
    dst->z += src->z;
}
