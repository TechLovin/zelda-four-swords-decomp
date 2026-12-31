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

struct UnkStruct_8053AB10 {
    u8 unk_0x00[0x20];
    void* unk_0x20;
};

extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const u16 lbl_8053FF4C[2];

UnkScene* fn_802D6A9C(void);
s32 fn_802F9908(void* arg0, s32 layer, s32 index);
s32 fn_80224E88(UnkVec2_80226AE0* pos, s32 layer);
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
    u8 unk_0x0[0xCC];
    UnkBox unk_0xCC;
    UnkBox unk_0xDC;

    const UnkBox& getLayerBox(int layer) const { return layer < 8 ? unk_0xCC : unk_0xDC; }
};

static inline u16 getTile(UnkScene* self, const UnkVec2_80226AE0& pos, int layer) {
    UnkBox rect(self->getLayerBox(layer));

    if (!rect.contains(pos)) {
        return 0xF;
    }
    return fn_802F9908(lbl_8053AB10->unk_0x20, layer, rect.getTileIndex(pos)) & 0x3FF;
}

static inline s32 isInTable(const u16* table, u16 tile) {
    s32 result = FALSE;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (tile == table[i]) {
            result = TRUE;
            break;
        }
    }
    return result;
}

s32 fn_80224E88(UnkVec2_80226AE0* pos, s32 layer) {
    return isInTable(lbl_8053FF4C, getTile((UnkScene*)fn_802D6A9C(), *pos, layer));
}
