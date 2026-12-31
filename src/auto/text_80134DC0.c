/* Functions from 0x80134DC0 to 0x80134DE4, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_80134DC0 {
    /* 0x00 */ u8 unk_0x0[0x86];
    /* 0x86 */ u8 unk_0x86;
} UnkStruct_80134DC0;

void fn_80134DC0(UnkStruct_80134DC0* arg0) {
    if (arg0->unk_0x86 == 0) {
        arg0->unk_0x86 = 1;
    } else {
        arg0->unk_0x86 = 0;
    }
}
