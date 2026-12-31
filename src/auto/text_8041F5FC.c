// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x118];
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ s32 unk_0x11C;
    /* 0x120 */ u8 unk_0x120[0x234];
} UnkStruct_80529DEC; // size 0x354

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 unk_0x10;
} UnkStruct_8053AB10;

typedef struct UnkStruct_8041F5FC {
    /* 0x00 */ u8 unk_0x00[0x18];
    /* 0x18 */ s32 unk_0x18;
    /* 0x1C */ u8 unk_0x1C[0x34];
    /* 0x50 */ void* unk_0x50;
} UnkStruct_8041F5FC;

extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80543A00;

void fn_8013B490(UnkStruct_8053AB10* self);
void fn_8009D340(s32 arg0, s32 arg1, f32 arg2, f32 arg3);
void fn_8044148C(void* self);

void fn_8041F5FC(UnkStruct_8041F5FC* self) {
    if ((lbl_80529DEC.unk_0x118 == 9 && lbl_80529DEC.unk_0x11C == 3) ||
        (lbl_80529DEC.unk_0x118 == 0 && lbl_80529DEC.unk_0x11C == 2) ||
        (lbl_80529DEC.unk_0x118 == 1 && lbl_80529DEC.unk_0x11C == 2) ||
        (lbl_80529DEC.unk_0x118 == 2 && lbl_80529DEC.unk_0x11C == 2) ||
        (lbl_80529DEC.unk_0x118 == 4 && lbl_80529DEC.unk_0x11C == 2) ||
        (lbl_80529DEC.unk_0x118 == 5 && lbl_80529DEC.unk_0x11C == 2) ||
        (lbl_80529DEC.unk_0x118 == 10 && lbl_80529DEC.unk_0x11C == 2)) {
        return;
    }
    fn_8013B490(lbl_8053AB10);
    fn_8009D340(self->unk_0x18, lbl_8053AB10->unk_0x10, lbl_80543A00, lbl_80543A00);
    if (self->unk_0x50 != NULL) {
        fn_8044148C(self->unk_0x50);
    }
}
