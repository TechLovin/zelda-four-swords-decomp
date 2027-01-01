// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

// JGeometry::TBox2<f32>
struct TBox2 {
    bool isInside(const Vec3f& pos) const { return pos.x >= x0 && pos.y >= y0 && pos.x < x1 && pos.y < y1; }

    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
};

class UnkActor_802BD924 {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30(s32 arg0, s32 arg1); // turns the actor's flag on or off
    /* 0x34 */ virtual bool unkVirtual_0x34();                   // is the flag on

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x230 - 0x8];
    /* 0x230 */ s32 mState; // 1: done
    /* 0x234 */ s32 mType;
    /* 0x238 */ s32 unk_0x238; // 0: turns on once, 1: turns on and off
    /* 0x23C */ TBox2 mArea;
    /* 0x24C */ u32 unk_0x24C; // UnkStruct_8053AF80::unk_0x58 on the first update
    /* 0x250 */ bool unk_0x250; // 0x24C is set
    /* 0x254 */ s32 unk_0x254;
};

struct UnkActorManager {
    /* 0x0000 */ u8 unk_0x0000[0x305C];
    /* 0x305C */ bool unk_0x305C;
};

struct UnkStruct_8053AF80 {
    /* 0x00 */ u8 unk_0x00[0x58];
    /* 0x58 */ u32 unk_0x58;
};

struct UnkStruct_8053AAF8;

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AF80* lbl_8053AF80;

void fn_80138B7C(UnkStruct_8053AAF8* self);
void fn_801F0D20(UnkActor_802BD924* self, u32 soundId);
u8 fn_801F75B4(UnkActorManager* self, s32 layer, const TBox2* area); // no actors left in the area
UnkActorManager* fn_801F856C(void);
s32 fn_8023DE58(s32 player);    // the player's layer
Vec3f* fn_8023E724(s32 player); // the player's position
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802BD924(UnkActor_802BD924* self) {
    if (!self->unk_0x250) {
        self->unk_0x24C = lbl_8053AF80->unk_0x58;
        self->unk_0x250 = true;
        return;
    }

    switch (self->mState) {
        case 0:
            switch (self->mType) {
                case 0:
                case 1:
                    if (fn_801F856C()->unk_0x305C == true) {
                        if (self->unk_0x238 == 0 || (self->unk_0x238 == 1 && !self->unkVirtual_0x34())) {
                            self->unkVirtual_0x30(0xFF, 1);
                            if (self->mType == 0) {
                                fn_801F0D20(self, 3);
                            }
                            if (self->unk_0x238 == 0) {
                                self->mState = 1;
                            }
                            if (self->unk_0x254 == 0) {
                                if (self->unk_0x24C != lbl_8053AF80->unk_0x58) {
                                    fn_80138B7C(lbl_8053AAF8);
                                    self->unk_0x254 = 1;
                                }
                            } else if (self->unk_0x254 == 2) {
                                fn_80138B7C(lbl_8053AAF8);
                                self->unk_0x254 = 1;
                            }
                        }
                    } else if (self->unk_0x238 == 1 && self->unkVirtual_0x34() == true) {
                        self->unkVirtual_0x30(0xFF, 0);
                    }
                    break;
                case 2:
                case 3:
                case 4:
                case 5: {
                    bool isPlayerInside = false;

                    for (s32 i = 0; i < 4; i++) {
                        if (self->mArea.isInside(*fn_8023E724(i)) == true && self->mLayer == fn_8023DE58(i)) {
                            isPlayerInside = true;
                        }
                    }
                    if (!isPlayerInside) {
                        break;
                    }
                }
                // fall through
                case 6:
                case 7:
                case 8:
                case 9:
                    if (fn_801F75B4(fn_801F856C(), self->mLayer, &self->mArea) == 1) {
                        if (self->unk_0x238 == 0 || (self->unk_0x238 == 1 && !self->unkVirtual_0x34())) {
                            self->unkVirtual_0x30(0xFF, 1);
                            if (self->mType == 2 || self->mType == 4 || self->mType == 6 || self->mType == 8) {
                                fn_801F0D20(self, 3);
                            }
                            if (self->unk_0x238 == 0) {
                                self->mState = 1;
                            }
                            if (self->unk_0x254 == 0) {
                                if (self->unk_0x24C != lbl_8053AF80->unk_0x58) {
                                    fn_80138B7C(lbl_8053AAF8);
                                    self->unk_0x254 = 1;
                                }
                            } else if (self->unk_0x254 == 2) {
                                fn_80138B7C(lbl_8053AAF8);
                                self->unk_0x254 = 1;
                            }
                        }
                    } else if (self->unk_0x238 == 1 && self->unkVirtual_0x34() == true) {
                        self->unkVirtual_0x30(0xFF, 0);
                    }
                    break;
            }
            break;
        case 1:
            break;
    }
}
#pragma cplusplus reset
