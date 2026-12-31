// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_801E6A84 {
    /* 0x0 */ s32 mState;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ s32 unk_0x8;
    /* 0xC */ u8 unk_0xC[4];
} UnkStruct_801E6A84;

void fn_801E67C4(UnkStruct_801E6A84* self, s32 state);

void fn_801E6A84(UnkStruct_801E6A84* self, s32 arg1) {
    if (self->mState == 0) {
        self->unk_0x8 = arg1;
        fn_801E67C4(self, 1);
    }
}
