// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_802F4888 {
    /* 0x000 */ u8 unk_0x000[0x90];
    /* 0x090 */ u32 unk_0x090;
    /* 0x094 */ u8 unk_0x094[0x88];
    /* 0x11C */ u8 unk_0x11C;
} UnkStruct_802F4888;

void* fn_802D6A9C(void);
void fn_802D7934(void* self, s32 arg1);

void fn_802F4888(UnkStruct_802F4888* self) {
    fn_802D7934(fn_802D6A9C(), self->unk_0x090 & 0xF);
    self->unk_0x11C = 0;
}
