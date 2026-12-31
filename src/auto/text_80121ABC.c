// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkActor_80121ABC {
    /* 0x000 */ u8 pad_0x0[0x11D];
    /* 0x11D */ u8 unk_0x11D;
} UnkActor_80121ABC;

struct UnkStruct_80121ABC;

typedef struct UnkVtable_80121ABC {
    /* 0x00 */ u8 pad_0x0[0x7C];
    /* 0x7C */ void (*unk_0x7C)(struct UnkStruct_80121ABC* self);
} UnkVtable_80121ABC;

typedef struct UnkStruct_80121ABC {
    /* 0x000 */ UnkVtable_80121ABC* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 pad_0x8[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 pad_0x18[0x332 - 0x18];
    /* 0x332 */ u8 unk_0x332;
    /* 0x333 */ u8 pad_0x333[0x360 - 0x333];
    /* 0x360 */ s32 count;
    /* 0x364 */ s32 ids[1]; // actor ids, real length unknown
} UnkStruct_80121ABC;

extern u8 lbl_8053AAA0;
extern const f32 lbl_8053C9B0;
extern const f32 lbl_8053C9BC;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F9484(void* manager, s32 type, s32 layer, Vec3f* pos, s32 params, s32 arg5, s32 arg6);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}
