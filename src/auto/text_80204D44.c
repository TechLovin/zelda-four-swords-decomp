/* Functions from 0x80204D44 to 0x80204D6C, found by decomp-toolkit. */
#include "common.h"

typedef struct {
    u8 unk_0x0[0x94];
    u16 unk_0x94;
    u8 unk_0x96[0xC4 - 0x96];
    u8 unk_0xC4;
} UnkStruct_80204D44;

BOOL fn_80204D44(UnkStruct_80204D44* self) {
    return self->unk_0x94 == 1 || self->unk_0xC4 != 0;
}
