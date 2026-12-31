// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkTileLayers UnkTileLayers;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ UnkTileLayers* unk_0x20;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;

void fn_802F9974(UnkTileLayers* self, s32 layer, s32 index, u16 tile);

// Tile indices run through blocks of 16x16 tiles: leaving a block continues in the neighbouring one.
static inline s32 getNextColumn(s32 index) {
    index++;
    if ((index & 0xF) == 0) {
        index += 0xF0;
    }
    return index;
}

static inline s32 getNextRow(s32 index) {
    s32 next = index + 0x10;

    if ((index & 0x100) != (next & 0x100)) {
        next += 0x100;
    }
    return next;
}

void fn_8029DD50(void* self, s32 layer, s32 index, s32 vertical, u16 tile0, u16 tile1, u16 tile2, u16 tile3) {
    if (vertical == 0) {
        fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, tile0);
        index = getNextColumn(index);
        fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, tile1);
        index = getNextColumn(index);
        fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, tile2);
        index = getNextColumn(index);
        fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, tile3);
    } else {
        fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, tile0);
        index = getNextRow(index);
        fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, tile1);
        index = getNextRow(index);
        fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, tile2);
        index = getNextRow(index);
        fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, tile3);
    }
}
