// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkTimer {
    /* 0x0 */ u8 unk_0x0;
    /* 0x4 */ s32 unk_0x4; /* frames */
    /* 0x8 */ u8 unk_0x8;  /* seconds */
    /* 0x9 */ u8 unk_0x9;  /* hundredths */
} UnkTimer; // size 0xC

typedef struct UnkStruct_80215FB8_Entry {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ u8 unk_0x4[0x10];
    /* 0x14 */ UnkTimer unk_0x14;
    /* 0x20 */ u8 unk_0x20[0x4];
} UnkStruct_80215FB8_Entry; // size 0x24

typedef struct UnkStruct_80215FB8 {
    /* 0x0 */ u8 unk_0x0[0x8];
    /* 0x8 */ UnkStruct_80215FB8_Entry unk_0x8[1]; /* real count unknown */
} UnkStruct_80215FB8;

void fn_801ED5C8(UnkTimer* timer, f32 arg1);
#pragma exceptions on
void fn_80215FB8(UnkStruct_80215FB8* self, s32 index, s32 arg2, f32 arg3) {
    fn_801ED5C8(&self->unk_0x8[index].unk_0x14, arg3);
    self->unk_0x8[index].unk_0x0 = arg2;
}
#pragma exceptions reset
