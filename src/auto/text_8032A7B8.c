// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
}; // size 0x10

struct UnkActor {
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
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual u8 unkVirtual_0x34();

    /* 0x004 */ u8 unk_0x4[0x60 - 0x4];
    /* 0x060 */ UnkRect mRect;
    /* 0x070 */ u8 unk_0x70[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x94[0x230 - 0x94];
    /* 0x230 */ s32 mType;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ f32 unk_0x244;
    /* 0x248 */ f32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
};

static inline void UnkRect_set(UnkRect* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

extern "C" {
extern const f32 lbl_80541D10; // 0.0f
extern const f32 lbl_80541D14; // 8.0f
extern const f32 lbl_80541D18; // 1.0f
extern const f32 lbl_80541D7C; // -8.0f

void fn_801F3668(UnkActor* self);
void fn_8032A7B8(UnkActor* self);
}

void fn_8032A7B8(UnkActor* self) {
    self->unk_0x24C = 0;
    self->unk_0x250 = 0;
    self->unk_0x254 = 0;
    self->unk_0x238 = self->mParams & 0xFFFF;
    self->unk_0x234 = 0;
    self->unk_0x244 = lbl_80541D10;
    self->unk_0x248 = lbl_80541D18;
    self->unk_0x240 = 11;
    self->unk_0x23C = (self->mParams >> 20) & 0xF;

    switch ((self->mParams >> 16) & 0xF) {
    case 0:
    case 5:
    case 6:
    default:
        self->mType = 0;
        break;
    case 1:
        self->mType = 1;
        break;
    case 2:
        self->unk_0x238 = 0;
        UnkRect_set(&self->mRect, lbl_80541D7C, lbl_80541D7C, lbl_80541D14, lbl_80541D14);
        self->mType = 3;
        break;
    case 3:
        self->mType = 4;
        break;
    case 4:
    case 7:
        self->mType = 5;
        break;
    }

    if (self->mType == 1 || self->mType == 3 || self->mType == 4) {
        if (self->unkVirtual_0x34()) {
            fn_801F3668(self);
        }
    }
}
