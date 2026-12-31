// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f_801EA75C {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f_801EA75C;

typedef struct Vec3f_801EA75C {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f_801EA75C;

typedef struct UnkActor_801EA75C {
    /* 0x00 */ u8 pad_0x00[0x94];
    /* 0x94 */ u16 unk_0x94;
} UnkActor_801EA75C;

typedef struct UnkEntry_801EA75C {
    /* 0x0 */ UnkActor_801EA75C* actor;
    /* 0x4 */ u8 type;
    /* 0x8 */ s32 unk_0x8;
} UnkEntry_801EA75C;

typedef struct UnkList_801EA75C {
    /* 0x00 */ UnkEntry_801EA75C entries[8];
    /* 0x60 */ s32 count;
} UnkList_801EA75C;

extern const f32 lbl_8053F660;

void fn_801E8EB4(UnkActor_801EA75C* actor, s32 arg1, s32 layer, const Vec2f_801EA75C* pos);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f_801EA75C* pos, s32 params, s32 arg5, s32 arg6);
