// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkTileLayers {
    /* 0x00 */ u8 unk_0x00[0x28];
    /* 0x28 */ u16* layers[8];
} UnkTileLayers;

typedef struct UnkStruct_8053AB10 {
    u8 unk_0x00[0x20];
    UnkTileLayers* unk_0x20;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;

void fn_802F9974(UnkTileLayers* self, s32 layer, s32 index, u16 tile);

