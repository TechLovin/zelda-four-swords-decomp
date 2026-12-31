/* Functions from 0x801F6058 to 0x801F6068, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_801F6058 {
    /* 0x0000 */ u8 unk_0x0[0x3030];
    /* 0x3030 */ s32 unk_0x3030[1]; /* real length unknown */
} UnkStruct_801F6058;

s32 fn_801F6058(UnkStruct_801F6058* self, s32 index) {
    return self->unk_0x3030[index];
}
