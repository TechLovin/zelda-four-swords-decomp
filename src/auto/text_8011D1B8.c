// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor_8011D1B8 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x24 - 0x8];
    /* 0x024 */ Vec3f unk_0x24;
    /* 0x030 */ u8 unk_0x030[0x230 - 0x30];
    /* 0x230 */ u8 unk_0x230;
    /* 0x231 */ u8 unk_0x231[0x234 - 0x231];
    /* 0x234 */ s32 mState;
    /* 0x238 */ f32 unk_0x238;
    /* 0x23C */ f32 mSpeed; // speed of the camera's y
} UnkActor_8011D1B8;

typedef struct UnkClass_8011921C {
    /* 0x00 */ u8 unk_0x0;
    /* 0x01 */ u8 unk_0x1;
    /* 0x02 */ u8 unk_0x2;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ s32 unk_0x8; // frame
    /* 0x0C */ u8 unk_0x0C[0x4];
    /* 0x10 */ UnkActor_8011D1B8** mBegin;
    /* 0x14 */ UnkActor_8011D1B8** mEnd;
} UnkClass_8011921C;

extern void* lbl_8053AF80; /* sound manager */
extern const f32 lbl_8053C860; // 0.0f
extern const f32 lbl_8053C87C; // 1.0f
extern const f32 lbl_8053C8A0;

void fn_80118384(UnkClass_8011921C* self);
BOOL fn_801186B0(UnkClass_8011921C* self, s32 arg1);
/* first actor with that id from `first` on, mEnd if none */
UnkActor_8011D1B8** fn_8011871C(UnkClass_8011921C* self, UnkActor_8011D1B8** first, u32 id);
UnkClass_8011921C* fn_8011921C(void); /* returns a lazily constructed singleton */
void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkActor_8011D1B8* actor, u32 soundId, s32 arg2);
void fn_801F3668(UnkActor_8011D1B8* self);
void fn_80230498(s32 index, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void fn_80230BF4(s32 index, s32 value);
Vec3f* fn_8023E724(s32 player); /* the player's position */
void* fn_802D6A9C(void);
void fn_802D9CB0(void* self);
u8 fn_802DCD1C(void* self, s32* direction);
void fn_80458FF0(void* self, u32 soundId, u8 arg2, u8 arg3);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

