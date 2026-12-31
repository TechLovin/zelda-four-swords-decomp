// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_801BB8B4 {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ u32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x2B8 - 0x234];
    /* 0x2B8 */ s32 unk_0x2B8;
    /* 0x2BC */ u8 unk_0x2BC[0x2C4 - 0x2BC];
    /* 0x2C4 */ s32 unk_0x2C4;
} UnkStruct_801BB8B4;

u8 fn_8022DCD8(s32 player);
u8 fn_8022DD74(s32 player);

void fn_801BB8B4(UnkStruct_801BB8B4* self) {
    if (self->unk_0x2B8 >= 0 && fn_8022DCD8(self->unk_0x2B8)) {
        if (!fn_8022DD74(self->unk_0x2B8)) {
            self->unk_0x230 |= 0x8000;
            self->unk_0x2C4 = self->unk_0x2B8;
        }
        self->unk_0x2B8 = -1;
    }
}
