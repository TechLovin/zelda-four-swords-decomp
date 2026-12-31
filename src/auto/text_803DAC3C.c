/* Functions from 0x803DAC3C to 0x803DAC58, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8053ADD0 {
    u8 pad_0x00[0x68];
    s32 unk_0x68;
} UnkStruct_8053ADD0;

extern UnkStruct_8053ADD0* lbl_8053ADD0;

s32 fn_803DAC3C(void) {
    if (lbl_8053ADD0 != NULL) {
        return lbl_8053ADD0->unk_0x68;
    }
    return 2;
}
