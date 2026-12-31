// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80458090 {
    /* 0x00 */ u8 unk_0x0[0x44];
    /* 0x44 */ void* unk_0x44;
} UnkStruct_80458090;

BOOL fn_8003DF84(void* self, u32 index);

void fn_80458090(UnkStruct_80458090* self) {
    fn_8003DF84(self->unk_0x44, 2);
    fn_8003DF84(self->unk_0x44, 3);
    fn_8003DF84(self->unk_0x44, 4);
}
