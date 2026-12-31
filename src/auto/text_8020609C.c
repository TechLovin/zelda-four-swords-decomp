// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

// JGeometry::TBox2<f32>
struct TBox2 {
    bool isInside(f32 x, f32 y) const { return x >= x0 && y >= y0 && x < x1 && y < y1; }
    bool isInside(const Vec3f& pos) const { return pos.x >= x0 && pos.y >= y0 && pos.x < x1 && pos.y < y1; }

    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
}; // size 0x10

struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ TBox2 unk_0xCC; // layers 0-7
    /* 0xDC */ TBox2 unk_0xDC; // layers 8 and up

    const TBox2& getLayerBox(int layer) const { return layer < 8 ? unk_0xCC : unk_0xDC; }
};

struct UnkActor {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ s32 mLayer;
    /* 0x08 */ u8 unk_0x08[0x4];
    /* 0x0C */ Vec3f mPos;
    /* 0x18 */ u8 unk_0x18[0x94 - 0x18];
    /* 0x94 */ u16 unk_0x94;
};

extern "C" {
UnkScene* fn_802D6A9C(void);
u8 fn_801CD2F8(s32 index);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" bool fn_8020609C(UnkActor* self) {
    bool isOutside = false;

    if (self->unk_0x94 == 1 && !fn_801CD2F8(self->mLayer)) {
        int layer = self->mLayer;

        if (!fn_802D6A9C()->getLayerBox(layer).isInside(self->mPos.x, self->mPos.y)) {
            isOutside = true;
        }
    }
    return isOutside;
}
#pragma cplusplus reset
