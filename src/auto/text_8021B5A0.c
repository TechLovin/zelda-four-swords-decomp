// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkChild {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 mFlags;
} UnkChild;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x2C4];
    /* 0x2C4 */ UnkChild* unk_0x2C4;
} UnkActor;

extern void fn_801CB7A0(UnkChild* self);

void fn_8021B5A0(UnkActor* self) {
    fn_801CB7A0(self->unk_0x2C4);
}
