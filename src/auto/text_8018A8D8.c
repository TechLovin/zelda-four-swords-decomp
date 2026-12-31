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
};

extern "C" {
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);

extern const f32 lbl_8053E0C8;
extern const f32 lbl_8053E0CC;
}

extern "C" void fn_8018A8D8(UnkActor* self) {
    fn_801F0E34(self, 0x40015, 0);
    self->unkVirtual_0x28(2, lbl_8053E0C8, lbl_8053E0CC);
}
#pragma cplusplus reset
