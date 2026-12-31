/* Functions from 0x8021F914 to 0x8021F924, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8021F914 {
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ s32 unk_0x04;
} UnkStruct_8021F914;

void fn_8021F914(UnkStruct_8021F914* self, s32 arg1) {
    self->unk_0x04 = 0;
    self->unk_0x00 = arg1;
}
