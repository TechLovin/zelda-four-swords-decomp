// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkVec2_80226AE0 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkVec2_80226AE0; /* size = 0x8 */

typedef struct UnkRect_80226AE0 {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect_80226AE0; /* size = 0x10 */

typedef struct UnkStruct_802D6A9C {
    /* 0x00 */ u8 unk_0x0[0xCC];
    /* 0xCC */ UnkRect_80226AE0 unk_0xCC; // layers 0-7
    /* 0xDC */ UnkRect_80226AE0 unk_0xDC; // layers 8 and up
} UnkStruct_802D6A9C;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const u16 lbl_8046C528[3][5][4]; // 4x4 tiles, the last row is unused
extern const u16 lbl_8046C5A0[][5][4];

UnkStruct_802D6A9C* fn_802D6A9C(void);
void fn_802D782C(void* self, u8 value);
void fn_802F9974(void* self, s32 layer, s32 index, u16 tile);

// Index of the tile below, in the next screen at the edge of this one.
static inline s32 getBelowIndex(s32 index) {
    s32 below = index + 0x10;

    if ((index & 0x100) != (below & 0x100)) {
        below = index + 0x110;
    }
    return below;
}

static inline void setTile(s32 layer, s32 index, u16 tile) {
    fn_802D782C(fn_802D6A9C(), 1);
    fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, tile);
}

// Writes a block of 4x4 tiles.
static inline void setTileBlock(s32 layer, s32 index, const u16 (*tiles)[4]) {
    s32 row;
    s32 column;
    s32 tileIndex;

    for (row = 0; row < 4; row++) {
        tileIndex = index;
        for (column = 0; column < 4; column++) {
            setTile(layer, tileIndex, tiles[row][column]);
            tileIndex++;
            if ((tileIndex & 0xF) == 0) {
                tileIndex += 0xF0;
            }
        }
        index = getBelowIndex(index);
    }
}

void fn_8029D8F0(void* self, UnkVec2_80226AE0* pos, u32 layer, s32 layerOffset, s32 type) {
    UnkStruct_802D6A9C* scene = fn_802D6A9C();
    UnkRect_80226AE0 rect = (s32)(layer & 0xFE) < 8 ? scene->unk_0xCC : scene->unk_0xDC;
    s32 x = pos->x - rect.left;
    s32 y = pos->y - rect.top;
    s32 i;
    s32 start;
    s32 index;
    s32 tileIndex;
    s32 row;
    s32 column;

    if (x < 0) {
        x = 0;
    } else if (x >= 0x200) {
        x = 0x1FF;
    }
    if (y < 0) {
        y = 0;
    } else if (y >= 0x200) {
        y = 0x1FF;
    }
    x -= 0x10;
    y -= 0x30;
    index = ((y & 0x100) << 1) | (x & 0x100) | (y & 0xF0) | ((x >> 4) & 0xF);
    start = index;

    for (row = 0; row < 4; row++) {
        tileIndex = index;
        for (column = 0; column < 4; column++) {
            setTile(layer + layerOffset, tileIndex, lbl_8046C5A0[type][row][column]);
            tileIndex++;
            if ((tileIndex & 0xF) == 0) {
                tileIndex += 0xF0;
            }
        }
        index = getBelowIndex(index);
    }

    index = getBelowIndex(start);
    for (i = 0; i < 4; i++) {
        tileIndex = index;
        for (column = 0; column < 4; column++) {
            setTile(layer, tileIndex, lbl_8046C528[type][i][column]);
            tileIndex++;
            if ((tileIndex & 0xF) == 0) {
                tileIndex += 0xF0;
            }
        }
        index = getBelowIndex(index);
    }
}
