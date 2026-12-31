// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_803A86A4 {
    /* 0x00 */ u8 pad_0x00[0x4];
    /* 0x04 */ void* unk_0x04;
    /* 0x08 */ void* unk_0x08;
    /* 0x0C */ s32 unk_0x0C;
} UnkStruct_803A86A4;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 pad_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 pad_0x000[0x237];
    /* 0x237 */ u8 unk_0x237;
    /* 0x238 */ u8 pad_0x238[0x11C];
} UnkStruct_80529DEC; // size 0x354

extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AAF8* lbl_8053AAF8;

void fn_803EDBF0(void* self, u8 arg1);
void fn_803FC5E4(void* self, u8 arg1);

void fn_803A86A4(UnkStruct_803A86A4* self) {
    self->unk_0x0C = 4;
    if (lbl_80529DEC.unk_0x237 == 3 || lbl_80529DEC.unk_0x237 == 4) {
        if (lbl_8053AAF8->unk_0x7F) {
            if (lbl_8053AAF8->unk_0x7E == 0) {
                fn_803EDBF0(self->unk_0x04, 2);
            } else {
                fn_803EDBF0(self->unk_0x04, 1);
            }
            if (lbl_80529DEC.unk_0x237 == 3) {
                lbl_80529DEC.unk_0x237 = 9;
            } else if (lbl_80529DEC.unk_0x237 == 4) {
                lbl_80529DEC.unk_0x237 = 7;
            } else {
                lbl_80529DEC.unk_0x237 = 0;
            }
        } else {
            fn_803FC5E4(self->unk_0x08, 1);
            lbl_80529DEC.unk_0x237 = 0;
        }
    } else {
        if (lbl_8053AAF8->unk_0x7F) {
            fn_803EDBF0(self->unk_0x04, 0);
        } else {
            fn_803FC5E4(self->unk_0x08, 0);
        }
        lbl_80529DEC.unk_0x237 = 0;
    }
}
