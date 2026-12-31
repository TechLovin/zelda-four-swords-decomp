// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_803E29C8 {
    /* 0x000 */ u8 unk_0x0[0x5C];
    /* 0x05C */ void* unk_0x5C;
    /* 0x060 */ u8 unk_0x60[0x174];
    /* 0x1D4 */ s32 unk_0x1D4;
    /* 0x1D8 */ s32 unk_0x1D8;
} UnkStruct_803E29C8;

void fn_8043670C(void* self, u8 arg1);

void fn_803E29C8(UnkStruct_803E29C8* self) {
    fn_8043670C(self->unk_0x5C, 0);
    self->unk_0x1D8 = self->unk_0x1D4;
    self->unk_0x1D4 = 14;
}
