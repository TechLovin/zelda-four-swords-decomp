/* Functions from 0x8025BDC8 to 0x8025BDD8, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8025BDC8 {
    /* 0x000 */ u8 unk_0x0[0x40C];
    /* 0x40C */ s32 unk_0x40C;
    /* 0x410 */ u8 unk_0x410[0x458 - 0x410];
    /* 0x458 */ u8 unk_0x458;
} UnkStruct_8025BDC8;

void fn_8025BDC8(UnkStruct_8025BDC8* arg0) {
    arg0->unk_0x458 = 0;
    arg0->unk_0x40C = 0;
}
