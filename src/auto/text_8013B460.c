// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
class UnkObject {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
};

struct UnkOwner {
    /* 0x00 */ u8 unk_0x00[0x14];
    /* 0x14 */ UnkObject* unk_0x14;
};

extern "C" void fn_8013B460(UnkOwner* self) {
    self->unk_0x14->unkVirtual_0x14();
}
#pragma cplusplus reset
