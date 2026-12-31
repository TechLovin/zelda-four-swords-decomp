// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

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

// Index of the tile to the right, in the next screen at the edge of this one.
static inline s32 getRightIndex(s32 index) {
    index++;
    if ((index & 0xF) == 0) {
        index += 0xF0;
    }
    return index;
}

// Sets two tiles side by side.
static inline void setTileRow(s32 layer, s32 index, s32 left, s32 right) {
    fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, left);
    index++;
    if ((index & 0xF) == 0) {
        index += 0xF0;
    }
    fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, right);
}

// Index of the tile below, in the next screen at the edge of this one.
static inline s32 getBelowIndex(s32 index) {
    s32 below = index + 0x10;

    if ((index & 0x100) != (below & 0x100)) {
        below = index + 0x110;
    }
    return below;
}

void fn_8029DF80(void* self, s32 index, s32 layer, s32 tile0, s32 tile1, s32 tile2, s32 tile3) {
    s32 pos = index;

    fn_802F9974(lbl_8053AB10->unk_0x20, layer, pos, tile0);
    pos = getRightIndex(pos);
    fn_802F9974(lbl_8053AB10->unk_0x20, layer, pos, tile1);
    pos = getBelowIndex(index);
    fn_802F9974(lbl_8053AB10->unk_0x20, layer, pos, tile2);
    pos = getRightIndex(pos);
    fn_802F9974(lbl_8053AB10->unk_0x20, layer, pos, tile3);
}
