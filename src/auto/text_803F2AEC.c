// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_803F2AEC {
    /* 0x000 */ u8 unk_0x0[0x1AC];
    /* 0x1AC */ s32 unk_0x1AC;
    /* 0x1B0 */ u8 unk_0x1B0[0x1C4 - 0x1B0];
    /* 0x1C4 */ s32 unk_0x1C4;
    /* 0x1C8 */ s32 unk_0x1C8;
    /* 0x1CC */ u8 unk_0x1CC[0x25C - 0x1CC];
    /* 0x25C */ u8 unk_0x25C;
} UnkStruct_803F2AEC;

extern void* lbl_8053AEC0;

void fn_80431A9C(void* arg0, s32 arg1, u8 arg2, s32 arg3);

void fn_803F2AEC(UnkStruct_803F2AEC* self) {
    fn_80431A9C(lbl_8053AEC0, 0xC4, self->unk_0x1AC + 2, 0);
    self->unk_0x25C = 0;
    self->unk_0x1C8 = self->unk_0x1C4;
    self->unk_0x1C4 = 6;
}
