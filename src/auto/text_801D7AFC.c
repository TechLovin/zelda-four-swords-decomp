// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkActor_801D7AFC {
    /* 0x000 */ u8 pad_0x0[0x4];
    /* 0x004 */ s32 unk_0x4;
    /* 0x008 */ u8 pad_0x8[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 pad_0x18[0x54 - 0x18];
    /* 0x054 */ Vec3f unk_0x54;
    /* 0x060 */ u8 pad_0x60[0x198 - 0x60];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 pad_0x19C[0x280 - 0x19C];
    /* 0x280 */ s32 unk_0x280;
} UnkActor_801D7AFC;

extern f32 lbl_80539D44[]; // __float_epsilon
extern const f32 lbl_8053F1A0;

u8 fn_801CD2F8(s32 index);
s32 fn_803075AC(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, u8 arg4, s32 arg5, s32 arg6, u8 arg7, u8 arg8, u8 arg9);

static inline f32 Vec3f_LengthSq(const Vec3f* v) {
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline BOOL Vec3f_IsZero(const Vec3f* v) {
    return Vec3f_LengthSq(v) <= lbl_8053F1A0 * lbl_80539D44[0];
}
