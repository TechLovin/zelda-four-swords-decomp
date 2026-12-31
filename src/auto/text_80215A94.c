// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80215E18 {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ u8 unk_0x8[0x1C];
} UnkStruct_80215E18; // size 0x24

/* same list as in text_80215DB8.c */
typedef struct UnkStruct_80215DB8 {
    /* 0x0 */ s32 mCount;
    /* 0x4 */ UnkStruct_80215E18 mEntries[1]; /* real capacity unknown */
} UnkStruct_80215DB8;

u8 fn_801CD2F8(s32 index);
s32 fn_8023DE58(s32 player);

static inline u8 UnkStruct_80215E18_isSet(const UnkStruct_80215E18* self) {
    return self->unk_0x4 >= 0 ? TRUE : FALSE;
}

static inline s32 UnkStruct_80215DB8_countSet(const UnkStruct_80215DB8* self) {
    s32 numSet = 0;
    s32 i;

    for (i = 0; i < self->mCount; i++) {
        if (UnkStruct_80215E18_isSet(&self->mEntries[i])) {
            numSet++;
        }
    }
    return numSet;
}

s32 fn_80215A94(UnkStruct_80215DB8* self) {
    s32 result = -1;

    if (self->mCount >= 2) {
        s32 numSet = 0;
        s32 i;

        for (i = 0; i < self->mCount; i++) {
            if (UnkStruct_80215E18_isSet(&self->mEntries[i])) {
                numSet++;
            }
        }
        if (self->mCount - 1 == numSet) {
            s32 count = self->mCount;

            for (i = 0; i < count; i++) {
                u8 isSet = UnkStruct_80215E18_isSet(&self->mEntries[i]);

                if (!isSet && fn_801CD2F8(fn_8023DE58(i))) {
                    result = i;
                    break;
                }
            }
        }
    }
    return result;
}
