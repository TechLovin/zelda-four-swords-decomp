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
    /* 0x03B8 */ u8 unk_0x3B8[0x400 - 0x3B8];
    /* 0x0400 */ u8 unk_0x400;
    /* 0x0401 */ u8 unk_0x401[0x468 - 0x401];
    /* 0x0468 */ s32 unk_0x468;
    /* 0x046C */ u8 unk_0x46C[0xBD8 - 0x46C];
    /* 0x0BD8 */ s32 unk_0xBD8;
    /* 0x0BDC */ u8 unk_0xBDC;
    /* 0x0BDD */ u8 unk_0xBDD[0xBEC - 0xBDD];
    /* 0x0BEC */ void* unk_0xBEC;
    /* 0x0BF0 */ u8 unk_0xBF0[0xCBC - 0xBF0];
    /* 0x0CBC */ Vec3f unk_0xCBC;
    /* 0x0CC8 */ Vec3f unk_0xCC8;
    /* 0x0CD4 */ u8 unk_0xCD4[0xCE0 - 0xCD4];
    /* 0x0CE0 */ s32 unk_0xCE0;
    /* 0x0CE4 */ u8 unk_0xCE4[0xCE8 - 0xCE4];
    /* 0x0CE8 */ u8 unk_0xCE8;
    /* 0x0CE9 */ u8 unk_0xCE9[0xCEB - 0xCE9];
    /* 0x0CEB */ u8 unk_0xCEB;
    /* 0x0CEC */ u8 unk_0xCEC;
    /* 0x0CED */ u8 unk_0xCED;
    /* 0x0CEE */ u8 unk_0xCEE[0xCF4 - 0xCEE];
    /* 0x0CF4 */ s32 mState;
    /* 0x0CF8 */ s32 mPrevState;
    /* 0x0CFC */ u8 unk_0xCFC[0xD1C - 0xCFC];
    /* 0x0D1C */ Vec3f unk_0xD1C;
    /* 0x0D28 */ u8 unk_0xD28[0x11F0 - 0xD28];
    /* 0x11F0 */ s32 unk_0x11F0;
    /* 0x11F4 */ u8 unk_0x11F4[0x1216 - 0x11F4];
    /* 0x1216 */ u8 unk_0x1216;
} UnkPlayer;

u8 fn_80240D64(UnkPlayer* player);
void fn_80241454(UnkPlayer* player, s8 arg1);
u8 fn_80241E28(UnkPlayer* player, s32 id, const Vec3f* pos);
void fn_80248004(UnkPlayer* player, s32 arg1, u8 arg2);
void fn_80248604(UnkPlayer* player);
s32 fn_802486A0(UnkPlayer* player);
void fn_8024BAEC(UnkPlayer* player);
void fn_8030BD3C(void* arg0, s32 arg1);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}
