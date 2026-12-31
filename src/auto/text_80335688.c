// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPos {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkPos;

typedef struct UnkActor_80335688 {
    /* 0x000 */ u8 unk_0x0[0x230];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x28];
    /* 0x25C */ s32 mTimer;
} UnkActor_80335688;

u16 fn_8022461C(UnkPos* pos, s32 layer); /* the tile type at a position */
