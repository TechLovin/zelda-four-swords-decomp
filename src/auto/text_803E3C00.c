// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_803E3C00 {
    /* 0x000 */ u8 unk_0x0[0x1BC];
    /* 0x1BC */ s32 unk_0x1BC;
    /* 0x1C0 */ u8 unk_0x1C0[0x1D4 - 0x1C0];
    /* 0x1D4 */ s32 unk_0x1D4;
    /* 0x1D8 */ s32 unk_0x1D8;
    /* 0x1DC */ u8 unk_0x1DC[0x26C - 0x1DC];
    /* 0x26C */ u8 unk_0x26C;
} UnkStruct_803E3C00;

extern void* lbl_8053AEC0;

void fn_80431A9C(void* arg0, s32 arg1, u8 arg2, s32 arg3);

void fn_803E3C00(UnkStruct_803E3C00* self) {
    if (self->unk_0x1BC == 0) {
        fn_80431A9C(lbl_8053AEC0, 0xA9, self->unk_0x1BC + 1, 0);
    } else {
        fn_80431A9C(lbl_8053AEC0, 0xC4, self->unk_0x1BC + 1, 0);
    }
    self->unk_0x26C = 0;
    self->unk_0x1D8 = self->unk_0x1D4;
    self->unk_0x1D4 = 8;
}
