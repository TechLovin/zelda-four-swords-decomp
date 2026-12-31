/* Functions from 0x801902C0 to 0x801902D0, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8053AAF8_4 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ s32 unk_0x20;
} UnkStruct_8053AAF8_4;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ UnkStruct_8053AAF8_4* unk_0x04;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

s32 fn_801902C0(void) {
    return lbl_8053AAF8->unk_0x04->unk_0x20;
}
