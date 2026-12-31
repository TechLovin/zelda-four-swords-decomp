/* Functions from 0x80214244 to 0x8021425C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_80214244_Entry {
    /* 0x00 */ u8 pad_0x00[0xC8];
} UnkStruct_80214244_Entry;

typedef struct UnkStruct_80214244 {
    /* 0x000 */ UnkStruct_80214244_Entry unk_0x000[2];
    /* 0x190 */ u8 unk_0x190; // index into unk_0x000
} UnkStruct_80214244;

UnkStruct_80214244_Entry* fn_80214244(UnkStruct_80214244* arg0) {
    return &arg0->unk_0x000[arg0->unk_0x190];
}

void fn_80214254(UnkStruct_80214244* arg0, u8 arg1) {
    arg0->unk_0x190 = arg1;
}
