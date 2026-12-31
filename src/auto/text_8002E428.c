/* Functions from 0x8002E428 to 0x8002E8B4, found by decomp-toolkit. */
#include "common.h"

typedef struct JKRHeap JKRHeap;

typedef struct UnkEntry_8002E800 {
    /* 0x0 */ u8 unk_0x0[0x10];
} UnkEntry_8002E800; /* size 0x10 */

typedef struct UnkTable_8002E800 {
    /* 0x0 */ s32 unk_0x0;
    /* 0x4 */ u32 mCount;
    /* 0x8 */ UnkEntry_8002E800* mEntries;
} UnkTable_8002E800; /* size 0xC */

void dtor_80084580(void* ptr); /* operator delete */
void fn_800845A4(void* ptr); /* operator delete[] */
void* fn_80084514(u32 size, JKRHeap* heap, s32 alignment); /* operator new[] */

UnkTable_8002E800* fn_8002E74C(UnkTable_8002E800* self, s16 shouldDelete) {
    if (self != NULL) {
        fn_800845A4(self->mEntries);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_8002E7A0(UnkTable_8002E800* self, u32 count, JKRHeap* heap) {
    fn_800845A4(self->mEntries);
    self->mEntries = fn_80084514(count * sizeof(UnkEntry_8002E800), heap, 0);
    self->mCount = count;
}

UnkEntry_8002E800* fn_8002E800(UnkTable_8002E800* self, u32 index) {
    if (index >= self->mCount) {
        return NULL;
    }
    return &self->mEntries[index];
}

UnkEntry_8002E800* fn_8002E824(UnkTable_8002E800* self, u32 index) {
    if (index >= self->mCount) {
        return NULL;
    }
    return &self->mEntries[index];
}

extern u8 lbl_804919BC[];
void* fn_8002E848(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_804919BC;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_8002E890(UnkTable_8002E800* self) {
    self->unk_0x0 = -1;
    self->mCount = 0;
    self->mEntries = NULL;
}

s32 fn_8002E8A8(void) {
    return 0x42534943;
}

