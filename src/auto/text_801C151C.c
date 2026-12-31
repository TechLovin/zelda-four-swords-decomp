/* Functions from 0x801C151C to 0x801C1544, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_801C151C {
    /* 0x00 */ s16 unk_0x00;
    /* 0x02 */ s16 unk_0x02;
    /* 0x04 */ s16 unk_0x04;
    /* 0x06 */ s16 unk_0x06;
    /* 0x08 */ s16 unk_0x08;
    /* 0x0C */ s32 unk_0x0C;
    /* 0x10 */ u8 unk_0x10[0x40];
    /* 0x50 */ s32 unk_0x50;
} UnkStruct_801C151C;

void fn_801C151C(UnkStruct_801C151C* self) {
    self->unk_0x00 = 0;
    self->unk_0x02 = 0;
    self->unk_0x04 = 0;
    self->unk_0x06 = 0;
    self->unk_0x08 = 0;
    self->unk_0x0C = 0;
    self->unk_0x50 = -1;
}
