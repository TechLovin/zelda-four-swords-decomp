// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkSub_8021BD18 {
    /* 0x0 */ s32 unk_0x0;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ s32 unk_0x8;
} UnkSub_8021BD18;

typedef struct UnkStruct_801D789C {
    /* 0x00 */ u8 unk_0x0;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ s32 unk_0x8;
    /* 0x0C */ UnkSub_8021BD18 unk_0xC;
} UnkStruct_801D789C;

void fn_8021BD18(UnkSub_8021BD18* self, s32 type);
void fn_801D789C(UnkStruct_801D789C* self);

// Constructor: returns the object it initialised.
UnkStruct_801D789C* fn_801D6A88(UnkStruct_801D789C* self) {
    fn_8021BD18(&self->unk_0xC, 2);
    fn_801D789C(self);
    return self;
}
