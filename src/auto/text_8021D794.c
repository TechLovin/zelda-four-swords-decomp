/* Functions from 0x8021D794 to 0x8021D7A8, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8021D794 {
    /* 0x000 */ u8 unk_0x0[0x248];
    /* 0x248 */ s32 unk_0x248;
} UnkStruct_8021D794;

BOOL fn_8021D794(UnkStruct_8021D794* self) {
    return self->unk_0x248 == 5;
}
