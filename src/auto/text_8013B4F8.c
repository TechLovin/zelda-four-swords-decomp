// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8013B4F8 {
    u8 unk_0x0[0x8];
    void* unk_0x8;
    void* unk_0xC;
    u8 unk_0x10[0x18];
    void* unk_0x28;
} UnkStruct_8013B4F8;

void fn_8013D5D4(void*);
void fn_800C1EA4(void*);

void fn_8013B4F8(UnkStruct_8013B4F8* self) {
    fn_8013D5D4(self->unk_0x28);
    fn_800C1EA4(self->unk_0x8);
    fn_800C1EA4(self->unk_0xC);
}
