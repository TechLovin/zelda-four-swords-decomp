// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
class UnkClass_8013B490 {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
};

typedef struct UnkStruct_8013B490 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ UnkClass_8013B490* unk_0x10;
} UnkStruct_8013B490;

extern "C" void fn_8013B490(UnkStruct_8013B490* self) {
    self->unk_0x10->unkVirtual_0x14();
}
#pragma cplusplus reset
