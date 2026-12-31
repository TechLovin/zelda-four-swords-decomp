// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80443064 {
    /* 0x000 */ u8 pad_0x0[0x90];
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 pad_0x94[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 pad_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
} UnkStruct_80443064;

extern u8 fn_802308E0(u32 arg0);

void fn_80443064(UnkStruct_80443064* self) {
    if (!fn_802308E0(self->unk_0x90 >> 28)) {
        self->unk_0x11C = 0;
    }
    self->unk_0x230 = 0;
    self->unk_0x234 = 1;
}
