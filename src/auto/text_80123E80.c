/* Functions from 0x80123E80 to 0x80123E9C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkState {
    /* 0x000 */ u8 unk_0x0[0x33C];
    /* 0x33C */ s32 unk_0x33C; /* current value */
    /* 0x340 */ s32 unk_0x340; /* previous value */
} UnkState;

s32 fn_80123E80(UnkState* self, s32 value) {
    self->unk_0x340 = self->unk_0x33C;
    self->unk_0x33C = value;
    return 1;
}

s32 fn_80123E94(void) {
    return 3;
}
