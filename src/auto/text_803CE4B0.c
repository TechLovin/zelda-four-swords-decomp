/* Functions from 0x803CE4B0 to 0x803CE4CC, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8053ADB0 {
    /* 0x000 */ u8 unk_0x0[0x1A8];
    /* 0x1A8 */ s32 unk_0x1A8;
} UnkStruct_8053ADB0;

extern UnkStruct_8053ADB0* lbl_8053ADB0;

s32 fn_803CE4B0(void) {
    if (lbl_8053ADB0 != NULL) {
        return lbl_8053ADB0->unk_0x1A8;
    }
    return 3;
}
