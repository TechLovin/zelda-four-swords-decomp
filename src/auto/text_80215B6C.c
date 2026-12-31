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

extern void* lbl_8053AED0;
extern const s32 lbl_8046A590[4];

void fn_8043D874(void* self, s32 arg1, s32 arg2, u8 arg3);

void fn_80215B6C(UnkStruct_80215DB8* self, s32 entry) {
    s32 index = self->mEntries[entry].unk_0x4;

    if (index >= 0 && index < 4) {
        s32 value = lbl_8046A590[index];

        if (value > 0) {
            fn_8043D874(lbl_8053AED0, self->mEntries[entry].unk_0x0, value, 0);
        }
    }
}
