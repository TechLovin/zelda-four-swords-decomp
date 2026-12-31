/* Functions from 0x8012F008 to 0x8012F02C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x230];
    /* 0x230 */ s32 unk_0x230;
} UnkActor;

BOOL fn_8012F008(UnkActor* self) {
    switch (self->unk_0x230) {
        case 1:
            return TRUE;
        case 0:
        default:
            return FALSE;
    }
}
