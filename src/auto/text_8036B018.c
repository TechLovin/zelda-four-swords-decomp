/* Functions from 0x8036B018 to 0x8036B03C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x240];
    /* 0x240 */ s32 unk_0x240;
} UnkActor;

BOOL fn_8036B018(UnkActor* self) {
    if (self->unk_0x240 == 0x11 || self->unk_0x240 == 0x26) {
        return TRUE;
    }
    return FALSE;
}
