// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

static inline void setVec3f(const f32* src, f32* dst) {
    __vec2x32float__ xy = *(const __vec2x32float__*)src;
    f32 z = src[2];

    *(__vec2x32float__*)dst = xy;
    dst[2] = z;
}

struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
};

struct Rect {
    Rect(const Rect& other) {
        left = other.left;
        top = other.top;
        right = other.right;
        bottom = other.bottom;
    }

    void move(f32 x, f32 y) {
        left += x;
        top += y;
        right += x;
        bottom += y;
    }

    void set(f32 l, f32 t, f32 r, f32 b) {
        left = l;
        top = t;
        right = r;
        bottom = b;
    }

    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
};

struct UnkActor_802DFD90 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ Rect unk_0x060; // relative to the position
    /* 0x070 */ u8 unk_0x070[0x11C - 0x70];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x198 - 0x11D];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234; // which set of tiles
    /* 0x238 */ s32 mPlayer;
    /* 0x23C */ f32 mTimer;
    /* 0x240 */ Vec3f mTilePos;
};

extern "C" {
extern void* lbl_8053AC98;
extern const u16 lbl_8046E9B0[][4]; // the 2x2 tiles of each set
extern const f32 lbl_80541188;      // 1.0f
extern const f32 lbl_8054118C;      // 16.0f
extern const f32 lbl_80541190;      // 0.0f
extern const f32 lbl_80541194;      // -16.0f
extern const f32 lbl_80541198;      // 25.0f
extern const f64 lbl_805411A0;      // 0.5

void fn_801F0D20(UnkActor_802DFD90* self, u32 soundId);
void fn_801F0E34(UnkActor_802DFD90* self, u32 soundId, s32 arg2);
s32 fn_80230CFC(s32 player); // the player's direction
u8 fn_8023513C(s32 player);
s32 fn_80239558(Rect* rect, s32 layer, s32 id);
void fn_80239914(Rect* rect, s32 layer, s32 id);
s32 fn_8023AF14(const Rect* rect, s32 layer, f32 arg2, u8 arg3); // index of the player in the rect, or -1
void fn_8029E050(void* self, const Vec3f* pos, u32 layer, s32 tile0, s32 tile1, s32 tile2, s32 tile3);
void fn_802A3948(void* self, Vec3f* pos, s32 player, s32 layer, s32 tile);
}

static inline void startOpening(UnkActor_802DFD90* self) {
    self->mState = 2;
    setVec3f(&self->mPos.x, &self->mTilePos.x);
    self->mPos.x += lbl_8054118C;
    self->mPos.y += lbl_8054118C;
    self->unk_0x060.set(lbl_80541194, lbl_80541194, lbl_8054118C, lbl_80541190);
}

#pragma cplusplus reset
