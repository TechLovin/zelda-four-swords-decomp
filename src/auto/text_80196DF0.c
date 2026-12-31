/* Functions from 0x80196DF0 to 0x80196E14, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x0[0x24F];
    /* 0x24F */ u8 unk_0x24F;
} UnkStruct_80529DEC;

typedef struct UnkClass_8053AED0 {
    /* 0x00 */ u8 unk_0x0[0xDC];
    /* 0xDC */ u8 unk_0xDC; // flags
} UnkClass_8053AED0;

extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkClass_8053AED0* lbl_8053AED0; /* global instance */

u8 fn_80196DF0(void) {
    return lbl_80529DEC.unk_0x24F;
}

void fn_80196E00(void) {
    lbl_8053AED0->unk_0xDC |= 0x10;
}

