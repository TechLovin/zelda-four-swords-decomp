// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor_80157ED0 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x3C - 0x4];
    /* 0x03C */ Vec3f unk_0x03C;
    /* 0x048 */ u8 unk_0x048[0x280 - 0x48];
    /* 0x280 */ s32 unk_0x280; /* actor ID, -1 for none */
    /* 0x284 */ s32 unk_0x284; /* actor ID, -1 for none */
    /* 0x288 */ u8 unk_0x288[0x290 - 0x288];
    /* 0x290 */ s32 unk_0x290;
} UnkActor_80157ED0;

extern u8 lbl_804A00C8[]; /* vtable */
extern const f32 lbl_8053D378; /* 0.0f */
extern const f32 lbl_8053D39C; /* 5.0f */

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
void* dtor_801F593C(void* self, s16 flag);
void dtor_80084580(void* self);

static inline void Vec3f_set(Vec3f* dst, f32 x, f32 y, f32 z) {
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    f32 z = src->z;
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;

    dst->z = z;
    *(__vec2x32float__*)&dst->x = xy;
}
