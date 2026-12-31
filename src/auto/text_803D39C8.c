// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x0[0x24C];
    /* 0x24C */ u8 unk_0x24C;
} UnkStruct_80529DEC;

typedef struct UnkStruct_803D3460 {
    /* 0x0000 */ u8 unk_0x0[0x54];
    /* 0x0054 */ s32 unk_0x54;
    /* 0x0058 */ u8 unk_0x58[0x82 - 0x58];
    /* 0x0082 */ s16 unk_0x82;
    /* 0x0084 */ u8 unk_0x84[0x216D - 0x84];
    /* 0x216D */ u8 unk_0x216D;
    /* 0x216E */ u8 unk_0x216E;
    /* 0x216F */ u8 unk_0x216F;
    /* 0x2170 */ u8 mCursor;
    /* 0x2171 */ u8 unk_0x2171; // copy of mCursor
    /* 0x2172 */ u8 unk_0x2172[0x2177 - 0x2172];
    /* 0x2177 */ u8 unk_0x2177;
} UnkStruct_803D3460;

extern u8 lbl_8051C1A0[]; // the memory card manager
extern UnkStruct_80529DEC lbl_80529DEC;
extern void* lbl_8053AD30;
extern void* lbl_8053AF80;

u32 fn_80309C4C(void* self, u32 mask, s32 count);
void fn_803B9DDC(void* self);
void fn_80458880(void* self, u32 arg1, s8 arg2);

void fn_803D39C8(UnkStruct_803D3460* self) {
    if (fn_80309C4C(lbl_8053AD30, 1, -1)) {
        if (self->mCursor != 0) {
            self->mCursor--;
            self->unk_0x2171 = self->mCursor;
            self->unk_0x82 = 1;
            fn_80458880(lbl_8053AF80, 0x26, -1);
        }
    } else if (fn_80309C4C(lbl_8053AD30, 2, -1)) {
        if (self->mCursor < 1) {
            self->mCursor++;
            self->unk_0x2171 = self->mCursor;
            self->unk_0x82 = 1;
            fn_80458880(lbl_8053AF80, 0x26, -1);
        }
    } else if (fn_80309C4C(lbl_8053AD30, 0x100, -1)) {
        self->unk_0x2171 = self->mCursor;
        if (self->mCursor == 0) {
            self->unk_0x54 = 0x73;
            self->unk_0x2177 = 0;
            self->unk_0x216D = 9;
            fn_803B9DDC(lbl_8051C1A0);
            self->unk_0x216E = 1;
            lbl_80529DEC.unk_0x24C = 1;
            fn_80458880(lbl_8053AF80, 0xB, -1);
        } else {
            self->unk_0x54 = 0x71;
            self->unk_0x2177 = 0;
            self->unk_0x216D = 6;
            fn_80458880(lbl_8053AF80, 0xC, -1);
        }
        self->unk_0x82 = 1;
    }
}
