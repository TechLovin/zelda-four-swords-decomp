// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

extern const f32 lbl_80540494;
extern const f32 lbl_80540498;
extern const f32 lbl_805404B8;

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

    /* 0x004 */ u8 unk_0x004[0x10 - 0x4];
    /* 0x010 */ f32 unk_0x010;
    /* 0x014 */ u8 unk_0x014[0x28 - 0x14];
    /* 0x028 */ f32 unk_0x028;
    /* 0x02C */ u8 unk_0x02C[0x3C - 0x2C];
    /* 0x03C */ f32 unk_0x03C;
    /* 0x040 */ f32 unk_0x040;
    /* 0x044 */ f32 unk_0x044;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ f32 unk_0x080;
    /* 0x084 */ f32 unk_0x084;
    /* 0x088 */ f32 unk_0x088;
    /* 0x08C */ f32 unk_0x08C;
    /* 0x090 */ u8 unk_0x090[0x108 - 0x90];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x23C - 0x10C];
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ u8 unk_0x240;
    /* 0x244 */ f32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
};
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8028A894(UnkActor* self) {
    self->unk_0x060 = lbl_805404B8;
    self->unk_0x064 = lbl_805404B8;
    self->unk_0x068 = lbl_80540498;
    self->unk_0x06C = lbl_80540498;
    self->unk_0x080 = lbl_80540494;
    self->unk_0x084 = lbl_80540494;
    self->unk_0x088 = lbl_80540494;
    self->unk_0x08C = lbl_80540494;
    self->unk_0x108 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = self->unkVirtual_0x34();
    if (self->unk_0x240 != 0) {
        self->unk_0x244 = lbl_80540498;
        self->unk_0x010 = self->unk_0x028 + self->unk_0x244;
    } else {
        self->unk_0x244 = lbl_80540494;
    }
    self->unk_0x03C = lbl_80540494;
    self->unk_0x040 = lbl_80540494;
    self->unk_0x044 = lbl_80540494;
    self->unk_0x248 = 0;
    self->unk_0x24C = -1;
}
#pragma cplusplus reset
