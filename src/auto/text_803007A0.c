// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
class UnkClass_8053ACB8 {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
};

extern "C" UnkClass_8053ACB8* lbl_8053ACB8;

extern "C" void fn_803007A0(void) {
    lbl_8053ACB8->unkVirtual_0x0C();
}
#pragma cplusplus reset
