// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_801E6394 {
    /* 0x000 */ u8 unk_0x0[0x2C0];
    /* 0x2C0 */ void* unk_0x2C0;
    /* 0x2C4 */ void* unk_0x2C4;
} UnkStruct_801E6394;

void fn_801EE434(void* arg0);

void fn_801E6394(UnkStruct_801E6394* self) {
    fn_801EE434(self->unk_0x2C0);
    fn_801EE434(self->unk_0x2C4);
    self->unk_0x2C0 = NULL;
    self->unk_0x2C4 = NULL;
}
