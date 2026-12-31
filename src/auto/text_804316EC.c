// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 unk_0x10;
} UnkStruct_8053AB10;

typedef struct UnkStruct_804316EC {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ s32 unk_0x08;
    /* 0x0C */ u8 unk_0x0C[0xE0];
    /* 0xEC */ u8 unk_0xEC;
} UnkStruct_804316EC;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80543AF8;

void fn_8013B490(UnkStruct_8053AB10*);
void fn_8009D340(s32, s32, f32, f32);

void fn_804316EC(UnkStruct_804316EC* arg0) {
    if (arg0->unk_0xEC != 0) {
        fn_8013B490(lbl_8053AB10);
        fn_8009D340(arg0->unk_0x08, lbl_8053AB10->unk_0x10, lbl_80543AF8, lbl_80543AF8);
    }
}
