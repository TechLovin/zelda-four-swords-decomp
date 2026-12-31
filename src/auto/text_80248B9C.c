// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

struct Vec2f {
    f32 x, y;
};

// JGeometry::TBox2<f32>
struct TBox2 {
    bool isInside(const Vec2f& pos) const { return pos.x >= x0 && pos.y >= y0 && pos.x < x1 && pos.y < y1; }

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

struct UnkPlayer {
    /* 0x000 */ u8 unk_0x000[0x8];
    /* 0x008 */ Vec2f mPos;
    /* 0x010 */ u8 unk_0x010[0x3B4 - 0x10];
    /* 0x3B4 */ s32 mLayer;
    /* 0x3B8 */ u8 unk_0x3B8[0x43F - 0x3B8];
    /* 0x43F */ u8 unk_0x43F;
    /* 0x440 */ u8 unk_0x440;
    /* 0x441 */ u8 unk_0x441[0x444 - 0x441];
    /* 0x444 */ f32 unk_0x444;
};

extern "C" {
extern const f32 lbl_80540034;
extern const f32 lbl_80540050; // 8.0f
extern const f32 lbl_80540054;

UnkScene* fn_802D6A9C(void);
u16 fn_802265FC(const Vec2f* pos, s32 layer);
u16 fn_80226998(const Vec2f* pos, s32 layer);
u8 fn_8026E5F8(UnkPlayer* self, const Vec2f* pos);
}
#pragma cplusplus reset
