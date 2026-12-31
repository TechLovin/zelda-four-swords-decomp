// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xD4];
    /* 0x0D4 */ u8 unk_0x0D4;
    /* 0x0D5 */ u8 unk_0x0D5[0x15B];
    /* 0x230 */ u32 unk_0x230; // flags
    /* 0x234 */ u8 unk_0x234[0x14];
    /* 0x248 */ s32 unk_0x248; // state, set by fn_80213774
} UnkActor;

extern void fn_80213774(UnkActor* self, s32 state);

void fn_80213050(UnkActor* self) {
    if (self->unk_0x0D4 == 1 && self->unk_0x248 != 0 && !(self->unk_0x230 & 0x4000)) {
        fn_80213774(self, 4);
    }
}
