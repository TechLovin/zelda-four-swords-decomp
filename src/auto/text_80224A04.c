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

    s32 getTileIndex(const UnkVec2_80226AE0& pos) const {
        s32 x = pos.x - left;
        s32 y = pos.y - top;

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

struct UnkStruct_802D6A9C {
    /* 0x00000 */ u8 unk_0x0[0xCC];
    /* 0x000CC */ UnkRect_80226AE0 unk_0xCC;
    /* 0x000DC */ UnkRect_80226AE0 unk_0xDC;
    /* 0x000EC */ u8 unk_0xEC[0x13105];
    /* 0x131F1 */ u8 unk_0x131F1;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
};

extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;

UnkStruct_802D6A9C* fn_802D6A9C(void);
s32 fn_802F9908(void* arg0, s32 layer, s32 index);
s32 fn_80224A04(UnkVec2_80226AE0* pos, s32 layer);
}

static inline u16 getTile(UnkVec2_80226AE0* pos, int layer) {
    UnkStruct_802D6A9C* self = fn_802D6A9C();
    const UnkRect_80226AE0 rect = layer < 8 ? self->unk_0xCC : self->unk_0xDC;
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

s32 fn_80224A04(UnkVec2_80226AE0* pos, s32 layer) {
    u16 tile = getTile(pos, layer);

    if (layer < 8 && fn_802D6A9C()->unk_0x131F1 != 0 && (tile == 0x1B0 || tile == 0x1BB)) {
        return TRUE;
    }
    return FALSE;
}
