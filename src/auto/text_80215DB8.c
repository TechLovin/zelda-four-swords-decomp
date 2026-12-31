// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_802162B8 {
    /* 0x0 */ u8 unk_0x0;
    /* 0x1 */ u8 unk_0x1;
    /* 0x2 */ u8 unk_0x2; /* frame countdown, starts at 30 */
    /* 0x4 */ s32 unk_0x4;
} UnkStruct_802162B8; // size 0x8

typedef struct UnkStruct_80215E18 {
    /* 0x00 */ void* unk_0x0;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ UnkStruct_802162B8 unk_0x8;
    /* 0x10 */ u8 unk_0x10[0x14];
} UnkStruct_80215E18; // size 0x24

typedef struct UnkStruct_80215DB8 {
    /* 0x0 */ s32 mCount;
    /* 0x4 */ UnkStruct_80215E18 mEntries[1]; /* real capacity unknown */
} UnkStruct_80215DB8;

void fn_80215E18(UnkStruct_80215E18* self);

void fn_80215DB8(UnkStruct_80215DB8* self) {
    s32 i;

    for (i = 0; i < self->mCount; i++) {
        fn_80215E18(&self->mEntries[i]);
    }
}
