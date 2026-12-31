/* Functions from 0x8024CA0C to 0x8024CA20, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8024CA0C {
    /* 0x000 */ u8 pad_0x000[0xD44];
    /* 0xD44 */ s32 unk_0xD44;
} UnkStruct_8024CA0C;

BOOL fn_8024CA0C(UnkStruct_8024CA0C* self, s32 arg1) {
    return self->unk_0xD44 == arg1;
}
