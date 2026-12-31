/* Functions from 0x80414F6C to 0x80414F78, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8053AE00 {
    u8 unk_0x0[0xE0];
    s32 unk_0xE0;
} UnkStruct_8053AE00;

extern UnkStruct_8053AE00* lbl_8053AE00;

s32 fn_80414F6C(void) {
    return lbl_8053AE00->unk_0xE0;
}
