// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct SortChild {
    u8 unk_0x0[0x11C];
    u8 unk_0x11C;
    u8 unk_0x11D;
} SortChild;

typedef struct SortEntry {
    SortChild* unk_0x0;
    u8 unk_0x4;
    s32 unk_0x8;
} SortEntry;

typedef struct SortList {
    SortEntry entries[8];
    s32 count;
} SortList;

void fn_801E8C74(SortChild* child, s32 arg1);
s32 fn_801EA8C0(const SortEntry* a, const SortEntry* b);
void fn_8006D4FC(void* base, u32 count, u32 size, s32 (*compare)(const SortEntry* a, const SortEntry* b)); // qsort

static inline void copyEntry(SortEntry* dst, const SortEntry* src) {
    dst->unk_0x0 = src->unk_0x0;
    dst->unk_0x4 = src->unk_0x4;
    dst->unk_0x8 = src->unk_0x8;
}

static inline void removeEntry(SortList* self, s32 i) {
    SortEntry* entry = &self->entries[i];

    if (entry->unk_0x0 != NULL) {
        entry->unk_0x0->unk_0x11C = 0;
        entry->unk_0x0->unk_0x11D = 0;
    }
    for (; i < self->count - 1; i++, entry++) {
        s32 next = i + 1;
        copyEntry(entry, &self->entries[next]);
    }
    self->count--;
}

static inline u8 removeFinished(SortList* self) {
    u8 removed = FALSE;
    s32 i;

    for (i = 0; i < self->count; i++) {
        if (self->entries[i].unk_0x8 == -1) {
            removeEntry(self, i);
            removed = TRUE;
            break;
        }
    }
    return removed;
}

void fn_801EA594(SortList* self) {
    s32 i;
    u8 removed;

    if (self->count > 0) {
        do {
            removed = FALSE;
            for (i = 0; i < self->count; i++) {
                if (self->entries[i].unk_0x8 == -1) {
                    SortEntry* entry = &self->entries[i];

                    if (entry->unk_0x0 != NULL) {
                        entry->unk_0x0->unk_0x11C = 0;
                        entry->unk_0x0->unk_0x11D = 0;
                    }
                    for (; i < self->count - 1; i++, entry++) {
                        s32 next = i + 1;
                        copyEntry(entry, &self->entries[next]);
                    }
                    self->count--;
                    removed = TRUE;
                    break;
                }
            }
        } while (removed);
        if (self->count > 1) {
            fn_8006D4FC(self->entries, self->count, sizeof(self->entries[0]), fn_801EA8C0);
        }
        for (i = 0; i < self->count; i++) {
            if (self->entries[i].unk_0x0 != NULL) {
                fn_801E8C74(self->entries[i].unk_0x0, self->entries[i].unk_0x8);
            }
        }
    }
}
