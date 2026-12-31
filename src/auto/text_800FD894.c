// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkEntry_800FD498 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ s32 mType;
    /* 0x08 */ u8 unk_0x08[0x88];
    /* 0x90 */ u32 mFlags;
} UnkEntry_800FD498;

typedef struct UnkStruct_800FD498 {
    /* 0x00 */ u8 unk_0x00;
    /* 0x01 */ u8 unk_0x01;
    /* 0x02 */ u8 unk_0x02;
    /* 0x03 */ u8 unk_0x03;
    /* 0x04 */ UnkEntry_800FD498* mEntries[1];
} UnkStruct_800FD498;

extern const char lbl_80463A70[]; /* "RailBase.cpp" */
extern const char lbl_80463A80[]; /* "RailBase: Buffsize Error\n" */

void fn_80041FB4(const char* file, int line, const char* msg, ...); /* OSPanic */

static inline s32 getEntryType(UnkStruct_800FD498* self, u8 idx) {
    if (idx == 0xFF) {
        return self->mEntries[self->unk_0x03]->mType;
    }
    return self->mEntries[idx]->mType;
}

#pragma exceptions on
#pragma use_lmw_stmw on

u8 fn_800FD894(UnkStruct_800FD498* self, s32 type, u8* indices, s32 max) {
    u8 count;
    u8 i;

    if (type == -1) {
        if (indices != NULL) {
            u8 j;
            for (j = 0; j < self->unk_0x02; j++) {
                indices[j] = j;
            }
        }
        return self->unk_0x02;
    }

    count = 0;
    for (i = 0; i < self->unk_0x02; i++) {
        if (type == getEntryType(self, i)) {
            if (max == count) {
                fn_80041FB4(lbl_80463A70, 0x1A3, lbl_80463A80);
            }
            indices[count++] = i;
        }
    }
    return count;
}
