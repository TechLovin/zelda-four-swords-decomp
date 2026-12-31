/* Functions from 0x801831A8 to 0x801831E0, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_801831A8 {
    u8 pad_0x0[0xB0];
    s32 unk_0xB0;
    u8 pad_0xB4[0x230 - 0xB4];
    s32 unk_0x230;
    u8 pad_0x234[0x254 - 0x234];
    s32 unk_0x254;
    s32 unk_0x258;
} UnkStruct_801831A8;

void fn_801831A8(UnkStruct_801831A8* self) {
    if (self->unk_0x258 == 0 && self->unk_0x230 != 5) {
        self->unk_0xB0 = 0x11101;
        self->unk_0x254 = 6;
        self->unk_0x230 = 4;
    }
}
