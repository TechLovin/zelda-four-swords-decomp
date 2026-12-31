/* Functions from 0x802A3D80 to 0x802A3DA4, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkPair {
    s32 unk_0x0;
    s32 unk_0x4;
} UnkPair;

typedef struct UnkStruct {
    u8 unk_0x0[0x8];
    UnkPair unk_0x8[3];
} UnkStruct;

void fn_802A3D80(UnkStruct* self) {
    self->unk_0x8[0].unk_0x0 = 10;
    self->unk_0x8[0].unk_0x4 = 0;
    self->unk_0x8[1].unk_0x0 = 10;
    self->unk_0x8[1].unk_0x4 = 0;
    self->unk_0x8[2].unk_0x0 = 10;
    self->unk_0x8[2].unk_0x4 = 0;
}
