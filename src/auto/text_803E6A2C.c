// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_803E6A2C {
    /* 0x000 */ u8 unk_0x000[0x5C];
    /* 0x05C */ void* unk_0x05C;
    /* 0x060 */ u8 unk_0x060[0x158];
    /* 0x1B8 */ s32 unk_0x1B8;
    /* 0x1BC */ s32 unk_0x1BC;
    /* 0x1C0 */ u8 unk_0x1C0[0x1C];
    /* 0x1DC */ s32 unk_0x1DC;
    /* 0x1E0 */ u8 unk_0x1E0[0x8E];
    /* 0x26E */ u8 unk_0x26E;
} UnkStruct_803E6A2C;

extern void* lbl_8053AF80;

BOOL fn_804366B8(void* self);
void fn_80458880(void* self, u32 arg1, s8 arg2);

void fn_803E6A2C(UnkStruct_803E6A2C* self) {
    if (fn_804366B8(self->unk_0x05C)) {
        if (self->unk_0x26E == 0) {
            self->unk_0x1DC = 9;
            self->unk_0x26E = 1;
        }
        if (self->unk_0x1BC == 0) {
            self->unk_0x1B8 = 1;
        } else {
            self->unk_0x1B8 = 0;
        }
        fn_80458880(lbl_8053AF80, 11, -1);
    }
}
