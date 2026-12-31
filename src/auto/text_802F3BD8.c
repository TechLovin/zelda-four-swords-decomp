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

    /* 0x004 */ u8 unk_0x004[0x238 - 0x4];
    /* 0x238 */ s32 unk_0x238; // player index
};

extern "C" u8 fn_80388EEC(s32 playerIdx);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802F3BD8(UnkActor* self) {
    if (fn_80388EEC(self->unk_0x238)) {
        self->unkVirtual_0x24();
    }
}
#pragma cplusplus reset
