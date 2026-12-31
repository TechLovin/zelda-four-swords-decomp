// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_803F59A0 {
    /* 0x000 */ u8 unk_0x000[0x58];
    /* 0x058 */ void* unk_0x058;
    /* 0x05C */ u8 unk_0x05C[0x14C];
    /* 0x1A8 */ s32 unk_0x1A8;
    /* 0x1AC */ u8 unk_0x1AC[0x20];
    /* 0x1CC */ s32 unk_0x1CC;
    /* 0x1D0 */ u8 unk_0x1D0[0x8E];
    /* 0x25E */ u8 unk_0x25E;
} UnkStruct_803F59A0;

extern void* lbl_8053AF80;

BOOL fn_804366B8(void* self);
void fn_80458880(void* self, u32 arg1, s8 arg2);

void fn_803F59A0(UnkStruct_803F59A0* self) {
    if (fn_804366B8(self->unk_0x058)) {
        if (self->unk_0x25E == 0) {
            self->unk_0x1CC = 7;
            self->unk_0x25E = 1;
        }
        self->unk_0x1A8 = 0;
        fn_80458880(lbl_8053AF80, 11, -1);
    }
}
