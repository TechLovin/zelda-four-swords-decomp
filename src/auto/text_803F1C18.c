// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_803F1C18 {
    /* 0x000 */ u8 unk_0x0[0x58];
    /* 0x058 */ void* unk_0x58;
    /* 0x05C */ u8 unk_0x5C[0x168];
    /* 0x1C4 */ s32 unk_0x1C4;
    /* 0x1C8 */ s32 unk_0x1C8;
} UnkStruct_803F1C18;

void fn_8043670C(void* self, u8 arg1);

void fn_803F1C18(UnkStruct_803F1C18* self) {
    fn_8043670C(self->unk_0x58, 1);
    self->unk_0x1C8 = self->unk_0x1C4;
    self->unk_0x1C4 = 12;
}
