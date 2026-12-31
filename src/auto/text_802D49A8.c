/* Functions from 0x802D49A8 to 0x802D4CCC, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8053AAF8_04_0C_2948 {
    /* 0x00 */ u16 mTileIndices[64];
} UnkStruct_8053AAF8_04_0C_2948; /* size = 0x80 */

typedef struct UnkStruct_8053AAF8_04_0C {
    /* 0x0000 */ u8 pad_0x0000[0x2948];
    /* 0x2948 */ UnkStruct_8053AAF8_04_0C_2948 unk_0x2948[8]; /* one per layer, the count is a guess */
} UnkStruct_8053AAF8_04_0C; /* the rest isn't known yet */

typedef struct UnkStruct_8053AAF8_04 {
    /* 0x00 */ u8 pad_0x00[0xC];
    /* 0x0C */ UnkStruct_8053AAF8_04_0C* unk_0x0C;
} UnkStruct_8053AAF8_04;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 pad_0x00[0x4];
    /* 0x04 */ UnkStruct_8053AAF8_04* unk_0x04;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

static inline s32 getLayerIndex(s32 layer) {
    return layer < 8 ? 0 : layer - 7;
}

static inline u16 getTileIndex(UnkStruct_8053AAF8_04_0C* self, s32 layerIndex, s32 i) {
    return self->unk_0x2948[layerIndex].mTileIndices[i];
}

s32 fn_802D4C10(void* self, s32 layer, u16 index) {
    s32 layerIndex = getLayerIndex(layer);
    s32 i;

    for (i = 0; i < 64; i++) {
        if (index == getTileIndex(lbl_8053AAF8->unk_0x04->unk_0x0C, layerIndex, i)) {
            return i;
        }
    }
    return -1;
}
