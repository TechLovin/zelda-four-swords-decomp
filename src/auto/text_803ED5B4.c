// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_803ED5B4 {
    /* 0x000 */ u8 unk_0x000[0x1B8];
    /* 0x1B8 */ s32 unk_0x1B8;
    /* 0x1BC */ u8 unk_0x1BC[0x20];
    /* 0x1DC */ s32 unk_0x1DC;
    /* 0x1E0 */ u8 unk_0x1E0[0x8E];
    /* 0x26E */ u8 unk_0x26E;
} UnkStruct_803ED5B4;

extern void* lbl_8053AF80;

void fn_80458880(void* self, u32 arg1, s8 arg2);

void fn_803ED5B4(UnkStruct_803ED5B4* self) {
    if (self->unk_0x26E == 0) {
        self->unk_0x1DC = 9;
        self->unk_0x26E = 1;
    }
    self->unk_0x1B8 = 1;
    fn_80458880(lbl_8053AF80, 11, -1);
}
