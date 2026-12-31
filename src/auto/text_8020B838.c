/* Functions from 0x8020B838 to 0x8020B848, found by decomp-toolkit. */
#include "common.h"
typedef struct UnkStruct_8020A008 {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ u32 unk_0x230; // flags
} UnkStruct_8020A008;


void fn_8020B838(UnkStruct_8020A008* arg0) {
    arg0->unk_0x230 |= 0x80;
}
