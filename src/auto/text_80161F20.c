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

    /* 0x004 */ u8 unk_0x4[0x26C];
    /* 0x270 */ s32 unk_0x270;
};

extern "C" {
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
void* fn_802D6A9C(void);
void fn_802D8050(void* self, s32 arg1, u8 arg2, u8 arg3);

extern const f32 lbl_8053D6C0;
extern const f32 lbl_8053D6D0;
}

extern "C" void fn_80161F20(UnkActor* self) {
    s32 flag;

    fn_801F0E34(self, 0x40015, 0);
    self->unkVirtual_0x28(7, lbl_8053D6C0, lbl_8053D6D0);
    flag = self->unk_0x270;
    if (flag != 0) {
        fn_802D8050(fn_802D6A9C(), flag, 1, 0xFF);
    }
}
#pragma cplusplus reset
