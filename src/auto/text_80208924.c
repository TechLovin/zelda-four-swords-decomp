// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPos {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkPos;

typedef struct UnkActor_80208924 {
    /* 0x000 */ u8 pad_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 pad_0x8[0xC - 0x8];
    /* 0x00C */ UnkPos mPos;
    /* 0x014 */ u8 pad_0x14[0x346 - 0x14];
    /* 0x346 */ u16 mTileType;
    /* 0x348 */ u16 mTile;
} UnkActor_80208924;

u16 fn_8022461C(UnkPos* pos, s32 layer); /* the tile type at a position */
s32 fn_80226850(UnkPos* pos, s32 layer); /* the tile at a position */

void fn_80208924(UnkActor_80208924* self) {
    self->mTileType = fn_8022461C(&self->mPos, self->mLayer);
    self->mTile = fn_80226850(&self->mPos, self->mLayer);
}
