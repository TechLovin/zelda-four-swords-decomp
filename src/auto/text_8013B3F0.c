// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct UnkStruct_8013B3CC {
    /* 0x00 */ u8 unk_0x0[0x24];
    /* 0x24 */ void* unk_0x24;
} UnkStruct_8013B3CC;


extern void fn_8030DD68(void* self, f32 (*mtx)[4]);
void fn_8013B3F0(UnkStruct_8013B3CC* self, f32 (*mtx)[4]) {
    fn_8030DD68(self->unk_0x24, mtx);
}
