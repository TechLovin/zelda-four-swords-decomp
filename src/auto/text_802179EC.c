// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_802179EC {
    /* 0x00 */ u8 unk_0x0[0x10];
    /* 0x10 */ void* unk_0x10;
    /* 0x14 */ void* unk_0x14;
} UnkStruct_802179EC;

void fn_801EE434(void* arg0);

void fn_802179EC(UnkStruct_802179EC* self) {
    fn_801EE434(self->unk_0x10);
    fn_801EE434(self->unk_0x14);
    self->unk_0x10 = NULL;
    self->unk_0x14 = NULL;
}
