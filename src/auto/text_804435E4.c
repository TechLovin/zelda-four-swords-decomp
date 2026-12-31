// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 unk_0x10;
} UnkStruct_8053AB10;

typedef struct UnkStruct_804435E4 {
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ u8 unk_0x08[0xD];
    /* 0x15 */ u8 unk_0x15;
} UnkStruct_804435E4;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80543D60;

void fn_8013B490(UnkStruct_8053AB10*);
void fn_8009D340(s32, s32, f32, f32);

void fn_804435E4(UnkStruct_804435E4* self) {
    if (self->unk_0x15 != 3) {
        fn_8013B490(lbl_8053AB10);
        fn_8009D340(self->unk_0x04, lbl_8053AB10->unk_0x10, lbl_80543D60, lbl_80543D60);
    }
}
