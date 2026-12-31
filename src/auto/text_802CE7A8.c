// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

extern const f32 lbl_80540E40;
extern const f32 lbl_80540E44;

/* The original is C++: this is a virtual call, which C function pointers don't reproduce. */
#pragma cplusplus on
class Actor {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();

    /* 0x004 */ u8 unk_0x004[0x90 - 0x4];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x11F - 0x94];
    /* 0x11F */ u8 unk_0x11F;
    /* 0x120 */ u8 unk_0x120[0x230 - 0x120];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s16 mAngle;
    /* 0x24C */ f32 mScaleX;
    /* 0x250 */ f32 mScaleY;
    /* 0x254 */ f32 mScaleZ;
    /* 0x258 */ u8 unk_0x258;
    /* 0x259 */ u8 unk_0x259;
};
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802CE7A8(Actor* self) {
    self->unk_0x234 = self->mParams & 0xFFF;
    self->unk_0x23C = (self->mParams >> 12) & 0xF;
    self->unk_0x238 = (self->mParams >> 16) & 0xF;
    self->unk_0x240 = (self->mParams >> 20) & 0xF;
    self->unk_0x244 = (self->mParams >> 25) & 1;
    if (self->unk_0x244 != 0) {
        self->unk_0x259 = 1;
    } else {
        self->unk_0x259 = 0;
    }
    if (self->mParams & 0x4000000) {
        self->unk_0x258 = 1;
    } else {
        self->unk_0x258 = 0;
    }
    if (self->unk_0x240 == 0 || self->unk_0x240 == 2 || self->unk_0x240 == 4) {
        self->unk_0x230 = 1;
    } else {
        self->unk_0x230 = 0;
    }
    self->mScaleX = lbl_80540E40;
    self->mScaleY = lbl_80540E40;
    self->mScaleZ = lbl_80540E40;
    self->mAngle = 0;
    if (self->unk_0x234 == 0x1B) {
        self->mScaleX = lbl_80540E44;
        self->mScaleY = lbl_80540E44;
        self->mScaleZ = lbl_80540E44;
        self->mAngle = 0x4000;
    } else if (self->unk_0x234 == 0x1C) {
        self->mScaleX = lbl_80540E44;
        self->mScaleY = lbl_80540E44;
        self->mScaleZ = lbl_80540E44;
        self->mAngle = -0x4000;
    } else if (self->unk_0x234 == 0x1D) {
        self->mScaleX = lbl_80540E44;
        self->mScaleY = lbl_80540E44;
        self->mScaleZ = lbl_80540E44;
        self->mAngle = -0x8000;
    } else if (self->unk_0x234 == 0x1E) {
        self->mScaleX = lbl_80540E44;
        self->mScaleY = lbl_80540E44;
        self->mScaleZ = lbl_80540E44;
        self->mAngle = 0;
    }
    self->unkVirtual_0x14();
    self->unk_0x11F = 1;
}
#pragma cplusplus reset
