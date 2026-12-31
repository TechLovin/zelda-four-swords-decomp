/* Functions from 0x8018FAB4 to 0x8018FB24, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkChild_8018FAB4 {
    /* 0x00 */ u8 pad_0x00[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 pad_0x28[0xCC];
    /* 0xF4 */ u32 unk_0xF4;
} UnkChild_8018FAB4;

typedef struct UnkStruct_8018FAB4 {
    /* 0x000 */ u8 pad_0x000[0x3C0];
    /* 0x3C0 */ UnkChild_8018FAB4* unk_0x3C0[3];
} UnkStruct_8018FAB4;

