/* Functions from 0x801300B4 to 0x801300EC, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkSingleton {
    /* 0x0 */ s32 mEntries[1];
    /* 0x4 */ s32 mCount;
} UnkSingleton;

void fn_801300B4(UnkSingleton* self, s32 value) {
    if (value > 0) {
        self->mEntries[self->mCount] = value;
        self->mCount++;
    }
}

void fn_801300D8(UnkSingleton* self) {
    self->mCount = 0;
    self->mEntries[0] = -1;
}
