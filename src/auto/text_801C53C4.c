/* Functions from 0x801C53C4 to 0x801C53F8, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_801C53C4 {
    /* 0x000 */ u8 pad_0x0[0x230];
    /* 0x230 */ u32 unk_0x230; // flags
    /* 0x234 */ u8 pad_0x234[0x55C - 0x234];
    /* 0x55C */ u8 unk_0x55C;
} UnkStruct_801C53C4;

BOOL fn_801C53C4(UnkStruct_801C53C4* self) {
    u8 result = FALSE;

    if ((self->unk_0x230 & 0x40000) && self->unk_0x55C <= 20) {
        result = TRUE;
    }
    return result != FALSE;
}
