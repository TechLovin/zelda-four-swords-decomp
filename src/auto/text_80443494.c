/* Functions from 0x80443494 to 0x804434B8, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct {
    /* 0x00 */ u8 unk_0x0[0x12];
    /* 0x12 */ s16 unk_0x12;
    /* 0x14 */ u8 unk_0x14;
    /* 0x15 */ u8 unk_0x15;
} UnkStruct;

void fn_80443494(UnkStruct* self) {
    if (self->unk_0x12 > 0) {
        self->unk_0x12--;
    } else {
        self->unk_0x15 = 3;
    }
}
