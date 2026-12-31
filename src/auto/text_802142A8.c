/* Functions from 0x802142A8 to 0x802142CC, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkSubStruct_802142A8 {
    /* 0x00 */ u8 unk_0x0;
    /* 0x01 */ u8 unk_0x1;
    /* 0x02 */ u8 unk_0x2;
    /* 0x03 */ u8 unk_0x3;
    /* 0x04 */ u8 unk_0x4[0xC8 - 0x4];
} UnkSubStruct_802142A8; /* size 0xC8 */

typedef struct UnkStruct_802142A8 {
    /* 0x000 */ UnkSubStruct_802142A8 unk_0x0[2];
    /* 0x190 */ u8 unk_0x190;
} UnkStruct_802142A8;

void fn_802142A8(UnkStruct_802142A8* arg0) {
    s32 i;

    arg0->unk_0x190 = 0;
    for (i = 0; i < 2; i++) {
        arg0->unk_0x0[i].unk_0x2 = 0;
        arg0->unk_0x0[i].unk_0x3 = 0;
        arg0->unk_0x0[i].unk_0x1 = 0;
    }
}
