// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_803768B0 {
    /* 0x000 */ u8 pad_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 pad_0x008[0x4];
    /* 0x00C */ f32 mPos[3];
    /* 0x018 */ u8 pad_0x018[0x11C - 0x18];
    /* 0x11C */ u8 unk_0x11C;
} UnkActor_803768B0;

s32 fn_80226850(f32* pos, s32 layer); /* the tile at a position */
void* fn_801F856C(void);
void* fn_801F9484(void* manager, s32 type, s32 layer, f32* pos, s32 params, s32 arg5, s32 arg6);

