// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8013B4C0 {
    u8 unk_0x0[0x20];
    void* unk_0x20;
    u8 unk_0x24[0x4];
    void* unk_0x28;
} UnkStruct_8013B4C0;

void fn_8013D5B0(void*);
void fn_802FF548(void*);

void fn_8013B4C0(UnkStruct_8013B4C0* self) {
    fn_8013D5B0(self->unk_0x28);
    fn_802FF548(self->unk_0x20);
}
