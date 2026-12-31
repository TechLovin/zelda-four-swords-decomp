// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_803D3180 {
    /* 0x0000 */ u8 unk_0x0[0x54];
    /* 0x0054 */ s32 unk_0x54;
    /* 0x0058 */ u8 unk_0x58[0x7C - 0x58];
    /* 0x007C */ s32 unk_0x7C;
    /* 0x0080 */ u8 unk_0x80[0x216D - 0x80];
    /* 0x216D */ u8 unk_0x216D;
    /* 0x216E */ u8 unk_0x216E[0x2170 - 0x216E];
    /* 0x2170 */ u8 unk_0x2170;
    /* 0x2171 */ u8 unk_0x2171[0x2177 - 0x2171];
    /* 0x2177 */ u8 unk_0x2177;
} UnkStruct_803D3180;

extern void* lbl_8053AD30; /* global instance */
extern void* lbl_8053AF80;

u32 fn_80309C4C(void* self, u32 mask, s32 count);
void fn_80458880(void* self, u32 arg1, s8 arg2);

void fn_803D3180(UnkStruct_803D3180* self) {
    if (self->unk_0x7C > 0) {
        self->unk_0x7C--;
    }
    if (fn_80309C4C(lbl_8053AD30, 0x1300, -1) != 0 || self->unk_0x7C == 0) {
        self->unk_0x7C = -1;
        self->unk_0x2170 = 0;
        self->unk_0x54 = 0x7B;
        self->unk_0x2177 = 0;
        self->unk_0x216D = 2;
        fn_80458880(lbl_8053AF80, 11, -1);
    }
}
