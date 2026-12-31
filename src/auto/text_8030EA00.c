/* Functions from 0x8030EA00 to 0x8030EA2C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8030EA00 {
    /* 0x000 */ u8 unk_0x0[0x230];
    /* 0x230 */ s32 unk_0x230;
} UnkStruct_8030EA00;

void fn_8030EA00(UnkStruct_8030EA00* self) {
    self->unk_0x230 = 7;
}

BOOL fn_8030EA0C(UnkStruct_8030EA00* self) {
    return self->unk_0x230 < 6;
}
