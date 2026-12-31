// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

extern const f32 lbl_80543014;
extern const f32 lbl_8054301C;
extern const f32 lbl_80543020;
extern const f32 lbl_80543024;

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
    /* 0x30 */ virtual void unkVirtual_0x30(s32 arg0, s32 arg1);

    /* 0x004 */ u8 unk_0x004[0x60 - 0x4];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 unk_0x090; /* packed parameters */
    /* 0x094 */ u8 unk_0x094[0x16C - 0x94];
    /* 0x16C */ s32 unk_0x16C;
    /* 0x170 */ u8 unk_0x170[0x23C - 0x170];
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ u8 unk_0x240;
    /* 0x241 */ u8 unk_0x241;
    /* 0x242 */ u8 unk_0x242;
    /* 0x243 */ u8 unk_0x243;
};

extern "C" void* fn_802D6A9C(void);
extern "C" u8 fn_802D7544(void* self, s32 index);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80379584(UnkActor* self) {
    self->unk_0x060 = lbl_80543020;
    self->unk_0x064 = lbl_80543020;
    self->unk_0x068 = lbl_8054301C;
    self->unk_0x06C = lbl_80543024;
    self->unk_0x240 = 1;
    self->unk_0x23C = 0;
    self->unk_0x243 = 0;
    self->unk_0x242 = 0;
    self->unk_0x241 = 0;
    if (!((self->unk_0x090 >> 4) & 1) && fn_802D7544(fn_802D6A9C(), self->unk_0x16C)) {
        self->unk_0x241 = 3;
        self->unk_0x060 = lbl_80543020;
        self->unk_0x064 = lbl_80543020;
        self->unk_0x068 = lbl_80543014;
        self->unk_0x06C = lbl_80543024;
        self->unkVirtual_0x30(0xFF, 1);
        self->unk_0x23C = 2;
    }
}
#pragma cplusplus reset
