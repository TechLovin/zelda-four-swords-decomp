/* Functions from 0x80117498 to 0x801174C0, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_80117498 {
    /* 0x000 */ u8 unk_0x0[0x234];
    /* 0x234 */ s32 unk_0x234;
} UnkStruct_80117498;

BOOL fn_80117498(UnkStruct_80117498* arg0) {
    switch (arg0->unk_0x234) {
        case 0xC:
            return TRUE;
        default:
            return FALSE;
    }
}

s32 fn_801174B8(UnkStruct_80117498* arg0) {
    return arg0->unk_0x234;
}

