// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_80207E58 {
    /* 0x000 */ u8 unk_0x0[0x248];
    /* 0x248 */ s32 unk_0x248; // state, set by fn_80208244
    /* 0x24C */ u8 unk_0x24C[0xFE];
    /* 0x34A */ u8 unk_0x34A; // total of the random steps added on entering state 3
} UnkActor_80207E58;

void fn_80208244(UnkActor_80207E58* self, s32 state);

BOOL fn_80207E58(UnkActor_80207E58* self) {
    BOOL result = FALSE;

    switch (self->unk_0x248) {
        case 3:
            if (self->unk_0x34A >= 10) {
                fn_80208244(self, 6);
                result = TRUE;
            } else {
                fn_80208244(self, 2);
            }
            break;
        case 6:
            result = TRUE;
            break;
    }
    return result;
}
