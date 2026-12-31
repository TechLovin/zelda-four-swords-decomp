// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80217A74 {
    /* 0x00 */ void* unk_0x00;
    /* 0x04 */ void* unk_0x04;
} UnkStruct_80217A74;

void fn_801EE434(void* arg0);

void fn_80217A74(UnkStruct_80217A74* self) {
    fn_801EE434(self->unk_0x00);
    fn_801EE434(self->unk_0x04);
    self->unk_0x00 = NULL;
    self->unk_0x04 = NULL;
}
