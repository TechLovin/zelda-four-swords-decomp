// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

class UnkActor_802A92FC {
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
    /* 0x090 */ u32 params; /* spawn parameters */
    /* 0x094 */ u8 unk_0x094[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 type;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
};

extern "C" {
void fn_802A92FC(UnkActor_802A92FC* self);
}

void fn_802A92FC(UnkActor_802A92FC* self) {
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x230 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->type = self->params & 0xFF;

    if (self->type != 3 && self->type != 12 && self->unkVirtual_0x34()) {
        self->unk_0x11C = 0;
    }

    self->unk_0x240 = (self->params >> 12) & 0xFF;
    if (self->unk_0x240 == 0) {
        self->unk_0x240 = 0x100;
    }

    self->unk_0x234 = 1;
    self->unk_0x238 = 0;
    switch (self->unk_0x240) {
        case 40:
            self->unk_0x238 = 1;
            break;
        case 120:
            self->unk_0x238 = 2;
            break;
        case 200:
            self->unk_0x238 = 3;
            break;
    }

    if (self->type == 2 || self->type == 4 || self->type == 0 || self->type == 1 || self->type == 8 ||
        self->type == 9 || self->type == 10 || self->type == 11 || self->type == 13) {
        self->unk_0x24C = 40;
    }
}
