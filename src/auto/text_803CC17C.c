// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_803CC17C {
    /* 0x0000 */ u8 unk_0x0000[0x80];
    /* 0x0080 */ s32 unk_0x0080;
    /* 0x0084 */ u8 unk_0x0084[0x110 - 0x84];
    /* 0x0110 */ u8 unk_0x0110; // state
    /* 0x0111 */ u8 unk_0x0111;
    /* 0x0112 */ u8 unk_0x0112; // previous state
    /* 0x0113 */ u8 unk_0x0113;
    /* 0x0114 */ u8 unk_0x0114; // cursor
} UnkStruct_803CC17C;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x24C];
    /* 0x24C */ u8 unk_0x24C;
} UnkStruct_80529DEC;

extern void* lbl_8053AD30;
extern void* lbl_8053AF80;
extern UnkStruct_80529DEC lbl_80529DEC;
extern u8 lbl_8051C1A0[]; // the memory card manager

u32 fn_80309C4C(void* self, s32 button, s32 arg2);
void fn_803B9DDC(void* self);
void fn_80458880(void* self, s32 id, s32 arg2);

void fn_803CC17C(UnkStruct_803CC17C* self) {
    if (fn_80309C4C(lbl_8053AD30, 1, 1) != 0) {
        if (self->unk_0x0114 != 0) {
            self->unk_0x0114--;
            fn_80458880(lbl_8053AF80, 0x26, -1);
        }
    } else if (fn_80309C4C(lbl_8053AD30, 2, 1) != 0) {
        if (self->unk_0x0114 < 1) {
            self->unk_0x0114++;
            fn_80458880(lbl_8053AF80, 0x26, -1);
        }
    } else if (fn_80309C4C(lbl_8053AD30, 0x100, 1) != 0) {
        if (self->unk_0x0114 == 0) {
            fn_803B9DDC(lbl_8051C1A0);
            self->unk_0x0080 = 0x54;
            self->unk_0x0112 = self->unk_0x0110;
            self->unk_0x0110 = 0xD;
            self->unk_0x0113 = 1;
            lbl_80529DEC.unk_0x24C = 1;
            fn_80458880(lbl_8053AF80, 0xB, -1);
        } else {
            self->unk_0x0080 = 0x52;
            self->unk_0x0112 = self->unk_0x0110;
            self->unk_0x0110 = 2;
            fn_80458880(lbl_8053AF80, 0xC, -1);
        }
    }
}
