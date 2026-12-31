/* Functions from 0x802BC88C to 0x802BC930, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkChild_802BC88C {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 unk_0xF4;
} UnkChild_802BC88C;

typedef struct UnkStruct_802BC88C {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ UnkChild_802BC88C* unk_0x230[4];
} UnkStruct_802BC88C;
