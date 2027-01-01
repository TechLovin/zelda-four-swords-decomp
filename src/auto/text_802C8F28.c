// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 UnkStruct_8053AAF8;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x0[0x20];
    /* 0x20 */ void* unk_0x20; /* tile layers */
} UnkStruct_8053AB10;

typedef struct UnkVec2_80226AE0 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkVec2_80226AE0; /* size = 0x8 */

#pragma cplusplus on

/* Actor built by fn_802029D0, destroyed by fn_802C8E60. */
class UnkActor_802C8E60 {
public:
    /* 0x08 */ virtual void unk_vt08();
    /* 0x0C */ virtual void unk_vt0C();
    /* 0x10 */ virtual void unk_vt10();
    /* 0x14 */ virtual void unk_vt14();
    /* 0x18 */ virtual void unk_vt18();
    /* 0x1C */ virtual void unk_vt1C();
    /* 0x20 */ virtual void unk_vt20();
    /* 0x24 */ virtual void unk_vt24();
    /* 0x28 */ virtual void unk_vt28();
    /* 0x2C */ virtual void unk_vt2C();
    /* 0x30 */ virtual void unk_vt30();
    /* 0x34 */ virtual u8 unk_vt34();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0x4];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ u8 unk_0x14[0x90 - 0x14];
    /* 0x090 */ u32 mParams; /* spawn parameters */
    /* 0x094 */ u8 unk_0x94[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 mNewTile;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 mPlayerCondition;
    /* 0x24C */ u8 unk_0x24C;
    /* 0x24D */ u8 unk_0x24D[0x3];
    /* 0x250 */ s32 mTileIndex;
    /* 0x254 */ u16 mOldTile;
    /* 0x256 */ u8 mLayerOffset;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;

s32 fn_80138A30(UnkStruct_8053AAF8* self); /* number of players */
s32 fn_80226BC4(UnkVec2_80226AE0* pos, s32 layer);
void fn_802D4874(void* self, s32 layer, u16 tileIndex, u64* outMask, u64* outNibbles);
u8 fn_802D49A8(void* self, s32 layer, u16 tileIndex);
u8 fn_802D4ADC(void* self, s32 layer, u16 tileIndex);
void* fn_802D6A9C(void);
s32 fn_802F9908(void* self, s32 layer, s32 index);
void fn_802F9974(void* self, s32 layer, s32 index, u16 tile);
}

static inline void Vec2_set(UnkVec2_80226AE0* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802C8F28(UnkActor_802C8E60* self) {
    UnkVec2_80226AE0 tilePos;
    u8 players = fn_80138A30(lbl_8053AAF8);
    BOOL active = FALSE;

    if (self->mPlayerCondition == 0) {
        active = TRUE;
    } else if (self->mPlayerCondition == 1) {
        if (players >= 3) {
            active = TRUE;
        }
    } else if (self->mPlayerCondition == 2) {
        if (players >= 4) {
            active = TRUE;
        }
    } else if (self->mPlayerCondition == 3) {
        if (players >= 2) {
            active = TRUE;
        }
    }

    Vec2_set(&tilePos, self->mPosX, self->mPosY);
    self->mTileIndex = fn_80226BC4(&tilePos, self->mLayer);
    if (fn_802D4ADC(fn_802D6A9C(), self->mLayer, self->mTileIndex) == TRUE && self->mNewTile != 0x30) {
        active = FALSE;
    }

    if (active == TRUE || self->unk_0x23C == 2) {
        if (self->unk_0x238 != 0) {
            if (self->mLayer < 8) {
                self->mLayerOffset = 1;
            } else {
                self->mLayerOffset = 8;
            }
        } else {
            self->mLayerOffset = 0;
        }
        if (self->mParams & 0x04000000) {
            self->unk_0x24C = 1;
        } else {
            self->unk_0x24C = 0;
        }
        self->mOldTile = fn_802F9908(lbl_8053AB10->unk_0x20, self->mLayer, self->mTileIndex);
        self->unk_0x230 = 0;

        if (self->mNewTile == 0x30) {
            u64 nibbles;
            u64 mask;

            self->unk_0x240 = 2;
            fn_802D4874(fn_802D6A9C(), self->mLayer, self->mTileIndex, &mask, &nibbles);
            if (fn_802D4ADC(fn_802D6A9C(), self->mLayer, self->mTileIndex) == TRUE) {
                self->mNewTile = 0x10;
                fn_802F9974(lbl_8053AB10->unk_0x20, self->mLayer + self->mLayerOffset, self->mTileIndex, self->mNewTile);
                self->unk_0x11C = 0;
            }
        } else if (self->mNewTile >= 0x8B && self->mNewTile <= 0x8E) {
            if (fn_802D49A8(fn_802D6A9C(), self->mLayer, self->mTileIndex) == TRUE) {
                fn_802F9974(lbl_8053AB10->unk_0x20, self->mLayer + self->mLayerOffset, self->mTileIndex, self->mNewTile);
                self->unk_0x230 = 1;
            }
        } else if (self->mNewTile == 0x17 || self->mNewTile == 0x16) {
            self->unk_0x240 = 2;
        } else if (self->mNewTile == 0x3EE || self->mNewTile == 0x3EF) {
            self->unk_0x240 = 3;
        }

        if ((self->mParams >> 27) != 0 && self->unk_vt34() == TRUE) {
            self->unk_0x24C = 0;
        }

        if (self->unk_0x23C == 2 && !self->unk_vt34()) {
            self->unk_0x230 = 3;
            if (self->mOldTile == self->mNewTile) {
                switch (self->mNewTile) {
                case 0x9E:
                    self->mOldTile = 0xDC;
                    break;
                }
            }
            self->unk_vt14();
        } else if (self->unk_0x11C != 0) {
            self->unk_vt14();
        }
    } else {
        self->unk_0x11C = 0;
    }
}
#pragma cplusplus reset
