// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801E6F28 {
    /* 0x000 */ u8 unk_0x0[0x230];
    /* 0x230 */ u32 unk_0x230; // flags
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C[0x2A8 - 0x24C];
    /* 0x2A8 */ f32 unk_0x2A8;
} UnkActor_801E6F28;

void fn_80210630(UnkActor_801E6F28* self, u8 arg1, s32 arg2, s32 arg3, s32 arg4);

void fn_801E6F28(UnkActor_801E6F28* self) {
    s32 value;

    if (self->unk_0x230 & 0x8000) {
        return;
    }
    value = 0;
    if (self->unk_0x248 == 2) {
        value = self->unk_0x2A8;
    }
    fn_80210630(self, (self->unk_0x230 >> 13) & 1, 0, 0, value);
}
