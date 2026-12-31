/* Functions from 0x804310BC to 0x804310CC, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_804310BC {
    /* 0x00 */ u8 unk_0x00[0xE8];
    /* 0xE8 */ u16 unk_0xE8;
    /* 0xEA */ u8 unk_0xEA[2];
    /* 0xEC */ u8 unk_0xEC;
} UnkStruct_804310BC;

void fn_804310BC(UnkStruct_804310BC* self) {
    self->unk_0xE8 = 0;
    self->unk_0xEC = 0;
}
