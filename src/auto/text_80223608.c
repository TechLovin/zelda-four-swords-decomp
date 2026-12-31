// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80223608 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ u8 unk_0x00C[0x2B0];
    /* 0x2BC */ void* unk_0x2BC;
    /* 0x2C0 */ void* unk_0x2C0;
} UnkStruct_80223608;

void fn_80221210(UnkStruct_80223608* self);
void fn_8013CB44(void* self, void* arg1, s32 arg2, s32 arg3, s32 arg4);

void fn_80223608(UnkStruct_80223608* self) {
    fn_80221210(self);
    fn_8013CB44(self->unk_0x2BC, self->unk_0x00C, 0, 0, 1);
    fn_8013CB44(self->unk_0x2C0, self->unk_0x00C, 0, 0, 1);
}
