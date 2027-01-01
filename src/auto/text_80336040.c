// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor_80336040 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x24C - 0x18];
    /* 0x24C */ s32 mPlayer;
    /* 0x250 */ s32 mOtherPlayer;
    /* 0x254 */ u8 unk_0x254[0xC];
    /* 0x260 */ s32 mFrame;
    /* 0x264 */ s32 mOtherFrame;
    /* 0x268 */ u8 unk_0x268[0x4];
    /* 0x26C */ s32 mTimer;
    /* 0x270 */ s32 mSprite;
    /* 0x274 */ s32 mOtherSprite;
} UnkActor_80336040;

extern const Vec3f lbl_80471AE0[4][4]; /* offsets by direction and step */

s32 fn_80230CFC(s32 index); /* the player's direction */
void fn_80230498(s32 index, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);

static inline void Vec3f_set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

#pragma cplusplus on
static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}
#pragma cplusplus reset

