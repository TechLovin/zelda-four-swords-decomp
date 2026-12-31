// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPos {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} UnkPos; /* size = 0xC */

typedef struct UnkActor_801E2F40 {
    /* 0x00 */ u8 unk_0x0[0x4];
    /* 0x04 */ s32 mLayer;
    /* 0x08 */ u8 unk_0x8[0x4];
    /* 0x0C */ UnkPos mPos;
} UnkActor_801E2F40;

u16 fn_8022461C(UnkPos* pos, s32 layer); /* the tile type at a position */

static inline BOOL UnkPos_CheckTileType(UnkPos* pos, s32 layer) {
    BOOL result = FALSE;

    switch (fn_8022461C(pos, layer)) {
        case 3:
        case 13:
        case 14:
            result = TRUE;
            break;
    }
    return result;
}

BOOL fn_801E2F40(UnkActor_801E2F40* self) {
    return UnkPos_CheckTileType(&self->mPos, self->mLayer);
}
