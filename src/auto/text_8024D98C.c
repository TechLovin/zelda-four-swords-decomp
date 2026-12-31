/* Functions from 0x8024D98C to 0x8024D99C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8024D98C {
    /* 0x000 */ u8 unk_0x000[0x455];
    /* 0x455 */ u8 unk_0x455;
} UnkStruct_8024D98C;

BOOL fn_8024D98C(UnkStruct_8024D98C* arg0) {
    arg0->unk_0x455 = TRUE;
    return TRUE;
}
