/* Functions from 0x80265D68 to 0x80265DB0, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_80265D68 {
    /* 0x000 */ u8 unk_0x0[0xCA0];
    /* 0xCA0 */ u8 unk_0xCA0;
} UnkStruct_80265D68;

void fn_80265D68(UnkStruct_80265D68* self) {
    if (self->unk_0xCA0 >= 8) {
        self->unk_0xCA0 -= 8;
    } else {
        self->unk_0xCA0 = 0;
    }
}

void fn_80265D8C(UnkStruct_80265D68* self) {
    if (self->unk_0xCA0 <= 0xFF - 8) {
        self->unk_0xCA0 += 8;
    } else {
        self->unk_0xCA0 = 0xFF;
    }
}

