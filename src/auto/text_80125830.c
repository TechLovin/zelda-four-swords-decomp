/* Functions from 0x80125830 to 0x80125858, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_80125830 {
    /* 0x000 */ u8 unk_0x000[0x33C];
    /* 0x33C */ s32 unk_0x33C;
} UnkStruct_80125830;

BOOL fn_80125830(UnkStruct_80125830* self) {
    switch (self->unk_0x33C) {
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            return TRUE;
        default:
            return FALSE;
    }
}
