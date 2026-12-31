// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80220230 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ u8 unk_0x00C[0x2A0];
    /* 0x2AC */ void* unk_0x2AC;
} UnkStruct_80220230;

void fn_801D2E70(UnkStruct_80220230* self);
void fn_8013CB44(void* self, void* arg1, s32 arg2, s32 arg3, s32 arg4);

void fn_80220230(UnkStruct_80220230* self) {
    fn_801D2E70(self);
    fn_8013CB44(self->unk_0x2AC, self->unk_0x00C, 0, 0, 1);
}
