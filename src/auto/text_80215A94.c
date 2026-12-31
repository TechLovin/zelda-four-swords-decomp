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
    return self->unk_0x4 >= 0;
}
