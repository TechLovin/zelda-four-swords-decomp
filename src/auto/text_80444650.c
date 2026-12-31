// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 unk_0x10;
} UnkStruct_8053AB10;

typedef struct UnkStruct_80444650 {
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ u8 unk_0x08[0x45];
    /* 0x4D */ u8 unk_0x4D;
} UnkStruct_80444650;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80543D78;

void fn_8013B490(UnkStruct_8053AB10*);
void fn_8009D340(s32, s32, f32, f32);

void fn_80444650(UnkStruct_80444650* arg0) {
    if (arg0->unk_0x4D != 4) {
        fn_8013B490(lbl_8053AB10);
        fn_8009D340(arg0->unk_0x04, lbl_8053AB10->unk_0x10, lbl_80543D78, lbl_80543D78);
    }
}
