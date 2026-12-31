/* Functions from 0x80308D0C to 0x80309014, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkEntry_80504A38 {
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ u8 unk_0x08[0x4];
    /* 0x0C */ s32 unk_0x0C;
    /* 0x10 */ u8 unk_0x10[0x14];
    /* 0x24 */ u8 unk_0x24;
    /* 0x25 */ u8 unk_0x25;
} UnkEntry_80504A38; /* size 0x28 */

extern UnkEntry_80504A38 lbl_80504A38[4][16];
extern UnkEntry_80504A38 lbl_80505438[4][40];

void fn_80308D0C(void) {
    s32 i;
    u32 j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 16; j++) {
            lbl_80504A38[i][j].unk_0x24 = 0;
            lbl_80504A38[i][j].unk_0x25 = 0;
            lbl_80504A38[i][j].unk_0x00 = 0;
            lbl_80504A38[i][j].unk_0x04 = -1;
        }
        for (j = 0; j < 40; j++) {
            lbl_80505438[i][j].unk_0x24 = 0;
            lbl_80505438[i][j].unk_0x25 = 0;
            lbl_80505438[i][j].unk_0x00 = 0;
            lbl_80505438[i][j].unk_0x04 = -1;
            lbl_80505438[i][j].unk_0x0C = -1;
        }
    }
}

void fn_80308E90(void) {
    fn_80308D0C();
}

