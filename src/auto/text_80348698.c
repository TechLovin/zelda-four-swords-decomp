// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

class UnkActorBase_80348698 {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
};

class UnkActor_80348698 : public UnkActorBase_80348698 {
public:
    /* 0x004 */ u8 unk_0x4[0x90 - 0x4];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x94[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ u8 unk_0x248;
};

extern "C" {
void* fn_802D6A9C(void);
u8 fn_802D800C(void* manager, s32 id);
void fn_80348698(UnkActor_80348698* self);
}

void fn_80348698(UnkActor_80348698* self) {
    self->unk_0x234 = self->mParams & 0xF;
    self->unk_0x238 = (self->mParams >> 22) & 0x1F;
    self->unk_0x23C = (self->mParams >> 17) & 0x1F;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x240 = 0;
    if (fn_802D800C(fn_802D6A9C(), self->unk_0x238) == 1) {
        switch (self->unk_0x234) {
        case 0:
            self->unk_0x240 = 120;
            break;
        case 1:
            self->unk_0x240 = 30;
            break;
        case 2:
            self->unk_0x240 = 120;
            break;
        }
        self->unk_0x230 = 1;
    } else {
        self->unk_0x240 = 0;
        self->unk_0x230 = 0;
    }
    self->unkVirtual_0x14();
}
