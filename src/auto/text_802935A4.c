// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x3B4 - 0x14];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x3B8[0x3FC - 0x3B8];
    /* 0x03FC */ u8 unk_0x3FC; // frame counter, stops at 60
    /* 0x03FD */ u8 unk_0x3FD[0xCE0 - 0x3FD];
    /* 0x0CE0 */ s32 unk_0xCE0;
    /* 0x0CE4 */ s32 unk_0xCE4;
    /* 0x0CE8 */ u8 unk_0xCE8[0xCF0 - 0xCE8];
    /* 0x0CF0 */ u8 unk_0xCF0;
    /* 0x0CF1 */ u8 unk_0xCF1[0x124D - 0xCF1];
    /* 0x124D */ u8 unk_0x124D;
} UnkPlayer;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* unk_0x24; // camera
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_805405A8; // 16.0f
extern const f32 lbl_80540600;
extern const f32 lbl_80540614;
extern const f32 lbl_80540640; // 150.0f

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
u8 fn_80240670(UnkPlayer* player);
s32 fn_8024189C(UnkPlayer* player);
void fn_8024F0E8(UnkPlayer* player, s32 arg1);
u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */
u8 fn_8025F684(UnkPlayer* player);
u8 fn_80303750(s32 player);
void fn_803037D4(s32 index, s32 arg1);
u8 fn_8030C210(void* self, Vec3f* pos);

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}
