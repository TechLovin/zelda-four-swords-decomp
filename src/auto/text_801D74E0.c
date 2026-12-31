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

typedef struct UnkStruct_801D74E0 {
    /* 0x00 */ s32 mIds[16];
    /* 0x40 */ s32 mLayer;
    /* 0x44 */ s32 unk_0x44;
    /* 0x48 */ Vec3f mPos;
    /* 0x54 */ s16 unk_0x54;
    /* 0x56 */ s16 unk_0x56;
    /* 0x58 */ u8 unk_0x58;
    /* 0x5C */ f32 unk_0x5C;
    /* 0x60 */ f32 unk_0x60;
    /* 0x64 */ s32 unk_0x64;
} UnkStruct_801D74E0;

extern const f32 lbl_8053F150;
extern const f32 lbl_8053F16C;
extern const f32 lbl_8053F170;

u8 fn_801CD2F8(s32 layer);
void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
