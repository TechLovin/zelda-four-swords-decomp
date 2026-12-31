// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

class UnkObject_803FF2C4 {
public:
    /* 0x08 */ virtual ~UnkObject_803FF2C4();
};

struct UnkStruct_803FF2C4 {
    /* 0x00 */ u8 unk_0x00[0x18];
    /* 0x18 */ UnkObject_803FF2C4* unk_0x18;
    /* 0x1C */ UnkObject_803FF2C4* unk_0x1C;
    /* 0x20 */ UnkObject_803FF2C4* unk_0x20;
    /* 0x24 */ UnkObject_803FF2C4* unk_0x24;
    /* 0x28 */ UnkObject_803FF2C4* unk_0x28;
    /* 0x2C */ UnkObject_803FF2C4* unk_0x2C;
    /* 0x30 */ UnkObject_803FF2C4* unk_0x30;
};

extern "C" void fn_803FF2C4(UnkStruct_803FF2C4* self) {
    if (self->unk_0x18 != 0) {
        delete self->unk_0x18;
        self->unk_0x18 = 0;
    }
    if (self->unk_0x1C != 0) {
        delete self->unk_0x1C;
        self->unk_0x1C = 0;
    }
    if (self->unk_0x20 != 0) {
        delete self->unk_0x20;
        self->unk_0x20 = 0;
    }
    if (self->unk_0x24 != 0) {
        delete self->unk_0x24;
        self->unk_0x24 = 0;
    }
    if (self->unk_0x28 != 0) {
        delete self->unk_0x28;
        self->unk_0x28 = 0;
    }
    if (self->unk_0x2C != 0) {
        delete self->unk_0x2C;
        self->unk_0x2C = 0;
    }
    if (self->unk_0x30 != 0) {
        delete self->unk_0x30;
        self->unk_0x30 = 0;
    }
}
