// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F;
};

class UnkActor_8012DB20 {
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
    /* 0x38 */ virtual void unk_vt38();
    /* 0x3C */ virtual BOOL unk_vt3C();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x230 - 0x18];
    /* 0x230 */ s32 mState; // 0: cycling through the tiles, 1: stopped
    /* 0x234 */ u8 unk_0x234[0x4];
    /* 0x238 */ s32 mTimer;
    /* 0x23C */ s32 mInterval; // frames between two tiles
    /* 0x240 */ s32 mTileIndex;
    /* 0x244 */ s32 unk_0x244; // bit that changes the tile at once, 0: none
};

extern "C" {
extern const s32 lbl_804650F8[];  // tile index to use while UnkStruct_8053AAF8::unk_0x7E is set
extern const u16 lbl_8053CC30[4]; // tiles
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AC98;

void fn_802A381C(void* self, const Vec3f* pos, s32 layer, s32 tile);
void* fn_802D6A9C(void);
u8 fn_802D800C(void* self, s32 bit);
}

extern "C" void fn_8012DB20(UnkActor_8012DB20* self) {
    switch (self->mState) {
    case 2:
        break;
    case 0: {
        s32 bit;

        if (self->unk_vt3C() && !self->unk_vt34()) {
            self->mState = 1;
            break;
        }

        bit = self->unk_0x244;
        if (bit != 0 && fn_802D800C(fn_802D6A9C(), bit)) {
            self->mTimer = self->mInterval;
        }

        self->mTimer++;
        if (self->mTimer >= self->mInterval) {
            s32 index;
            u16 tile;

            if (lbl_8053AAF8->unk_0x7F != 0) {
                self->mTileIndex--;
                if (self->mTileIndex < 0) {
                    self->mTileIndex = 3;
                }
                if (lbl_8053AAF8->unk_0x7E != 0) {
                    index = lbl_804650F8[self->mTileIndex];
                } else {
                    index = self->mTileIndex;
                }
            } else {
                self->mTileIndex++;
                if (self->mTileIndex >= 4) {
                    self->mTileIndex = 0;
                }
                index = self->mTileIndex;
            }
            tile = lbl_8053CC30[index];
            fn_802A381C(lbl_8053AC98, &self->mPos, self->mLayer, tile);
            self->mTimer = 0;
        }
        break;
    }
    case 1:
        if (!self->unk_vt3C()) {
            self->mState = 0;
        } else if (self->unk_vt34()) {
            self->mState = 0;
        }
        break;
    }
}

#pragma exceptions reset
#pragma cplusplus reset
