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
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f unk_0x03C;
    /* 0x048 */ u8 unk_0x048[0x94 - 0x48];
    /* 0x094 */ u16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0x230 - 0x96];
    /* 0x230 */ u32 unk_0x230; // flags
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ u8 unk_0x24C[0x264 - 0x24C];
    /* 0x264 */ Vec3f unk_0x264;
};

struct SlotTable; // see text_80204638.c

extern "C" {
extern const u8 lbl_8053EFC0;

UnkScene* fn_802D6A9C(void);
u8 fn_801CD2F8(s32 index);
u8 fn_801F2618(UnkActor* actor, Vec3f* normal, s32 arg2);
SlotTable* fn_80204638(void);
u8 fn_802046FC(SlotTable* table, const Vec3f* prevPos, Vec3f* pos);
void fn_80204EB8(UnkActor* self);
}

// Same code as fn_8020609C
static inline bool isOutsideLayerBox(const UnkActor* self) {
    bool isOutside = false;

    if (self->unk_0x094 == 1 && !fn_801CD2F8(self->mLayer) &&
        !fn_802D6A9C()->getLayerBox(self->mLayer).isInside(self->mPos)) {
        isOutside = true;
    }
    return isOutside;
}

void fn_80204EB8(UnkActor* self) {
    if (!isOutsideLayerBox(self)) {
        switch (self->mState) {
            case 1:
            case 2:
            case 6:
            case 8:
                if (fn_802046FC(fn_80204638(), &self->unk_0x03C, &self->mPos) && (self->unk_0x230 & 0x1000)) {
                    fn_801F2618(self, &self->unk_0x264, lbl_8053EFC0);
                }
                break;
        }
    }
}
