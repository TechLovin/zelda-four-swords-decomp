// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_803CC048 {
    /* 0x000 */ u8 unk_0x0[0x80];
    /* 0x080 */ s32 unk_0x80;
    /* 0x084 */ u8 unk_0x84[0xB0 - 0x84];
    /* 0x0B0 */ s32 unk_0xB0; /* countdown, -1 once it has ended */
    /* 0x0B4 */ u8 unk_0xB4[0x110 - 0xB4];
    /* 0x110 */ u8 unk_0x110;
    /* 0x111 */ u8 unk_0x111;
    /* 0x112 */ u8 unk_0x112;
} UnkStruct_803CC048;

extern void* lbl_8053AD30; /* global instance */
extern void* lbl_8053AF80;

u32 fn_80309C4C(void* self, u32 mask, s32 count);
void fn_80458880(void* self, u32 arg1, s8 arg2);

void fn_803CC048(UnkStruct_803CC048* self) {
    if (self->unk_0xB0 > 0) {
        self->unk_0xB0--;
    }
    if (fn_80309C4C(lbl_8053AD30, 0x1300, 1) != 0 || self->unk_0xB0 == 0) {
        self->unk_0xB0 = -1;
        self->unk_0x80 = 0;
        self->unk_0x112 = self->unk_0x110;
        self->unk_0x110 = 1;
        fn_80458880(lbl_8053AF80, 11, -1);
    }
}
