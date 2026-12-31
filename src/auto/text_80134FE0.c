// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80134FE0 {
    /* 0x00 */ u8 unk_0x00[0x94];
    /* 0x94 */ u8 unk_0x94;
    /* 0x95 */ u8 unk_0x95;
} UnkStruct_80134FE0;

extern void* lbl_8053AF80;

void fn_80458658(void* self, u8 arg1);

void fn_80134FE0(UnkStruct_80134FE0* self, u8 arg1) {
    self->unk_0x94 = arg1;
    if (self->unk_0x94 == 1) {
        fn_80458658(lbl_8053AF80, self->unk_0x94);
    } else {
        self->unk_0x95 = 1;
    }
}
