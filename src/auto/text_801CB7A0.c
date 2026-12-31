/* Functions from 0x801CB7A0 to 0x801CB85C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_801CB7A0 {
    /* 0x00 */ u8 unk_0x0[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 unk_0xF4;
} UnkStruct_801CB7A0;

void fn_801CB7A0(UnkStruct_801CB7A0* self) {
    if (self != NULL) {
        self->unk_0xF4 |= 0x40;
        self->unk_0xF4 |= 1;
        self->unk_0x24 = 1;
    }
}
