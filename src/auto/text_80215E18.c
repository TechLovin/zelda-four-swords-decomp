// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkStruct_802162B8 {
    /* 0x0 */ u8 unk_0x0;
    /* 0x1 */ u8 unk_0x1;
    /* 0x2 */ u8 unk_0x2; /* frame countdown, starts at 30 */
    /* 0x4 */ s32 unk_0x4;
} UnkStruct_802162B8; // size 0x8

typedef struct UnkStruct_80215E18 {
    /* 0x0 */ void* unk_0x0;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ UnkStruct_802162B8 unk_0x8;
} UnkStruct_80215E18;

void fn_802162B8(UnkStruct_802162B8* self, void* arg1, s32 arg2);

#pragma exceptions on
void fn_80215E18(UnkStruct_80215E18* self) {
    fn_802162B8(&self->unk_0x8, self->unk_0x0, self->unk_0x4);
}
#pragma exceptions reset
