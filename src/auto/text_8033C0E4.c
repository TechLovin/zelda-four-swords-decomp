// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor_8033C0E4 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x34];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0xD4];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x113];
    /* 0x230 */ s32 mTimer;
} UnkActor_8033C0E4;

extern const f64 lbl_80542160; /* 0.1 */
extern const f32 lbl_80542168; /* 0.0f */
extern const f32 lbl_8054216C;

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_8022CA6C(s32 index, s32 arg1, u8 arg2);
void fn_80230498(s32 index, const Vec3f* pos, s32 arg2, u8 alpha, s32 arg4, s32 arg5, s32 arg6);
u8 fn_80230534(s32 index);
void fn_80230BF4(s32 index, s32 value);
void fn_80231368(void);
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
