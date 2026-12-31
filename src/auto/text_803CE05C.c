// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_803CE05C {
    /* 0x000 */ u8 unk_0x0[0x7C];
    /* 0x07C */ u32 unk_0x7C;
    /* 0x080 */ u32 unk_0x80;
    /* 0x084 */ u8 unk_0x84[0x110 - 0x84];
    /* 0x110 */ u8 unk_0x110;
    /* 0x111 */ u8 unk_0x111;
    /* 0x112 */ u8 unk_0x112;
} UnkStruct_803CE05C;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x0[0x7F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AD30; /* global instance */
extern void* lbl_8053AF80;

u32 fn_80309C4C(void* self, u32 mask, s32 count);
void fn_80458880(void* self, u32 arg1, s8 arg2);

void fn_803CE05C(UnkStruct_803CE05C* self) {
    if (fn_80309C4C(lbl_8053AD30, 0x1300, 1) != 0) {
        if (self->unk_0x7C == 0x51) {
            self->unk_0x80 = 0x83;
        } else if (self->unk_0x7C == 0x83) {
            self->unk_0x80 = 0x84;
            self->unk_0x112 = self->unk_0x110;
            self->unk_0x110 = 15;
        } else {
            if (lbl_8053AAF8->unk_0x7F != 0) {
                self->unk_0x80 = 0x5C;
            } else {
                self->unk_0x80 = 0x256;
            }
            self->unk_0x112 = self->unk_0x110;
            self->unk_0x110 = 3;
        }
        fn_80458880(lbl_8053AF80, 11, -1);
    }
}
