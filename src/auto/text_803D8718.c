// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AD68 {
    /* 0x00 */ u8 unk_0x00[0x1D];
    /* 0x1D */ u8 unk_0x1D;
} UnkStruct_8053AD68;

typedef struct UnkStruct_803D8718 {
    /* 0x00 */ u8 unk_0x00[0x76];
    /* 0x76 */ u8 unk_0x76; // state
    /* 0x77 */ u8 unk_0x77; // fades between 0 and 255
} UnkStruct_803D8718;

extern UnkStruct_8053AD68* lbl_8053AD68;

void fn_803D75B0(UnkStruct_803D8718* self);

void fn_803D8718(UnkStruct_803D8718* self) {
    switch (self->unk_0x76) {
        case 6:
            if (self->unk_0x77 >= 245) {
                self->unk_0x77 = 255;
                self->unk_0x76 = 5;
            } else {
                self->unk_0x77 += 10;
            }
            break;
        case 5:
            if (self->unk_0x77 <= 10) {
                self->unk_0x77 = 0;
                lbl_8053AD68->unk_0x1D = 1;
                self->unk_0x76 = 2;
            } else {
                self->unk_0x77 -= 10;
            }
            break;
        case 2:
            fn_803D75B0(self);
            break;
    }
}
