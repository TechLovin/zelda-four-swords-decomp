// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkStruct_801B2000 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0x8];
    /* 0x010 */ f32 unk_0x010;
    /* 0x014 */ u8 unk_0x014[0x244];
    /* 0x258 */ u8 unk_0x258;
    /* 0x259 */ u8 unk_0x259[0x2F];
    /* 0x288 */ Vec3f unk_0x288[4]; /* one position per player */
} UnkStruct_801B2000;

extern const f32 lbl_8053E8E0; /* 1.0f */
extern const f32 lbl_8053E908; /* 0.3f */

void fn_801F71A4(f32* value, f32 target, f32 scale, f32 maxStep);
s32 fn_802303FC(s32 index, const Vec3f* pos, u8 arg2);
void fn_80230498(s32 index, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void fn_80230BF4(s32 index, s32 value);
s32 fn_8023DE58(s32 player);
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8023F264(s32 player);

static inline s32 UnkStruct_801B2000_GetUnk4(UnkStruct_801B2000* self) {
    return self->unk_0x004;
}

static inline f32 fabsf(f32 x) {
    return (f32)__fabs(x);
}

