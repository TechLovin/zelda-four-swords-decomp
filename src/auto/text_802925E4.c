// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

/* Partial player layout: only the fields used here */
typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x3B4 - 0x14];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x3B8[0x3F8 - 0x3B8];
    /* 0x03F8 */ u8 unk_0x3F8; /* frame counter */
    /* 0x03F9 */ u8 unk_0x3F9;
    /* 0x03FA */ u8 unk_0x3FA[0xBEC - 0x3FA];
    /* 0x0BEC */ void* unk_0xBEC;
    /* 0x0BF0 */ u8 unk_0xBF0[0xCB0 - 0xBF0];
    /* 0x0CB0 */ Vec3f unk_0xCB0;
    /* 0x0CBC */ u8 unk_0xCBC[0xCD4 - 0xCBC];
    /* 0x0CD4 */ Vec3f unk_0xCD4;
    /* 0x0CE0 */ u8 unk_0xCE0[0xCE4 - 0xCE0];
    /* 0x0CE4 */ s32 unk_0xCE4;
    /* 0x0CE8 */ u8 unk_0xCE8[0x124D - 0xCE8];
    /* 0x124D */ u8 unk_0x124D;
} UnkPlayer;

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */
void fn_8030BD3C(void* arg0, s32 arg1);

extern const f32 lbl_80540600;

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}
