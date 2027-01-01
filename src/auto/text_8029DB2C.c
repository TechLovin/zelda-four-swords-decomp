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
    s32 below;
    s32 next;

    setTile(layer, index, tile0);
    below = index + 0x10;
    if ((index & 0x100) != (below & 0x100)) {
        below = index + 0x110;
    }
    setTile(layer, below, tile1);
    next = below + 0x10;
    if ((below & 0x100) != (next & 0x100)) {
        next = below + 0x110;
    }
    setTile(layer, next, tile2);
    below = next + 0x10;
    if ((next & 0x100) != (below & 0x100)) {
        below = next + 0x110;
    }
    setTile(layer, below, tile3);
    next = below + 0x10;
    if ((below & 0x100) != (next & 0x100)) {
        next = below + 0x110;
    }
    setTile(layer, next, tile4);
    below = next + 0x10;
    if ((next & 0x100) != (below & 0x100)) {
        below = next + 0x110;
    }
    setTile(layer, below, tile5);
}

void fn_8029DB2C(void* self, u32 layer, s32 index, s32 vertical, s32 tile0, s32 tile1, s32 tile2, s32 tile3, u16 tile4, u16 tile5) {
    if (vertical == 0) {
        int rowLayer = layer;

        setTile(rowLayer, index, tile0);
        index++;
        if ((index & 0xF) == 0) {
            index += 0xF0;
        }
        setTile(rowLayer, index, tile1);
        index++;
        if ((index & 0xF) == 0) {
            index += 0xF0;
        }
        setTile(rowLayer, index, tile2);
        index++;
        if ((index & 0xF) == 0) {
            index += 0xF0;
        }
        setTile(rowLayer, index, tile3);
        index++;
        if ((index & 0xF) == 0) {
            index += 0xF0;
        }
        setTile(rowLayer, index, tile4);
        index++;
        if ((index & 0xF) == 0) {
            index += 0xF0;
        }
        setTile(rowLayer, index, tile5);
    } else {
        s32 below;

        setTile(layer, index, tile0);
        below = index + 0x10;
        if ((index & 0x100) != (below & 0x100)) {
            below = index + 0x110;
        }
        setTile(layer, below, tile1);
        index = below + 0x10;
        if ((below & 0x100) != (index & 0x100)) {
            index = below + 0x110;
        }
        setTile(layer, index, tile2);
        below = index + 0x10;
        if ((index & 0x100) != (below & 0x100)) {
            below = index + 0x110;
        }
        setTile(layer, below, tile3);
        index = below + 0x10;
        if ((below & 0x100) != (index & 0x100)) {
            index = below + 0x110;
        }
        setTile(layer, index, tile4);
        below = index + 0x10;
        if ((index & 0x100) != (below & 0x100)) {
            below = index + 0x110;
        }
        setTile(layer, below, tile5);
    }
}
