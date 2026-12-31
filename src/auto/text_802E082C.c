// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_802E082C {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ s32 unk_0x04;
} UnkStruct_802E082C;

void* fn_802D6A9C(void);
void fn_802D77BC(void* self, s32 index, s32 flags);

void fn_802E082C(UnkStruct_802E082C* self) {
    fn_802D77BC(fn_802D6A9C(), self->unk_0x04, 1);
}
