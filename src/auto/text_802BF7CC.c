// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkVec2_80226AE0 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkVec2_80226AE0; /* size = 0x8 */

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
} UnkStruct_8053AB10;

#pragma cplusplus on
class UnkActor_802BF7CC {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ u8 unk_0x014[0x7C];
    /* 0x090 */ u32 unk_0x90; /* spawn parameters */
    /* 0x094 */ u8 unk_0x094[0x88];
    /* 0x11C */ u8 unk_0x11C; /* active */
    /* 0x11D */ u8 unk_0x11D[0x117];
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 mTileIndex;
    /* 0x250 */ u64 unk_0x250;
    /* 0x258 */ u64 unk_0x258;
    /* 0x260 */ u8 unk_0x260;
};

extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;

s32 fn_80226BC4(UnkVec2_80226AE0* pos, s32 layer);
void fn_802D4768(void* self, s32 layer, u16 tileIndex, u64* outSlot, u64* outNibbles);
void fn_802D4874(void* self, s32 layer, u16 tileIndex, u64* outMask, u64* outNibbles);
u8 fn_802D4ADC(void* self, s32 layer, u16 tileIndex);
void* fn_802D6A9C(void);
void fn_802F9974(void* self, s32 layer, s32 index, u16 tile);
}

static inline void Vec2_set(UnkVec2_80226AE0* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

extern "C" void fn_802BF7CC(UnkActor_802BF7CC* self) {
    UnkVec2_80226AE0 tilePos;

    self->unk_0x234 = self->unk_0x90 & 0x3F;
    self->unk_0x238 = (self->unk_0x90 >> 6) & 0xF;
    self->unk_0x23C = (self->unk_0x90 >> 10) & 0xF;
    self->unk_0x240 = (self->unk_0x90 >> 14) & 0xF;
    self->unk_0x244 = (self->unk_0x90 >> 18) & 0xF;
    if (self->unk_0x90 & 0x4000000) {
        self->unk_0x260 = TRUE;
    } else {
        self->unk_0x260 = FALSE;
    }
    Vec2_set(&tilePos, self->mPosX, self->mPosY);
    self->mTileIndex = fn_80226BC4(&tilePos, self->mLayer);
    self->unk_0x248 = 0;
    switch (self->unk_0x234) {
        case 0:
            fn_802D4874(fn_802D6A9C(), self->mLayer, self->mTileIndex, &self->unk_0x250, &self->unk_0x258);
            if (fn_802D4ADC(fn_802D6A9C(), self->mLayer, self->mTileIndex) == TRUE) {
                fn_802F9974(lbl_8053AB10->unk_0x20, self->mLayer, self->mTileIndex, 0x10);
                self->unk_0x11C = FALSE;
            }
            break;
        case 2:
            fn_802D4768(fn_802D6A9C(), self->mLayer + 1, self->mTileIndex, &self->unk_0x250, &self->unk_0x258);
            break;
        case 3:
            if (self->unk_0x244 == 0) {
                self->unk_0x248 = 50;
            }
            break;
    }
    if (self->unk_0x11C) {
        self->unkVirtual_0x14();
    }
}
#pragma cplusplus reset
