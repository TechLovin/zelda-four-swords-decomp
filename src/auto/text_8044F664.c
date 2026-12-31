/* Functions from 0x8044F664 to 0x8044F680, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8053AF40 {
    /* 0x000 */ u8 unk_0x0[0x184];
    /* 0x184 */ s32 unk_0x184;
} UnkStruct_8053AF40;

extern UnkStruct_8053AF40* lbl_8053AF40;

s32 fn_8044F664(void) {
    if (lbl_8053AF40 != NULL) {
        return lbl_8053AF40->unk_0x184;
    }
    return 9;
}
