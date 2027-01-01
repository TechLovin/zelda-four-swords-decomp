// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} GXColor; // size 0x4

typedef struct UnkStruct_803B7F6C {
    /* 0x000 */ u8 unk_0x000[0x280];
    /* 0x280 */ s32 unk_0x280; // timer
    /* 0x284 */ s32 unk_0x284; // from lbl_80529DEC.unk_0x118, 0 if out of range
    /* 0x288 */ s32 unk_0x288; // from lbl_80529DEC.unk_0x11C, 0 if out of range
    /* 0x28C */ u8 unk_0x28C[0x294 - 0x28C];
    /* 0x294 */ u8 unk_0x294; // state
    /* 0x295 */ u8 unk_0x295; // step of state 2
    /* 0x296 */ u8 unk_0x296; // fades between 0 and 0xFF
    /* 0x297 */ u8 unk_0x297[0x29B - 0x297];
    /* 0x29B */ u8 unk_0x29B;
} UnkStruct_803B7F6C;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x118];
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ s32 unk_0x11C;
} UnkStruct_80529DEC; // only the start is known

typedef struct UnkStruct_8050DB0C {
    /* 0x00 */ u8 unk_0x00[0x80];
    /* 0x80 */ s16 unk_0x80;
} UnkStruct_8050DB0C; // only the start is known

typedef struct UnkStruct_8053AB10_20 {
    /* 0x0000 */ u8 pad_0x0000[0x235C];
    /* 0x235C */ u8 unk_0x235C;
    /* 0x235D */ u8 unk_0x235D;
    /* 0x235E */ u8 unk_0x235E;
    /* 0x235F */ u8 unk_0x235F;
} UnkStruct_8053AB10_20;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 pad_0x00[0x20];
    /* 0x20 */ UnkStruct_8053AB10_20* unk_0x20;
} UnkStruct_8053AB10;

typedef struct UnkStruct_8053AD68 {
    /* 0x00 */ u8 unk_0x00[0x1D];
    /* 0x1D */ u8 unk_0x1D;
} UnkStruct_8053AD68;

extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8050DB0C lbl_8050DB0C;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkStruct_8053AD68* lbl_8053AD68;

void fn_80128C58(u8 arg0);
void fn_8013A884(const GXColor* color);

void fn_803B7F6C(UnkStruct_803B7F6C* self) {
    GXColor color;

    switch (self->unk_0x294) {
        case 0:
            self->unk_0x280--;
            if (self->unk_0x280 == 0) {
                self->unk_0x294 = 1;
            }
            break;
        case 1:
            self->unk_0x296 += 2;
            if (self->unk_0x296 >= 0xFE) {
                self->unk_0x296 = 0xFF;
                self->unk_0x294 = 2;
                self->unk_0x295 = 1;
                if (lbl_80529DEC.unk_0x118 < 8) {
                    self->unk_0x284 = lbl_80529DEC.unk_0x118;
                } else {
                    self->unk_0x284 = 0;
                }
                if (lbl_80529DEC.unk_0x11C < 4) {
                    self->unk_0x288 = lbl_80529DEC.unk_0x11C;
                } else {
                    self->unk_0x288 = 0;
                }
                lbl_8053AB10->unk_0x20->unk_0x235C = 0;
                lbl_8053AB10->unk_0x20->unk_0x235D = 0;
                lbl_8053AB10->unk_0x20->unk_0x235E = 0;
                lbl_8053AB10->unk_0x20->unk_0x235F = 0;
                fn_80128C58(0xFF);
                *(u32*)&color = 0xFFFFFF00;
                fn_8013A884(&color);
            }
            break;
        case 2:
            switch (self->unk_0x295) {
                case 1:
                    self->unk_0x280--;
                    if (self->unk_0x280 > 0) {
                        self->unk_0x280 = lbl_8050DB0C.unk_0x80;
                        self->unk_0x295 = 2;
                        self->unk_0x29B = 1;
                    }
                    break;
                case 2:
                case 3:
                    break;
            }
            break;
        case 3:
            self->unk_0x280--;
            if (self->unk_0x280 <= 0) {
                self->unk_0x280 = 60;
            }
            break;
        case 4:
            self->unk_0x280--;
            if (self->unk_0x280 <= 0) {
                self->unk_0x280 = 60;
            }
            break;
        case 6:
            if (self->unk_0x296 >= 0xF5) {
                self->unk_0x296 = 0xFF;
                self->unk_0x294 = 5;
            } else {
                self->unk_0x296 += 10;
            }
            break;
        case 5:
            if (self->unk_0x296 <= 10) {
                self->unk_0x296 = 0;
                lbl_8053AD68->unk_0x1D = 1;
            } else {
                self->unk_0x296 -= 10;
            }
            break;
    }
}
