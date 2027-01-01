// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x80];
    /* 0x080 */ UnkBox unk_0x080;
    /* 0x090 */ u8 unk_0x090[0x258 - 0x90];
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x268 - 0x25C];
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ u8 unk_0x26C[0x290 - 0x26C];
    /* 0x290 */ f32 unk_0x290;
} UnkActor;

extern UnkBox lbl_8050ADF8[4];
extern UnkBox lbl_8050AE38[5][2];
extern const f32 lbl_80542604;

u8 fn_801F2618(UnkActor* actor, Vec3f* normal, s32 arg2);
