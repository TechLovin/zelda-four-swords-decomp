// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* The original is C++: these are virtual calls, which C function pointers don't reproduce. */
#pragma cplusplus on
class Actor {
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
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual u8 unkVirtual_0x34();

    /* 0x004 */ u8 unk_0x004[0x60 - 0x4];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ f32 unk_0x070;
    /* 0x074 */ f32 unk_0x074;
    /* 0x078 */ f32 unk_0x078;
    /* 0x07C */ f32 unk_0x07C;
    /* 0x080 */ f32 unk_0x080;
    /* 0x084 */ f32 unk_0x084;
    /* 0x088 */ f32 unk_0x088;
    /* 0x08C */ f32 unk_0x08C;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0xB0 - 0x94];
    /* 0x0B0 */ u32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0xB8 - 0xB4];
    /* 0x0B8 */ s32 unk_0x0B8;
    /* 0x0BC */ s32 unk_0x0BC;
    /* 0x0C0 */ u8 unk_0x0C0[0x114 - 0xC0];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ u8 unk_0x11C[0x230 - 0x11C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ u8 unk_0x240;
    /* 0x241 */ u8 unk_0x241;
};
#pragma cplusplus reset

extern const f32 lbl_8053C8FC;
extern const f32 lbl_8053C91C;
extern const f32 lbl_8053C920;
extern const f32 lbl_8053C924;
extern const f32 lbl_8053C928;
extern const f32 lbl_8053C92C;

#pragma cplusplus on
extern "C" {
void fn_801F5938(Actor* self);
void fn_8011F314(Actor* self);
void fn_8011F5C0(Actor* self, s32 state);
}

extern "C" void fn_8011FAF0(Actor* self) {
    fn_801F5938(self);
    if ((self->mParams & 1) == 1) {
        self->unk_0x240 = 1;
    }
    if (((self->mParams >> 1) & 1) == 1) {
        self->unk_0x241 = 1;
    }
    self->unk_0x234 = (self->mParams >> 4) & 0xF;
    self->unk_0x238 = (self->mParams >> 22) & 0x1F;
    switch (self->unk_0x234) {
        case 1:
            self->unk_0x060 = lbl_8053C91C;
            self->unk_0x064 = lbl_8053C920;
            self->unk_0x068 = lbl_8053C8FC;
            self->unk_0x06C = lbl_8053C924;
            self->unk_0x070 = self->unk_0x060;
            self->unk_0x074 = self->unk_0x064;
            self->unk_0x078 = self->unk_0x068;
            self->unk_0x07C = self->unk_0x06C;
            self->unk_0x080 = lbl_8053C928;
            self->unk_0x084 = lbl_8053C920;
            self->unk_0x088 = lbl_8053C92C;
            self->unk_0x08C = lbl_8053C924;
            break;
        case 0:
        default:
            self->unk_0x060 = lbl_8053C920;
            self->unk_0x064 = lbl_8053C91C;
            self->unk_0x068 = lbl_8053C924;
            self->unk_0x06C = lbl_8053C8FC;
            self->unk_0x070 = self->unk_0x060;
            self->unk_0x074 = self->unk_0x064;
            self->unk_0x078 = self->unk_0x068;
            self->unk_0x07C = self->unk_0x06C;
            self->unk_0x080 = lbl_8053C920;
            self->unk_0x084 = lbl_8053C928;
            self->unk_0x088 = lbl_8053C924;
            self->unk_0x08C = lbl_8053C92C;
            break;
    }
    self->unk_0x114 = 2;
    self->unk_0x118 = 2;
    self->unk_0x0B8 = 1;
    self->unk_0x0BC = 3;
    self->unk_0x0B0 = 0x0A040304;
    fn_8011F314(self);
    if (self->unkVirtual_0x34()) {
        fn_8011F5C0(self, 1);
    }
}
#pragma cplusplus reset
