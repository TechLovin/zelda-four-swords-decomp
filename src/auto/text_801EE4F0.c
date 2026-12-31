/* Functions from 0x801EE4F0 to 0x801EE508, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_801EE4F0 {
    /* 0x00 */ u8 unk_0x00[0xC0];
    /* 0xC0 */ s32 unk_0xC0;
} UnkStruct_801EE4F0;

extern const f32 lbl_8046A00C[5];

f32 fn_801EE4F0(UnkStruct_801EE4F0* self) {
    return lbl_8046A00C[self->unk_0xC0];
}
