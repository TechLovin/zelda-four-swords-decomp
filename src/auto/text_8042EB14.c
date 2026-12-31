/* Functions from 0x8042EB14 to 0x8042EB24, found by decomp-toolkit. */
#include "common.h"

typedef struct {
    /* 0x00 */ u8 pad_0x00[0x10];
    /* 0x10 */ u16 unk_0x10;
    /* 0x12 */ u8 unk_0x12;
} UnkStruct_8042EB14;

void fn_8042EB14(UnkStruct_8042EB14* self) {
    self->unk_0x10 = 0;
    self->unk_0x12 = 0;
}
