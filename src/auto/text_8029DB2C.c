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

static inline void setTile(s32 layer, s32 index, u16 tile) {
    fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, tile);
}

// Sets six tiles from top to bottom, going on in the next screen at the edge of this one.
static inline void setTileColumn(s32 layer, s32 index, s32 tile0, s32 tile1, s32 tile2, s32 tile3, u16 tile4,
                                 u16 tile5) {
    s32 index1;
    s32 index2;
    s32 index3;
    s32 index4;
    s32 index5;

    setTile(layer, index, tile0);
    index1 = index + 0x10;
    if ((index & 0x100) != (index1 & 0x100)) {
        index1 = index + 0x110;
    }
    setTile(layer, index1, tile1);
    index2 = index1 + 0x10;
    if ((index1 & 0x100) != (index2 & 0x100)) {
        index2 = index1 + 0x110;
    }
    setTile(layer, index2, tile2);
    index3 = index2 + 0x10;
    if ((index2 & 0x100) != (index3 & 0x100)) {
        index3 = index2 + 0x110;
    }
    setTile(layer, index3, tile3);
    index4 = index3 + 0x10;
    if ((index3 & 0x100) != (index4 & 0x100)) {
        index4 = index3 + 0x110;
    }
    setTile(layer, index4, tile4);
    index5 = index4 + 0x10;
    if ((index4 & 0x100) != (index5 & 0x100)) {
        index5 = index4 + 0x110;
    }
    setTile(layer, index5, tile5);
}

void fn_8029DB2C(void* self, u32 layer, s32 index, s32 vertical, s32 tile0, s32 tile1, s32 tile2, s32 tile3, u16 tile4, u16 tile5) {
    if (vertical == 0) {
        setTile(layer, index, tile0);
        index++;
        if ((index & 0xF) == 0) {
            index += 0xF0;
        }
        setTile(layer, index, tile1);
        index++;
        if ((index & 0xF) == 0) {
            index += 0xF0;
        }
        setTile(layer, index, tile2);
        index++;
        if ((index & 0xF) == 0) {
            index += 0xF0;
        }
        setTile(layer, index, tile3);
        index++;
        if ((index & 0xF) == 0) {
            index += 0xF0;
        }
        setTile(layer, index, tile4);
        index++;
        if ((index & 0xF) == 0) {
            index += 0xF0;
        }
        setTile(layer, index, tile5);
    } else {
        setTileColumn(layer, index, tile0, tile1, tile2, tile3, tile4, tile5);
    }
}
