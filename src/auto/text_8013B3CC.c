// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8013B3CC {
    /* 0x00 */ u8 unk_0x0[0x24];
    /* 0x24 */ void* unk_0x24;
} UnkStruct_8013B3CC;

// The matrix is only passed through: fn_8030DD20 concatenates it with its object's own (+0x74).
extern void fn_8030DD20(void* self, f32 (*mtx)[4]);

void fn_8013B3CC(UnkStruct_8013B3CC* self, f32 (*mtx)[4]) {
    fn_8030DD20(self->unk_0x24, mtx);
}
