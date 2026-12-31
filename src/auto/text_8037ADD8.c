/* Functions from 0x8037ADD8 to 0x8037AE60, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_8053AF40 {
    /* 0x000 */ u8 unk_0x0[0x13F];
    /* 0x13F */ u8 unk_0x13F;
} UnkStruct_8053AF40;

typedef struct UnkStruct_8053AF48 {
    /* 0x00 */ u8 unk_0x0[0x54];
    /* 0x54 */ u8 unk_0x54;
} UnkStruct_8053AF48;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AF40* lbl_8053AF40;
extern UnkStruct_8053AF48* lbl_8053AF48;

u8 fn_8037ADD8(void) {
    if (lbl_8053AAF8->unk_0x7F) {
        return lbl_8053AF40->unk_0x13F;
    } else {
        return lbl_8053AF48->unk_0x54;
    }
}

void fn_8037AE00(void) {
    if (lbl_8053AAF8->unk_0x7F) {
        lbl_8053AF40->unk_0x13F = 0;
    } else {
        lbl_8053AF48->unk_0x54 = 0;
    }
}

void fn_8037AE30(void* self) {
    if (lbl_8053AAF8->unk_0x7F) {
        lbl_8053AF40->unk_0x13F = 1;
    } else {
        lbl_8053AF48->unk_0x54 = 1;
    }
}

