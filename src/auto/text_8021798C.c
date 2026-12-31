// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8021798C {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ u8 unk_0x00C[0xC]; /* position */
} UnkActor_8021798C;

typedef struct UnkStruct_8021798C {
    /* 0x00 */ void* unk_0x00;
    /* 0x04 */ void* unk_0x04;
    /* 0x08 */ u8 unk_0x08[0x10];
    /* 0x18 */ UnkActor_8021798C* unk_0x18;
} UnkStruct_8021798C;

void fn_8013CB44(void* self, void* arg1, s32 arg2, s32 arg3, s32 arg4);

void fn_8021798C(UnkStruct_8021798C* self) {
    fn_8013CB44(self->unk_0x00, self->unk_0x18->unk_0x00C, 1, 1, 1);
    fn_8013CB44(self->unk_0x04, self->unk_0x18->unk_0x00C, 1, 1, 1);
}
