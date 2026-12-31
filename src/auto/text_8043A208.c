// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

class UnkClass_8043A208_10 {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
};

struct UnkStruct_8043A208 {
    /* 0x000 */ u8 unk_0x000[0x10];
    /* 0x010 */ UnkClass_8043A208_10* unk_0x010;
    /* 0x014 */ u8 unk_0x014[0x1C0 - 0x014];
    /* 0x1C0 */ f32 unk_0x1C0;
    /* 0x1C4 */ f32 unk_0x1C4;
    /* 0x1C8 */ f32 unk_0x1C8;
    /* 0x1CC */ f32 unk_0x1CC;
    /* 0x1D0 */ u8 unk_0x1D0[0x254 - 0x1D0];
    /* 0x254 */ u8 unk_0x254;
};

extern "C" void fn_8043A208(UnkStruct_8043A208* self, f32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    if (self->unk_0x010 != NULL) {
        self->unk_0x1C0 = arg1;
        self->unk_0x1C4 = arg2;
        self->unk_0x1C8 = arg3;
        self->unk_0x1CC = arg4;
        self->unk_0x010->unkVirtual_0x24();
        self->unk_0x254 = 1;
    }
}
