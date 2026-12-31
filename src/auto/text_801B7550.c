/* Functions from 0x801B7550 to 0x801B7560, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8053AB10_2C {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ u8 unk_0x0C;
} UnkStruct_8053AB10_2C;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x2C];
    /* 0x2C */ UnkStruct_8053AB10_2C* unk_0x2C;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;

u8 fn_801B7550(void) {
    return lbl_8053AB10->unk_0x2C->unk_0x0C;
}
