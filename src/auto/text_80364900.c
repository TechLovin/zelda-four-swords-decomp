/* Functions from 0x80364900 to 0x80364A88, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor_80364900 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x238 - 0x48];
    /* 0x238 */ s32 mState;
    /* 0x23C */ s32 mDirection;
    /* 0x240 */ u8 unk_0x240[0x25C - 0x240];
    /* 0x25C */ s32 mFrameTimer;
    /* 0x260 */ s32 mFrameDuration;
    /* 0x264 */ s32 mFrame;
    /* 0x268 */ s32 mFrameIndex;
    /* 0x26C */ s32 unk_0x26C; /* animation id */
} UnkActor_80364900;

extern const s32 lbl_80474A98[16];    /* frame durations */
extern const s32 lbl_80474AD8[2][16]; /* frames, by direction */
extern const f32 lbl_80542B0C;        /* 0.0f */
extern const f32 lbl_80542B54;
extern const f32 lbl_80542B8C;
extern const f32 lbl_80542BC4;
extern const f32 lbl_80542BC8;

static inline void Vec3f_add(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    *(__vec2x32float__*)&dst->x = *(__vec2x32float__*)&dst->x + *(const __vec2x32float__*)&src->x;
    dst->z += src->z;
}
