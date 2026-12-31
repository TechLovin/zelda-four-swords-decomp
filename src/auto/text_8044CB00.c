/* Functions from 0x8044CB00 to 0x8044CB08, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8044CB00 {
    /* 0x000 */ u8 pad_0x0[0x140];
    /* 0x140 */ u8 unk_0x140;
} UnkStruct_8044CB00;

u8 fn_8044CB00(UnkStruct_8044CB00* arg0) {
    return arg0->unk_0x140;
}
