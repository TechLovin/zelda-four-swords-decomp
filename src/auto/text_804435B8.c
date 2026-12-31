/* Functions from 0x804435B8 to 0x804435E4, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct {
    /* 0x00 */ u8 unk_0x0[0x10];
    /* 0x10 */ s16 unk_0x10;
    /* 0x12 */ s16 unk_0x12;
    /* 0x14 */ u8 unk_0x14;
    /* 0x15 */ u8 unk_0x15;
} UnkStruct;

void fn_804435B8(UnkStruct* self) {
    if (self->unk_0x10 > 0) {
        self->unk_0x10--;
    } else {
        self->unk_0x10 = 0;
        self->unk_0x15 = 1;
    }
}
