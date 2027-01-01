// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct UnkVec2_80226AE0 {
    f32 x;
    f32 y;
};

struct UnkScene;

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x128];
    /* 0x128 */ s32 unk_0x128; // area
    /* 0x12C */ s32 unk_0x12C; // room
};

struct UnkStruct_8053AAF8 {
    u8 unk_0x00[0x7F];
    u8 unk_0x7F;
};

struct UnkStruct_8053AB10 {
    u8 unk_0x00[0x20];
    void* unk_0x20;
};

/* tile tables */
struct UnkStruct_8046AAB0 {
    /* 0x00 */ u16 unk_0x00[12];
    /* 0x18 */ u16 unk_0x18[10];
    /* 0x2C */ u16 unk_0x2C[6];
    /* 0x38 */ u16 unk_0x38[14];
    /* 0x54 */ u16 unk_0x54[14];
    /* 0x70 */ u16 unk_0x70[6];
};

extern "C" {
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const UnkStruct_8046AAB0 lbl_8046AAB0;

UnkScene* fn_802D6A9C(void);
s32 fn_802F9908(void* arg0, s32 layer, s32 index);
s32 fn_802252F4(UnkVec2_80226AE0* pos, s32 layer);
}

struct UnkBox {
    UnkVec2_80226AE0 min;
    UnkVec2_80226AE0 max;

    UnkBox(const UnkBox& other) : min(other.min), max(other.max) {}

    bool contains(const UnkVec2_80226AE0& pos) const {
        return pos.x >= min.x && pos.y >= min.y && pos.x < max.x && pos.y < max.y;
    }

    int getTileIndex(const UnkVec2_80226AE0& pos) const {
        int x = pos.x - min.x;
        int y = pos.y - min.y;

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
        return ((y & 0x100) << 1) | (x & 0x100) | (y & 0xF0) | ((x >> 4) & 0xF);
    }
};

struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x4];
    /* 0x00004 */ s32 unk_0x4;
    /* 0x00008 */ s32 unk_0x8;
    /* 0x0000C */ u8 unk_0xC[0xC0];
    /* 0x000CC */ UnkBox unk_0xCC;
    /* 0x000DC */ UnkBox unk_0xDC;
    /* 0x000EC */ u8 unk_0xEC[0x130F3];
    /* 0x131DF */ u8 unk_0x131DF[0x10];

    const UnkBox& getLayerBox(int layer) const { return layer < 8 ? unk_0xCC : unk_0xDC; }
};

static inline u16 getTile(UnkScene* self, const UnkVec2_80226AE0& pos, int layer) {
    UnkBox rect(self->getLayerBox(layer));

    if (!rect.contains(pos)) {
        return 0xF;
    }
    return fn_802F9908(lbl_8053AB10->unk_0x20, layer, rect.getTileIndex(pos)) & 0x3FF;
}

static inline u8 isLayerRemapped(int layer) {
    UnkScene* self = fn_802D6A9C();
    return self->unk_0x131DF[layer];
}

static inline s32 isInTable13(const u16* table, u16 tile) {
    s32 i;

    for (i = 0; i < 13; i++) {
        if (tile == table[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

static inline s32 isInTable5(const u16* table, u16 tile) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (tile == table[i]) {
            return TRUE;
        }
    }
    return FALSE;
}


