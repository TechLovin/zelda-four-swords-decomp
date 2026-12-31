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

// Sets four tiles side by side, continuing in the next screen at the edge of this one.
static inline void setTileRow(s32 layer, s32 index, s32 tile0, s32 tile1, s32 tile2, s32 tile3) {
    fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, tile0);
    index++;
    if ((index & 0xF) == 0) {
        index += 0xF0;
    }
    fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, tile1);
    index++;
    if ((index & 0xF) == 0) {
        index += 0xF0;
    }
    fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, tile2);
    index++;
    if ((index & 0xF) == 0) {
        index += 0xF0;
    }
    fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, tile3);
}

void fn_8029DD50(void* self, u32 layer, s32 index, s32 vertical, s32 tile0, s32 tile1, s32 tile2, s32 tile3) {
    if (vertical == 0) {
        fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, tile0);
        index++;
        if ((index & 0xF) == 0) {
            index += 0xF0;
        }
        fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, tile1);
        index++;
        if ((index & 0xF) == 0) {
            index += 0xF0;
        }
        fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, tile2);
        index++;
        if ((index & 0xF) == 0) {
            index += 0xF0;
        }
        fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, tile3);
    } else {
        setTileColumn(layer, index, tile0, tile1, tile2, tile3);
    }
}
