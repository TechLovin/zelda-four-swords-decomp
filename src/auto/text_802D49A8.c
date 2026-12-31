/* Functions from 0x802D49A8 to 0x802D4CCC, found by decomp-toolkit. */
#include "common.h"

#pragma cplusplus on

struct UnkScene {
    /* 0x0000 */ u8 pad_0x0000[0x1048];
    /* 0x1048 */ u64 unk_0x1048[10][10][8]; /* 4 bits per entry; the first dimension is a guess */
    /* 0x2948 */ u16 mTileIndices[8][64]; /* one row per layer, the layer count is a guess */

    u16 getTileIndex(s32 layerIndex, s32 i) const { return mTileIndices[layerIndex][i]; }
    void setTileIndex(s32 layerIndex, s32 i, u16 tileIndex) { mTileIndices[layerIndex][i] = tileIndex; }
}; /* the rest isn't known yet */

struct UnkStruct_8053AAF8_04 {
    /* 0x00 */ u8 pad_0x00[0xC];
    /* 0x0C */ UnkScene* mScene;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 pad_0x00[0x4];
    /* 0x04 */ UnkStruct_8053AAF8_04* unk_0x04;
};

struct UnkStruct_802D7544 {
    /* 0x00 */ u8 pad_0x00[0x14];
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ s32 unk_0x18;
}; /* the rest isn't known yet */

extern "C" UnkStruct_8053AAF8* lbl_8053AAF8;

static inline UnkScene* getScene() {
    return lbl_8053AAF8->unk_0x04->mScene;
}

/* fn_802D7AC4, inlined */
static inline u64 getNibbles(UnkStruct_802D7544* self, s32 layer) {
    if (layer < 8) {
        return getScene()->unk_0x1048[self->unk_0x18][self->unk_0x14][0];
    }
    return getScene()->unk_0x1048[self->unk_0x18][self->unk_0x14][layer - 7];
}

extern "C" BOOL fn_802D49A8(UnkStruct_802D7544* self, s32 layer, u16 tileIndex) {
    s32 layerIndex = layer < 8 ? 0 : layer - 7;
    s32 i;
    u64 mask;

    for (i = 0; i < 64; i++) {
        if (getScene()->getTileIndex(layerIndex, i) == 0) {
            getScene()->setTileIndex(layerIndex, i, tileIndex);
            break;
        }
    }
    mask = 1;
    while (TRUE) {
        if (i == 0) {
            break;
        }
        i--;
        mask <<= 1;
    }
    if (mask & getNibbles(self, layer)) {
        return TRUE;
    }
    return FALSE;
}

extern "C" BOOL fn_802D4ADC(UnkStruct_802D7544* self, s32 layer, u16 tileIndex) {
    s32 layerIndex = layer < 8 ? 0 : layer - 7;
    s32 i;

    for (i = 0; i < 64; i++) {
        if (tileIndex == getScene()->getTileIndex(layerIndex, i)) {
            u64 mask;

            if (i >= 64) {
                return FALSE;
            }
            mask = 1;
            while (TRUE) {
                if (i == 0) {
                    break;
                }
                i--;
                mask <<= 1;
            }
            if (mask & getNibbles(self, layer)) {
                return TRUE;
            }
            return FALSE;
        }
    }
    return FALSE;
}

extern "C" s32 fn_802D4C10(UnkStruct_802D7544* self, s32 layer, u16 index) {
    s32 layerIndex = layer < 8 ? 0 : layer - 7;
    s32 i;

    for (i = 0; i < 64; i++) {
        if (index == getScene()->getTileIndex(layerIndex, i)) {
            return i;
        }
    }
    return -1;
}
