/* Functions from 0x80121DB0 to 0x80121DC8, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_80121DB0 {
    /* 0x000 */ u8 unk_0x0[0x269];
    /* 0x269 */ u8 unk_0x269;
    /* 0x26A */ u8 unk_0x26A;
    /* 0x26B */ u8 unk_0x26B;
} UnkStruct_80121DB0;

BOOL fn_80121DB0(UnkStruct_80121DB0* self) {
    self->unk_0x26A = 0;
    self->unk_0x26B = 0;
    self->unk_0x269 = 0;
    return TRUE;
}
