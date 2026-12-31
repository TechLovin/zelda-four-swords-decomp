// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_804413F0 {
    u8 unk_0x0[0xC];
    u16 unk_0xC; // frame counter
    u8 unk_0xE;  // state
} UnkStruct_804413F0;

s32 fn_80231A50(void);

void fn_804413F0(UnkStruct_804413F0* self) {
    if (self->unk_0xC < 300) {
        self->unk_0xC++;
    } else if (fn_80231A50() >= 0) {
        self->unk_0xE = 2;
    }
}
