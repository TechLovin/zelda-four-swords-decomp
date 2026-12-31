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

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20; /* tile layers */
} UnkStruct_8053AB10;

typedef struct UnkActor_802F3FE4 {
    /* 0x000 */ u8 unk_0x000[0x90];
    /* 0x090 */ s32 unk_0x090; /* spawn parameters: first flag index */
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 mTileIndex;
} UnkActor_802F3FE4;

extern UnkStruct_8053AB10* lbl_8053AB10;

void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
void fn_80226CA8(s32 tile, s32 layer, Vec3f* pos);
void* fn_802D6A9C(void);
u8 fn_802D76A8(void* scene, s32 index);
s32 fn_802F9908(void* arg0, s32 layer, s32 index);
void fn_802F9974(void* arg0, s32 layer, s32 index, s32 tile);

