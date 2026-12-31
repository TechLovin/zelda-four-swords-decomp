/* Functions from 0x80219E04 to 0x80219E4C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor {
    u8 unk_0x000[0x248];
    s32 mState;
    u8 unk_0x24C[0x2B4 - 0x24C];
    s32 unk_0x2B4;
} UnkActor;

BOOL fn_80219E04(UnkActor* self) {
    BOOL result = FALSE;

    switch (self->mState) {
        case 2:
            if (self->unk_0x2B4 == 3) {
                result = TRUE;
            }
            break;
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            result = TRUE;
            break;
    }
    return result;
}
