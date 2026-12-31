// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkActor_80207ECC {
    /* 0x000 */ u8 pad_0x0[0x248];
    /* 0x248 */ s32 unk_0x248; // state, set by fn_80208244
} UnkActor_80207ECC;

void fn_80208244(UnkActor_80207ECC* self, s32 state);

#pragma exceptions on
void fn_80207ECC(UnkActor_80207ECC* self) {
    switch (self->unk_0x248) {
        case 1:
            fn_80208244(self, 3);
            break;
    }
}
