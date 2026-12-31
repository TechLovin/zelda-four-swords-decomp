// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_803F358C {
    /* 0x00 */ u8 unk_0x00[0x58];
    /* 0x58 */ void* unk_0x58;
} UnkStruct_803F358C;

void fn_80436668(void* self);

void fn_803F358C(UnkStruct_803F358C* self) {
    fn_80436668(self->unk_0x58);
}
