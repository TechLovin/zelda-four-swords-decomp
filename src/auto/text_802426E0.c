/* Functions from 0x802426E0 to 0x80242704, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_802426E0 {
    /* 0x000 */ u8 pad_0x0[0xD8C];
    /* 0xD8C */ s32 unk_0xD8C;
    /* 0xD90 */ u8 unk_0xD90;
} UnkStruct_802426E0;

BOOL fn_802426E0(UnkStruct_802426E0* self, s32 arg1) {
    if (self->unk_0xD8C != arg1) {
        return FALSE;
    }
    self->unk_0xD90 = TRUE;
    return TRUE;
}
