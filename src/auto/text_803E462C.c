// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_803E462C {
    /* 0x00 */ u8 unk_0x00[0x5C];
    /* 0x5C */ void* unk_0x5C;
} UnkStruct_803E462C;

extern void fn_80436668(void* self);

void fn_803E462C(UnkStruct_803E462C* self) {
    fn_80436668(self->unk_0x5C);
}
