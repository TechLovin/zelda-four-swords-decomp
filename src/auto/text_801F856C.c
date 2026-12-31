/* Functions from 0x801F856C to 0x801F857C, found by decomp-toolkit. */
#include "common.h"

typedef struct {
    /* 0x00 */ u8 pad_0x00[0x08];
    /* 0x08 */ void* unk_0x08;
} UnkStruct_8053AAF8_04;

typedef struct {
    /* 0x00 */ u8 pad_0x00[0x04];
    /* 0x04 */ UnkStruct_8053AAF8_04* unk_0x04;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

void* fn_801F856C(void) {
    return lbl_8053AAF8->unk_0x04->unk_0x08;
}
