/* Functions from 0x801EA8C0 to 0x801EA8E8, found by decomp-toolkit. */
#include "common.h"

typedef struct SortEntry {
    /* 0x0 */ u8 unk_0x0[4];
    /* 0x4 */ u8 unk_0x4;
} SortEntry;

s32 fn_801EA8C0(const SortEntry* a, const SortEntry* b);

s32 fn_801EA8C0(const SortEntry* a, const SortEntry* b) {
    s32 result = 0;

    if (a->unk_0x4 < b->unk_0x4) {
        result = -1;
    } else if (a->unk_0x4 > b->unk_0x4) {
        result = 1;
    }
    return result;
}
