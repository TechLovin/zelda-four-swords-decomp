// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_801DB51C {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ u8 unk_0x00C[0x2D8];
    /* 0x2E4 */ void* unk_0x2E4;
} UnkStruct_801DB51C;

void fn_801CE0A4(UnkStruct_801DB51C* self);
void fn_8013CB44(void* self, void* arg1, s32 arg2, s32 arg3, s32 arg4);

void fn_801DB51C(UnkStruct_801DB51C* self) {
    fn_801CE0A4(self);
    fn_8013CB44(self->unk_0x2E4, self->unk_0x00C, 1, 0, 1);
}
