/* Functions from 0x802F9908 to 0x802F99DC, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkTileLayers {
    /* 0x00 */ u8 unk_0x00[0x28];
    /* 0x28 */ u16* layers[8];
} UnkTileLayers;

s32 fn_802F9908(UnkTileLayers* self, s32 layer, s32 index) {
    u16 tile;

    if (layer >= 0 && layer < 4) {
        tile = self->layers[layer][index];
    } else if (layer >= 4 && layer < 8) {
        tile = self->layers[layer][index];
    } else {
        tile = self->layers[layer][index];
    }
    return tile;
}

void fn_802F9974(UnkTileLayers* self, s32 layer, s32 index, u16 tile) {
    if (layer >= 0 && layer < 4) {
        self->layers[layer][index] = tile;
    } else if (layer >= 4 && layer < 8) {
        self->layers[layer][index] = tile;
    } else {
        self->layers[layer][index] = tile;
    }
}

