/* Functions from 0x8044C028 to 0x8044C038, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8044C028 {
    /* 0x00 */ u8 unk_0x00[0x14];
    /* 0x14 */ f32 unk_0x14;
    /* 0x18 */ u8 unk_0x18;
} UnkStruct_8044C028;

void fn_8044C028(UnkStruct_8044C028* self, f32 value) {
    self->unk_0x18 = 1;
    self->unk_0x14 = value;
}
