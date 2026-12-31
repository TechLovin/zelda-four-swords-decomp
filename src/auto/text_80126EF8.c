/* Functions from 0x80126EF8 to 0x80126F1C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x230];
    /* 0x230 */ s32 unk_0x230;
} UnkActor;

BOOL fn_80126EF8(UnkActor* self) {
    if (self->unk_0x230 == 1 || self->unk_0x230 == 12) {
        return TRUE;
    }
    return FALSE;
}
