/* Functions from 0x8013C394 to 0x8013C3A4, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 pad_0x000[0x144];
    /* 0x144 */ u8 unk_0x144[1]; // size unknown
} UnkStruct_8053AB10_24;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 pad_0x00[0x24];
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;

u8* fn_8013C394(void) {
    return lbl_8053AB10->unk_0x24->unk_0x144;
}
