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

s32 fn_802B1D60(void) {
    u32 value = lbl_80529DEC.unk_0x222;

    if (value > 3) {
        value = -1;
    }
    return value;
}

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

void fn_802B1DE8(UnkStruct_802B1D98* self) {
    int i;

    lbl_80529DEC.unk_0x21F = 0;
    lbl_80529DEC.unk_0x220 = 0;
    self->unk_0x04 = 0;
    self->unk_0x05 = 0;
    for (i = 0; i < 0x20; i++) {
        ((u8*)0x80700000)[i] = lbl_80529DEC.unk_0x216[i];
    }
}

void fn_802B1EB0(void) {

}
