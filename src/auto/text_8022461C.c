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

struct UnkStruct_8053AAF8 {
    u8 unk_0x00[0x7F];
    u8 unk_0x7F;
};

struct UnkStruct_8053AB10 {
    u8 unk_0x00[0x20];
    void* unk_0x20;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const u16 lbl_8046CB88[0x400];
extern const f32 lbl_8053FF50;

UnkScene* fn_802D6A9C(void);
s32 fn_802F9908(void* arg0, s32 layer, s32 index);
u16 fn_8022461C(const UnkVec2_80226AE0* pos, s32 layer);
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
    /* 0x0000C */ u8 unk_0xC[0x8];
    /* 0x00014 */ s32 unk_0x14;
    /* 0x00018 */ s32 unk_0x18;
    /* 0x0001C */ u8 unk_0x1C[0x44];
    /* 0x00060 */ u8 unk_0x60[10 * 10];
    /* 0x000C4 */ u8 unk_0xC4[0x8];
    /* 0x000CC */ UnkBox unk_0xCC;
    /* 0x000DC */ UnkBox unk_0xDC;
    /* 0x000EC */ u8 unk_0xEC[0x130F3];
    /* 0x131DF */ u8 unk_0x131DF[0x10];

    const UnkBox& getLayerBox(int layer) const { return layer < 8 ? unk_0xCC : unk_0xDC; }
    int getRoomInRow(int x) const { return *(fn_802D6A9C()->unk_0x60 + x + unk_0x18 * 10); }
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

static inline int getCurrentRoom() {
    return fn_802D6A9C()->getRoomInRow(fn_802D6A9C()->unk_0x14);
}

static inline int getTileAttribute(const UnkVec2_80226AE0* pos, int layer) {
    u16 attribute = lbl_8046CB88[getTile(fn_802D6A9C(), *pos, layer)];

    if (isLayerRemapped(layer)) {
        if (attribute == 0) {
            return 2;
        }
        if (attribute == 0x61) {
            return 0;
        }
        return attribute;
    } else if (attribute == 0xE && lbl_8053AAF8->unk_0x7F != 0 &&
               ((fn_802D6A9C()->unk_0x4 == 7 && fn_802D6A9C()->unk_0x8 == 2) ||
                (fn_802D6A9C()->unk_0x4 == 7 && fn_802D6A9C()->unk_0x8 == 3 &&
                 getCurrentRoom() == 0x10 &&
                 pos->y > lbl_8053FF50))) {
        return 0x51;
    }
    return attribute;
}

u16 fn_8022461C(const UnkVec2_80226AE0* pos, s32 layer) {
    u16 attribute = lbl_8046CB88[getTile(fn_802D6A9C(), *pos, layer)];

    if (isLayerRemapped(layer)) {
        if (attribute == 0) {
            return 2;
        }
        if (attribute == 0x61) {
            return 0;
        }
        return attribute;
    } else if (attribute == 0xE && lbl_8053AAF8->unk_0x7F != 0 &&
               ((fn_802D6A9C()->unk_0x4 == 7 && fn_802D6A9C()->unk_0x8 == 2) ||
                (fn_802D6A9C()->unk_0x4 == 7 && fn_802D6A9C()->unk_0x8 == 3 &&
                 getCurrentRoom() == 0x10 &&
                 pos->y > lbl_8053FF50))) {
        return 0x51;
    }
    return attribute;
}
