/* Functions from 0x80113E98 to 0x80113EC4, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x23C];
    /* 0x23C */ s32 unk_0x23C;
} UnkActor;

BOOL fn_80113E98(UnkActor* self) {
    switch (self->unk_0x23C) {
        case 0xA:
        case 0x11:
            return TRUE;
        default:
            return FALSE;
    }
}
