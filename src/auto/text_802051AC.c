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
    /* 0x018 */ u8 unk_0x018[0x94 - 0x18];
    /* 0x094 */ u16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0xC4 - 0x96];
    /* 0x0C4 */ u8 unk_0x0C4;
    /* 0x0C8 */ s32 mPlayer;
    /* 0x0CC */ u8 unk_0x0CC[0x198 - 0xCC];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x248 - 0x19C];
    /* 0x248 */ s32 mState; // set by fn_80205E0C
    /* 0x24C */ u8 unk_0x24C[0x348 - 0x24C];
    /* 0x348 */ u8 unk_0x348; // countdown
    /* 0x349 */ u8 unk_0x349; // countdown
    /* 0x34A */ u8 unk_0x34A[0x354 - 0x34A];
    /* 0x354 */ s32 unk_0x354; // argument of fn_802D7F40, 0 if none
};

// See text_80204638.c
struct SlotTable {
    /* 0x00 */ u8 unk_0x0;
};

extern "C" {
u8 fn_801CCFE4(s32 player);
u8 fn_801CD2F8(s32 index);
void fn_801CE0A4(UnkActor* self, s32 arg1);
void fn_801F31C4(UnkActor* actor, TBox2* box);
SlotTable* fn_80204638(void);
void fn_80205E0C(UnkActor* self, s32 state);
void fn_8020FADC(UnkActor* self);
u8 fn_8022F9E4(s32 player, s32 arg1, u8 arg2, u8 arg3);
void fn_80230C6C(s32 player);
u8 fn_80239C00(s32 player, const TBox2* box, s32 layer);
s32 fn_8023DE58(s32 player); // the player's layer
UnkScene* fn_802D6A9C(void);
u8 fn_802D7F40(UnkScene* scene, s32 arg1);
void fn_802051AC(UnkActor* self, s32 arg1);
}

// Same code as fn_802064E0
static inline bool isUnk354Set(const UnkActor* self) {
    s32 value = self->unk_0x354;
    bool result = false;

    if (value != 0 && fn_802D7F40(fn_802D6A9C(), value)) {
        result = true;
    }
    return result;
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

static inline bool isPlayerOnLayer(s32 player, s32 layer) {
    return fn_8023DE58(player) == layer;
}
