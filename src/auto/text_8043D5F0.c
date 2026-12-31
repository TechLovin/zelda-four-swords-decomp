// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 unk_0x10;
} UnkStruct_8053AB10;

typedef struct UnkStruct_8009D340 {
    /* 0x000 */ u8 unk_0x000[0x100];
    /* 0x100 */ u8 unk_0x100;
} UnkStruct_8009D340;

typedef struct UnkStruct_8053AED0 {
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ UnkStruct_8009D340* unk_0x04;
} UnkStruct_8053AED0;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80543C88;

void fn_8013B490(UnkStruct_8053AB10*);
void fn_8009D340(UnkStruct_8009D340*, s32, f32, f32);

void fn_8043D5F0(UnkStruct_8053AED0* self) {
    fn_8013B490(lbl_8053AB10);
    self->unk_0x04->unk_0x100 = 1;
    fn_8009D340(self->unk_0x04, lbl_8053AB10->unk_0x10, lbl_80543C88, lbl_80543C88);
}
