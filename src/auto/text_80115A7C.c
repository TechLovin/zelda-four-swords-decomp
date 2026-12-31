// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkAnim UnkAnim;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x270 - 0x18];
    /* 0x270 */ u8 mAnim[0x10]; /* UnkAnim */
    /* 0x280 */ s32 unk_0x280;
} UnkActor;

extern const f32 lbl_8053C6D0; /* 0.0f */
extern const f32 lbl_8053C6DC;
extern const f32 lbl_8053C6E0;

void fn_80115BC4(UnkActor* self, const Vec3f* pos, Vec3f* offset);
void fn_801D1C18(UnkAnim* anim);
s32 fn_80230498(s32 index, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void fn_8023DFF4(s32 player, const Vec3f* pos);
Vec3f* fn_8023E724(s32 player); /* the player's position */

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

static inline f32 square(f32 x) {
    return x * x;
}

static inline f32 fastSqrt(f32 x) {
    if (x > lbl_8053C6D0) {
        f32 guess = __frsqrte(x);
        x = guess * x;
    }
    return x;
}
