/* Functions from 0x802DEE2C to 0x802DF234, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkData {
    /* 0x00000 */ u8 unk_0x0[0x178];
    /* 0x00178 */ s32 unk_0x178[10][10];
    /* 0x00308 */ u8 unk_0x308[32];
    /* 0x00328 */ u8 unk_0x328[32];
    /* 0x00348 */ s32 unk_0x348[8][4];
    /* 0x003C8 */ s64 unk_0x3C8[10][10];
    /* 0x006E8 */ s64 unk_0x6E8[10][10];
    /* 0x00A08 */ s64 unk_0xA08[10][10];
    /* 0x00D28 */ s64 unk_0xD28[10][10];
    /* 0x01048 */ u8 unk_0x1048[0x6748 - 0x1048];
    /* 0x06748 */ s32 unk_0x6748[8];
    /* 0x06768 */ u8 unk_0x6768[0xFD68 - 0x6768];
    /* 0x0FD68 */ s32 unk_0xFD68[10][10][4][8];
    /* 0x12F68 */ s32 unk_0x12F68[32];
    /* 0x12FE8 */ s32 unk_0x12FE8[32];
} UnkData;

typedef struct UnkDataHolder {
    /* 0x0 */ u8 unk_0x0[0xC];
    /* 0xC */ UnkData* unk_0xC;
} UnkDataHolder;

typedef struct UnkStruct_8053AAF8 {
    /* 0x0 */ u8 unk_0x0[0x4];
    /* 0x4 */ UnkDataHolder* unk_0x4;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

void fn_802DEE2C(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s32 slot;
    s32 index;
    s32 row;
    s32 column;

    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            lbl_8053AAF8->unk_0x4->unk_0xC->unk_0x178[i][j] = 0;
            lbl_8053AAF8->unk_0x4->unk_0xC->unk_0x3C8[i][j] = 0;
            lbl_8053AAF8->unk_0x4->unk_0xC->unk_0x6E8[i][j] = 0;
            lbl_8053AAF8->unk_0x4->unk_0xC->unk_0xA08[i][j] = 0;
            lbl_8053AAF8->unk_0x4->unk_0xC->unk_0xD28[i][j] = 0;
        }
    }

    for (slot = 0, index = 0; slot < 32; slot++, index++) {
        lbl_8053AAF8->unk_0x4->unk_0xC->unk_0x308[slot] = 0;
        lbl_8053AAF8->unk_0x4->unk_0xC->unk_0x328[slot] = 0xFF;
        lbl_8053AAF8->unk_0x4->unk_0xC->unk_0x12F68[index] = 0;
        lbl_8053AAF8->unk_0x4->unk_0xC->unk_0x12FE8[index] = 0;
    }

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 4; j++) {
            lbl_8053AAF8->unk_0x4->unk_0xC->unk_0x348[i][j] = 0;
        }
    }

    for (i = 0; i < 8; i++) {
        lbl_8053AAF8->unk_0x4->unk_0xC->unk_0x6748[i] = 0;
    }

    for (row = 0; row < 10; row++) {
        for (column = 0; column < 10; column++) {
            for (k = 0; k < 4; k++) {
                for (l = 0; l < 8; l++) {
                    lbl_8053AAF8->unk_0x4->unk_0xC->unk_0xFD68[row][column][k][l] = 0;
                }
            }
        }
    }
}
