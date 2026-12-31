// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const s32 lbl_8046C4C8[16]; /* 15 down to 0 */

s32 fn_802D4C10(void* self, s32 layer, u16 index);
void* fn_802D6A9C(void);
void fn_802D7BE8(void* self, s32 layer, s32 index, s32 value);
void fn_802F9974(void* self, s32 layer, s32 index, u16 tile);

static inline void setTilePair(s32 layer, s32 index, s32 upperTile, s32 lowerTile) {
    fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, lowerTile);
    if ((index & 0x100) != ((index - 0x10) & 0x100)) {
        index -= 0x110;
    } else {
        index -= 0x10;
    }
    fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, upperTile);
}

static inline void setSceneTileAttribute(void* scene, int layer, u16 index, u16 tile) {
    s32 slot = lbl_8046C4C8[(u32)fn_802D4C10(scene, layer, index) >> 2];

    switch (tile) {
        case 0:
        default:
            fn_802D7BE8(fn_802D6A9C(), layer, slot, 1);
            break;
        case 0x18:
        case 0x19:
        case 0x1A:
        case 0x1B:
        case 0x1C:
        case 0x1D:
        case 0x1E:
        case 0x1F:
            fn_802D7BE8(fn_802D6A9C(), layer, slot, tile - 0x16);
            break;
        case 0xA0:
        case 0xA1:
        case 0xA2:
        case 0xA3:
        case 0xFFF:
            fn_802D7BE8(fn_802D6A9C(), layer, slot, tile - 0x96);
            break;
    }
}

#pragma cplusplus on
static inline void moveTile(int layer, int index, u16 upperTile, u16 lowerTile) {
    fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, lowerTile);
    if ((index & 0x100) != ((index - 0x10) & 0x100)) {
        index -= 0x110;
    } else {
        index -= 0x10;
    }
    fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, upperTile);
}

static inline int getAttributeSlot(void* scene, int layer, u16 index) {
    u32 slot = fn_802D4C10(scene, layer, index);
    return lbl_8046C4C8[slot / 4];
}

static inline void updateTileAttribute(void* scene, int layer, u16 index, u16 tile) {
    int slot = getAttributeSlot(scene, layer, index);

    switch (tile) {
        case 0:
        default:
            fn_802D7BE8(fn_802D6A9C(), layer, slot, 1);
            return;
        case 0x18:
        case 0x19:
        case 0x1A:
        case 0x1B:
        case 0x1C:
        case 0x1D:
        case 0x1E:
        case 0x1F:
            fn_802D7BE8(fn_802D6A9C(), layer, slot, tile - 0x16);
            return;
        case 0xA0:
        case 0xA1:
        case 0xA2:
        case 0xA3:
        case 0xFFF:
            fn_802D7BE8(fn_802D6A9C(), layer, slot, tile - 0x96);
            return;
    }
}
#pragma cplusplus reset

static inline void setTileAttribute(s32 layer, s32 index, u16 tile) {
    s32 slot = lbl_8046C4C8[(u32)fn_802D4C10(fn_802D6A9C(), layer, index) >> 2];

    switch (tile) {
        case 0:
        default:
            fn_802D7BE8(fn_802D6A9C(), layer, slot, 1);
            break;
        case 0x18:
        case 0x19:
        case 0x1A:
        case 0x1B:
        case 0x1C:
        case 0x1D:
        case 0x1E:
        case 0x1F:
            fn_802D7BE8(fn_802D6A9C(), layer, slot, tile - 0x16);
            break;
        case 0xA0:
        case 0xA1:
        case 0xA2:
        case 0xA3:
        case 0xFFF:
            fn_802D7BE8(fn_802D6A9C(), layer, slot, tile - 0x96);
            break;
    }
}

#pragma cplusplus on
extern "C" void fn_8029EC84(void* unused, u32 index, u32 layer, s32 layerOffset, s32 upperTile, s32 lowerTile) {
    moveTile(layer + layerOffset, index, upperTile, lowerTile);
    updateTileAttribute(fn_802D6A9C(), layer, index, upperTile);
}
#pragma cplusplus reset
