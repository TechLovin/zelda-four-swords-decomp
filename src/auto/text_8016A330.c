/* Functions from 0x8016A330 to 0x8016A3BC, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8016A330 {
    /* 0x000 */ u8 unk_0x000[0x1C4];
    /* 0x1C4 */ u8 unk_0x1C4;
    /* 0x1C5 */ u8 unk_0x1C5;
    /* 0x1C6 */ u8 unk_0x1C6;
    /* 0x1C7 */ u8 unk_0x1C7;
    /* 0x1C8 */ u8 unk_0x1C8;
    /* 0x1C9 */ u8 unk_0x1C9;
    /* 0x1CA */ u8 unk_0x1CA;
    /* 0x1CB */ u8 unk_0x1CB;
    /* 0x1CC */ u8 unk_0x1CC;
    /* 0x1CD */ u8 unk_0x1CD;
    /* 0x1CE */ u8 unk_0x1CE;
    /* 0x1CF */ u8 unk_0x1CF;
    /* 0x1D0 */ u8 unk_0x1D0;
    /* 0x1D1 */ u8 unk_0x1D1;
    /* 0x1D2 */ u8 unk_0x1D2;
    /* 0x1D3 */ u8 unk_0x1D3;
    /* 0x1D4 */ u8 unk_0x1D4[0x4];
    /* 0x1D8 */ s32 unk_0x1D8;
    /* 0x1DC */ u8 unk_0x1DC;
    /* 0x1DD */ u8 unk_0x1DD;
    /* 0x1DE */ u8 unk_0x1DE[0xE];
    /* 0x1EC */ u8 unk_0x1EC;
    /* 0x1ED */ u8 unk_0x1ED;
    /* 0x1EE */ u8 unk_0x1EE;
    /* 0x1EF */ u8 unk_0x1EF;
    /* 0x1F0 */ u8 unk_0x1F0;
    /* 0x1F1 */ u8 unk_0x1F1;
    /* 0x1F2 */ u8 unk_0x1F2;
    /* 0x1F3 */ u8 unk_0x1F3;
    /* 0x1F4 */ u8 unk_0x1F4;
    /* 0x1F5 */ u8 unk_0x1F5;
} UnkStruct_8016A330;

typedef struct UnkStruct_8053AAF8_4 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 unk_0x24;
} UnkStruct_8053AAF8_4;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ UnkStruct_8053AAF8_4* unk_0x04;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

void fn_8016A330(UnkStruct_8016A330* self) {
    self->unk_0x1EC = 0;
    self->unk_0x1ED = 0;
    self->unk_0x1EE = 0;
    self->unk_0x1EF = 0;
    self->unk_0x1F0 = 0;
    self->unk_0x1F1 = 0;
    self->unk_0x1F2 = 0;
    self->unk_0x1F3 = 0;
    self->unk_0x1F4 = 0;
    self->unk_0x1F5 = 0;
    self->unk_0x1C4 = 0;
    self->unk_0x1C5 = 0;
    self->unk_0x1C6 = 0;
    self->unk_0x1C7 = 0;
    self->unk_0x1C8 = 0;
    self->unk_0x1C9 = 0;
    self->unk_0x1CA = 0;
    self->unk_0x1CB = 0;
    self->unk_0x1CC = 0;
    self->unk_0x1CD = 0;
    self->unk_0x1CE = 0;
    self->unk_0x1CF = 0;
    self->unk_0x1D1 = 0;
    self->unk_0x1D2 = 0;
    self->unk_0x1D3 = 0;
    self->unk_0x1D8 = -1;
    self->unk_0x1DC = 0;
    self->unk_0x1DD = 0;
}

s32 fn_8016A3AC(void) {
    return lbl_8053AAF8->unk_0x04->unk_0x24;
}

