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

typedef struct UnkStruct_8044C14C {
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ UnkStruct_8009D340* unk_0x04;
    /* 0x08 */ UnkStruct_8009D340* unk_0x08;
    /* 0x0C */ u8 unk_0x0C[0xC];
    /* 0x18 */ u8 unk_0x18;
} UnkStruct_8044C14C;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80543DC8;

void fn_8013B490(UnkStruct_8053AB10*);
void fn_8009D340(UnkStruct_8009D340*, s32, f32, f32);

void fn_8044C14C(UnkStruct_8044C14C* self) {
    if (self->unk_0x18 != 0) {
        fn_8013B490(lbl_8053AB10);
        fn_8009D340(self->unk_0x04, lbl_8053AB10->unk_0x10, lbl_80543DC8, lbl_80543DC8);
        self->unk_0x08->unk_0x100 = 1;
        fn_8009D340(self->unk_0x08, lbl_8053AB10->unk_0x10, lbl_80543DC8, lbl_80543DC8);
        self->unk_0x18 = 0;
    }
}
