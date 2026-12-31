/* Functions from 0x80132AE0 to 0x80132B10, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x234];
    /* 0x234 */ s32 unk_0x234;
} UnkActor;

BOOL fn_80132AE0(UnkActor* self) {
    switch (self->unk_0x234) {
        case 0x15:
        case 0x19:
        case 0x1A:
            return TRUE;
        default:
            return FALSE;
    }
}
