/* Functions from 0x80261468 to 0x80261480, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_80261468 {
    /* 0x000 */ u8 unk_0x0[0xD74];
    /* 0xD74 */ s32 unk_0xD74;
} UnkStruct_80261468;

void fn_80261468(UnkStruct_80261468* self) {
    if (self->unk_0xD74 > 0) {
        self->unk_0xD74--;
    }
}
