// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_80207E24 {
    /* 0x000 */ u8 pad_0x0[0x248];
    /* 0x248 */ s32 unk_0x248; // state, set by fn_80208244
} UnkActor_80207E24;

void fn_80208244(UnkActor_80207E24* self, s32 state);

void fn_80207E24(UnkActor_80207E24* self) {
    switch (self->unk_0x248) {
    case 4:
        fn_80208244(self, 2);
        break;
    }
}
