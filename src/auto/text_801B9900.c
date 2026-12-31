// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_801B9900 {
    /* 0x000 */ u8 unk_0x0[0xFC];
    /* 0x0FC */ s32 unk_0xFC;
    /* 0x100 */ u8 unk_0x100[0x108 - 0x100];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ u32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248;
} UnkStruct_801B9900;

void fn_801CE2BC(UnkStruct_801B9900* self, s32 arg1);

void fn_801B9900(UnkStruct_801B9900* self, s32 arg1) {
    u8 result = FALSE;

    if (self->unk_0x248 == 3 ||
        (self->unk_0x108 > 0 && ((self->unk_0x230 & 7) == 0 || self->unk_0xFC != 5))) {
        result = TRUE;
    }
    if (result) {
        fn_801CE2BC(self, arg1);
    }
}
