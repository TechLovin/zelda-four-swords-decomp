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

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x90];
    /* 0x090 */ u32 mParams; /* four scene flags, 5 bits each from bit 7 */
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mFrame;
    /* 0x238 */ s32 mTimer;
} UnkActor;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* unk_0x24; /* camera */
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;

void fn_801F0D20(UnkActor* self, u32 soundId);
void fn_801F3668(UnkActor* self);
s32 fn_80230498(s32 index, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
u8 fn_80230534(s32 index);
u8 fn_8023077C(void);
void fn_80230FD0(s32 index, s32 arg1);
Vec3f* fn_8023E724(s32 player); /* the player's position */
void* fn_802D6A9C(void);
u8 fn_802D7F40(void* self, s32 flag);
void fn_802D7F84(void* self, s32 flag, u8 set);
u8 fn_8030C210(void* self, Vec3f* pos);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void startAnimation(UnkActor* self) {
    self->mState = 2;
    self->mFrame = 0;
    self->mTimer = 30;
}
