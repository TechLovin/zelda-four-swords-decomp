/* Functions from 0x801C1440 to 0x801C14A8, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_801C1440 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ s32 count;
    /* 0x10 */ s32 entries[16];
    /* 0x50 */ s32 unk_0x50;
} UnkStruct_801C1440;

void fn_801C1440(UnkStruct_801C1440* self, s32 value) {
    s32 i = 0;
    s32* entry = self->entries;
    u8 found = FALSE;

    if (self->count > 0) {
        for (; i < self->count; i++) {
            if (!found) {
                if (value == *entry) {
                    found = TRUE;
                }
            } else {
                entry[-1] = *entry;
            }
            entry++;
        }

        if (found) {
            self->count--;
        }
    }
}
#pragma cplusplus reset
