/* Functions from 0x8027EDDC to 0x8027EEB4, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8027EDDC {
    /* 0x000 */ u8 pad_0x0[0x3F8];
    /* 0x3F8 */ u8 unk_0x3F8;
    /* 0x3F9 */ u8 unk_0x3F9;
    /* 0x3FA */ u8 pad_0x3FA[0x2];
    /* 0x3FC */ u8 unk_0x3FC;
    /* 0x3FD */ u8 unk_0x3FD;
} UnkStruct_8027EDDC;

void fn_8027EDDC(UnkStruct_8027EDDC* self) {
    if (self->unk_0x3FC < 8) {
        self->unk_0x3FD = 0;
    } else if (self->unk_0x3FC < 16) {
        self->unk_0x3FD = 1;
    } else if (self->unk_0x3FC < 24) {
        self->unk_0x3FD = 2;
    } else if (self->unk_0x3FC < 30) {
        self->unk_0x3FD = 3;
    } else if (self->unk_0x3FC < 36) {
        self->unk_0x3FD = 4;
    } else if (self->unk_0x3FC < 42) {
        self->unk_0x3FD = 5;
    } else if (self->unk_0x3FC < 48) {
        self->unk_0x3FD = 4;
    } else {
        self->unk_0x3FD = 3;
    }
    self->unk_0x3FC++;
}

void fn_8027EE84(UnkStruct_8027EDDC* self) {
    self->unk_0x3F8++;
    if (self->unk_0x3F8 >= 16) {
        self->unk_0x3F8 = 0;
    }
    self->unk_0x3F9 = self->unk_0x3F8 / 2;
}

