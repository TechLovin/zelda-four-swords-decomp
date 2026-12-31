/* Functions from 0x80215558 to 0x80215594, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_80215558 {
    /* 0x0 */ u8 unk_0x0;
    /* 0x1 */ u8 unk_0x1;
    /* 0x2 */ u8 unk_0x2;
    /* 0x3 */ u8 unk_0x3;
    /* 0x4 */ u16 unk_0x4;
} UnkStruct_80215558;

void fn_80215558(UnkStruct_80215558* self, u8 value) {
    self->unk_0x0 = 1;
    self->unk_0x1 = value;
    self->unk_0x2 = value;
    self->unk_0x3 = 0;
    self->unk_0x4 = 0;
}

void fn_80215578(UnkStruct_80215558* self) {
    self->unk_0x0 = 0;
    self->unk_0x1 = 0;
    self->unk_0x2 = 0;
    self->unk_0x3 = 0;
    self->unk_0x4 = 0;
}

