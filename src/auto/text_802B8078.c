// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkEffect UnkEffect;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x30];
    /* 0x30 */ void* unk_0x30;
} UnkStruct_8053AB10;

/* same actor as in text_802B7D1C.c */
typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x230 - 0x18];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x244 - 0x234];
    /* 0x244 */ s32 mTimer;
    /* 0x248 */ u8 unk_0x248[0x24C - 0x248];
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 unk_0x250[0x28C - 0x250];
    /* 0x28C */ Vec3f unk_0x28C; /* position outside, kept while it is on a layer >= 8 */
    /* 0x298 */ s32 mPlayer;     /* the player it follows */
    /* 0x29C */ s32 mPlayerLayer;
} UnkActor;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80540AB8; /* 32.0f */
extern const f32 lbl_80540ACC; /* 1.0f */
extern const f32 lbl_80540AD4; /* 16.0f */

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
u8 fn_8015F8FC(void* self, s32 layer, const Vec3f* pos, s32 type);
void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
s32 fn_8023DE58(s32 player);    /* the player's layer */
Vec3f* fn_8023E724(s32 player); /* the player's position */

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}
