/* Functions from 0x801ED798 to 0x801ED828, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStatus {
    /* 0x0 */ u8 unk_0x0;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ u8 unk_0x8;
    /* 0x9 */ u8 unk_0x9;
} UnkStatus;

void fn_801ED798(UnkStatus* status) {
    status->unk_0x0 = 0;
    status->unk_0x4 = 0;
    status->unk_0x8 = 0;
    status->unk_0x9 = 0;
}

BOOL fn_801ED7B0(UnkStatus* status) {
    BOOL result = FALSE;

    if (status->unk_0x0 == 1 && status->unk_0x4 == 7200 && status->unk_0x8 == 'w' && status->unk_0x9 == 'c') {
        result = TRUE;
    }
    return result;
}

void fn_801ED7F0(UnkStatus* status) {
    status->unk_0x0 = 1;
    status->unk_0x4 = 0;
    status->unk_0x8 = 0;
    status->unk_0x9 = 0;
}

void fn_801ED80C(UnkStatus* status) {
    status->unk_0x0 = 1;
    status->unk_0x4 = 0;
    status->unk_0x8 = 0;
    status->unk_0x9 = 0;
}

