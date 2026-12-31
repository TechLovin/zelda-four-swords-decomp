// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80217A30 {
    /* 0x0 */ u8 unk_0x0[0x8];
    /* 0x8 */ void* unk_0x8;
    /* 0xC */ void* unk_0xC;
} UnkStruct_80217A30;

void fn_801EE434(void* arg0);

void fn_80217A30(UnkStruct_80217A30* self) {
    fn_801EE434(self->unk_0x8);
    fn_801EE434(self->unk_0xC);
    self->unk_0x8 = NULL;
    self->unk_0xC = NULL;
}
