// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPos {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkPos;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x264];
    /* 0x264 */ BOOL unk_0x264; /* set over tile types 0x10-0x17, blocks the special tiles */
} UnkActor;

typedef struct UnkScene {
    /* 0x000 */ u8 unk_0x0[0x170];
    /* 0x170 */ u8 unk_0x170;
    /* 0x171 */ u8 unk_0x171;
} UnkScene;

u16 fn_8022461C(UnkPos* pos, s32 layer); /* the tile type at a position */
u16 fn_80226850(UnkPos* pos, s32 layer); /* the tile at a position */
UnkScene* fn_802D6A9C(void);
