/* Functions from 0x801CAED4 to 0x801CAEF4, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_801CAED4 {
    /* 0x000 */ u8 unk_0x0[0x560];
    /* 0x560 */ s32 unk_0x560;
} UnkStruct_801CAED4;

s32 fn_801CAED4(UnkStruct_801CAED4* self, s32 arg1) {
    s32 ret = 0;

    if (self->unk_0x560 != 4 && self->unk_0x560 != arg1) {
        ret = 1;
    }
    return ret;
}
