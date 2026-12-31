/* Functions from 0x802B1D60 to 0x802B1EB4, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x216];
    /* 0x216 */ u8 unk_0x216[9];
    /* 0x21F */ u8 unk_0x21F;
    /* 0x220 */ u8 unk_0x220;
    /* 0x221 */ u8 unk_0x221;
    /* 0x222 */ u8 unk_0x222;
    /* 0x223 */ u8 unk_0x223[0x131];
} UnkStruct_80529DEC; // size 0x354

typedef struct UnkStruct_802B1D98 {
    /* 0x00 */ u8 unk_0x00[4];
    /* 0x04 */ u8 unk_0x04;
    /* 0x05 */ u8 unk_0x05;
    /* 0x06 */ u8 unk_0x06;
} UnkStruct_802B1D98;

extern UnkStruct_80529DEC lbl_80529DEC;

BOOL fn_802B1D7C(void) {
    return lbl_80529DEC.unk_0x221 != 0;
}

void fn_802B1D98(UnkStruct_802B1D98* self) {
    lbl_80529DEC.unk_0x221 = 0;
    self->unk_0x06 = 0;
}

BOOL fn_802B1DB0(void) {
    return lbl_80529DEC.unk_0x220 != 0;
}

BOOL fn_802B1DCC(void) {
    return lbl_80529DEC.unk_0x21F != 0;
}

void fn_802B1EB0(void) {

}
