// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
class UnkActor {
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

    /* 0x004 */ u8 unk_0x004[0x90 - 0x4];
    /* 0x090 */ u32 unk_0x090;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C;
    /* 0x23D */ u8 unk_0x23D;
    /* 0x23E */ u8 unk_0x23E;
    /* 0x240 */ s16 unk_0x240;
    /* 0x242 */ s16 unk_0x242;
};

extern "C" void fn_802EEDF0(UnkActor* self) {
    self->unk_0x238 = self->unk_0x090 & 0x1FFFF;
    self->unk_0x23C = (self->unk_0x090 >> 17) & 1;
    self->unk_0x23D = (self->unk_0x090 >> 18) & 3;
    self->unk_0x23E = (self->unk_0x090 >> 20) & 3;
    self->unk_0x240 = (self->unk_0x090 >> 22) & 0x1F;
    self->unk_0x242 = (self->unk_0x090 >> 27) & 0x1F;
    self->unk_0x230 = 0;
    self->unk_0x234 = self->unkVirtual_0x34();
}
