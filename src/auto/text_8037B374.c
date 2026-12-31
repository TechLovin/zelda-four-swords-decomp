/* Functions from 0x8037B374 to 0x8037B3E0, found by decomp-toolkit. */
#include "common.h"

typedef struct PSVec3f {
    /* 0x0 */ __vec2x32float__ xy;
    /* 0x8 */ f32 z;
} PSVec3f; // size 0xC

typedef struct UnkStruct_8037B374 {
    /* 0x000 */ u8 unk_0x0[0xC];
    /* 0x00C */ PSVec3f unk_0xC;
    /* 0x018 */ u8 unk_0x18[0x21C];
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0xC];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C[0x27];
    /* 0x273 */ u8 unk_0x273;
} UnkStruct_8037B374;

extern const u8 lbl_8053A20C[2];
