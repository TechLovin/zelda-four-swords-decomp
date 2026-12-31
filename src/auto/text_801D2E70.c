// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;

    void add(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x + *(const __vec2x32float__*)&other.x;
        z += other.z;
    }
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
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x98 - 0x48];
    /* 0x098 */ s32 unk_0x098; // direction
    /* 0x09C */ u8 unk_0x09C[0x114 - 0x9C];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x4];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x2A8 - 0x11D];
    /* 0x2A8 */ u8 unk_0x2A8; // frames left after hitting a player
};

extern "C" {
UnkScene* fn_802D6A9C(void);
void fn_801CB538(u32 layer, const Vec3f* pos, s32 arg2, s32 arg3);
void fn_801CE4BC(UnkActor* self);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
u8 fn_801F2A10(UnkActor* self, s32 player, s32 arg2, u8 arg3, u8 arg4);
u8 fn_801F2B7C(UnkActor* self, s32 arg1, s32 arg2, s32 arg3);
}
#pragma cplusplus reset
