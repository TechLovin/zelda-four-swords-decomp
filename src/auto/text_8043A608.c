// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x118];
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ s32 unk_0x11C;
    /* 0x120 */ u8 unk_0x120[0x234];
} UnkStruct_80529DEC; // size 0x354

extern UnkStruct_80529DEC lbl_80529DEC;

void fn_8043A450(void* self, s32 arg1, s32 arg2);

#pragma exceptions on
void fn_8043A608(void* self) {
    fn_8043A450(self, lbl_80529DEC.unk_0x118, lbl_80529DEC.unk_0x11C);
}
#pragma exceptions reset
