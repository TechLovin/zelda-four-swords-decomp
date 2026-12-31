/* Functions from 0x802ABDDC to 0x802ABE18, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkGlobal {
    u8 pad_0x0[0x58];
    s32 unk_0x58;
} UnkGlobal;

typedef struct UnkActor {
    u8 pad_0x0[0x90];
    u32 unk_0x90;
    u8 pad_0x94[0x230 - 0x94];
    s32 unk_0x230;
    s32 unk_0x234;
    s32 unk_0x238;
    u8 pad_0x23C[0x240 - 0x23C];
    u8 unk_0x240;
    s32 unk_0x244;
} UnkActor;

extern UnkGlobal* lbl_8053AF80;
