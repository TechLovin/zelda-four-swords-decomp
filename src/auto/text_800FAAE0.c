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
    /* 0x28 */ virtual void unkVirtual_0x28(s32 arg0, f32 arg1, f32 arg2);

    /* 0x004 */ u8 unk_0x4[0x2A9];
    /* 0x2AD */ u8 unk_0x2AD;
};

extern "C" {
extern const f32 lbl_8053BFAC;
extern const f32 lbl_8053C060;

void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
void* fn_802D6A9C(void);
void fn_802D7440(void* self, s32 arg1);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800FAAE0(UnkActor* self) {
    fn_802D7440(fn_802D6A9C(), 0);
    fn_801F0E34(self, 0x40006, 0);
    self->unk_0x2AD = 2;
    self->unkVirtual_0x28(0, lbl_8053BFAC, lbl_8053C060);
}
#pragma cplusplus reset
