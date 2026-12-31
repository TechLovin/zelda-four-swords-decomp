// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 unk_0x10;
} AnimPlayer;

typedef struct UnkStruct_801E6A84 {
    /* 0x00 */ s32 mState;
    /* 0x04 */ s32 mTimer;
    /* 0x08 */ s32 unk_0x8;
    /* 0x0C */ u8 unk_0xC[4]; /* per player */
    /* 0x10 */ AnimPlayer mAnim;
} UnkStruct_801E6A84;

void fn_801D1C18(AnimPlayer* anim);
u8 fn_801D21F0(AnimPlayer* anim);
void fn_801E67C4(UnkStruct_801E6A84* self, s32 state);
s32 fn_80230498(s32 index, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
Vec3f* fn_8023E724(s32 player); /* the player's position */
