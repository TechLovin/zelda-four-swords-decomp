// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 unk_0x10;
} UnkStruct_8053AB10;

typedef struct UnkStruct_804316EC UnkStruct_804316EC;

typedef struct UnkStruct_80454A00 {
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ u8 unk_0x08[0x1E - 0x8];
    /* 0x1E */ s16 unk_0x1E;
} UnkStruct_80454A00;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkStruct_804316EC* lbl_8053AEC0;
extern const f32 lbl_80543E44; /* 0.0f */

void fn_8013B490(UnkStruct_8053AB10*);
void fn_8009D340(s32, s32, f32, f32);
void fn_804316EC(UnkStruct_804316EC*);

void fn_80454A00(UnkStruct_80454A00* arg0) {
    fn_8013B490(lbl_8053AB10);
    fn_8009D340(arg0->unk_0x04, lbl_8053AB10->unk_0x10, lbl_80543E44, lbl_80543E44);
    if (arg0->unk_0x1E == 7 || arg0->unk_0x1E == 8 || arg0->unk_0x1E == 9) {
        fn_804316EC(lbl_8053AEC0);
    }
}
