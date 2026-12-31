/* Functions from 0x80121040 to 0x80121074, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_80121040 {
    /* 0x000 */ u8 unk_0x0[0x33C];
    /* 0x33C */ s32 unk_0x33C;
} UnkStruct_80121040;

BOOL fn_80121040(UnkStruct_80121040* self) {
    switch (self->unk_0x33C) {
        case 7:
        case 9:
        case 10:
        case 11:
        case 12:
            return TRUE;
        case 8:
        default:
            return FALSE;
    }
}
