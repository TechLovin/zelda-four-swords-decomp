// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkTimer {
    /* 0x0 */ u8 unk_0x0;
    /* 0x4 */ s32 unk_0x4; /* frames */
    /* 0x8 */ u8 unk_0x8;  /* seconds */
    /* 0x9 */ u8 unk_0x9;  /* hundredths */
} UnkTimer; // size 0xC

typedef struct UnkEntry_80215ECC {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ u8 unk_0x8[0x10];
    /* 0x18 */ UnkTimer timer;
} UnkEntry_80215ECC; // size 0x24

typedef struct UnkStruct_80215ECC {
    /* 0x0 */ s32 count;
    /* 0x4 */ UnkEntry_80215ECC entries[1]; /* real capacity unknown */
} UnkStruct_80215ECC;

void fn_801ED3DC(UnkTimer* timer, s32 arg1, s32 arg2);

static inline s32 getCount(UnkStruct_80215ECC* self) {
    return self->count;
}

void fn_80215ECC(UnkStruct_80215ECC* self) {
    s32 i;
    s32 count = self->count;

    for (i = 0; i < count; i++) {
        fn_801ED3DC(&self->entries[i].timer, self->entries[i].unk_0x0, self->entries[i].unk_0x4);
    }
}
