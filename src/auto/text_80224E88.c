// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct UnkVec2_80226AE0 {
    f32 x;
    f32 y;
};

struct UnkRect_80226AE0 {
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;

    bool contains(const UnkVec2_80226AE0& pos) const {
        return pos.x >= left && pos.y >= top && pos.x < right && pos.y < bottom;
    }
};

struct UnkStruct_802D6A9C {
    u8 unk_0x0[0xCC];
    UnkRect_80226AE0 unk_0xCC;
    UnkRect_80226AE0 unk_0xDC;
};

struct UnkStruct_8053AB10 {
    u8 unk_0x00[0x20];
    void* unk_0x20;
};

extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const u16 lbl_8053FF4C[2];

UnkStruct_802D6A9C* fn_802D6A9C(void);
s32 fn_802F9908(void* arg0, s32 layer, s32 index);
s32 fn_80224E88(UnkVec2_80226AE0* pos, s32 layer);
}

static inline UnkRect_80226AE0 getLayerRect(s32 layer) {
    UnkStruct_802D6A9C* self = fn_802D6A9C();
    return layer < 8 ? self->unk_0xCC : self->unk_0xDC;
}

static inline u16 getTile(UnkVec2_80226AE0* pos, s32 layer) {
    UnkRect_80226AE0 rect = getLayerRect(layer);
    s32 x;
    s32 y;

    if (!rect.contains(*pos)) {
        return 0xF;
    }
    x = pos->x - rect.left;
    y = pos->y - rect.top;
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
    return fn_802F9908(lbl_8053AB10->unk_0x20, layer,
                       ((y & 0x100) << 1) | (x & 0x100) | (y & 0xF0) | ((x >> 4) & 0xF)) & 0x3FF;
}

static inline u16 getTile(UnkStruct_802D6A9C* self, UnkVec2_80226AE0* pos, s32 layer) {
    UnkRect_80226AE0 rect = layer < 8 ? self->unk_0xCC : self->unk_0xDC;
    s32 x;
    s32 y;

    if (!rect.contains(*pos)) {
        return 0xF;
    }
    x = pos->x - rect.left;
    y = pos->y - rect.top;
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
    return fn_802F9908(lbl_8053AB10->unk_0x20, layer,
                       ((y & 0x100) << 1) | (x & 0x100) | (y & 0xF0) | ((x >> 4) & 0xF)) & 0x3FF;
}

struct UnkBox {
    UnkVec2_80226AE0 min;
    UnkVec2_80226AE0 max;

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

struct UnkLayerBox : public UnkBox {};

struct UnkScene {
    u8 unk_0x0[0xCC];
    UnkLayerBox unk_0xCC;
    UnkLayerBox unk_0xDC;

    const UnkLayerBox& getLayerBox(int layer) const { return layer < 8 ? unk_0xCC : unk_0xDC; }
};

static inline u16 getTile(UnkScene* self, const UnkVec2_80226AE0& pos, int layer) {
    UnkLayerBox rect = self->getLayerBox(layer);

    bool inside = pos.x >= rect.min.x && pos.y >= rect.min.y && pos.x < rect.max.x && pos.y < rect.max.y;
    if (!inside) {
        return 0xF;
    }

    int x = pos.x - rect.min.x;
    int y = pos.y - rect.min.y;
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
    return fn_802F9908(lbl_8053AB10->unk_0x20, layer,
                       ((y & 0x100) << 1) | (x & 0x100) | (y & 0xF0) | ((x >> 4) & 0xF)) & 0x3FF;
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
