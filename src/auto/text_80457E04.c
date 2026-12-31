// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80457E04 {
    /* 0x00 */ u8 unk_0x0[0x8B];
    /* 0x8B */ u8 unk_0x8B;
    /* 0x8C */ u8 unk_0x8C;
} UnkStruct_80457E04;

void fn_80458744(UnkStruct_80457E04* self, s32 state);

void fn_80457E04(UnkStruct_80457E04* self, u8 arg1) {
    if (self->unk_0x8C == 0 && self->unk_0x8B == 0) {
        if (arg1) {
            fn_80458744(self, 3);
        } else {
            fn_80458744(self, 0);
        }
    }
}
