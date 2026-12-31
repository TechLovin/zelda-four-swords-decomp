// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 unk_0x10;
} UnkStruct_8053AB10;

typedef struct UnkStruct_8009D340 UnkStruct_8009D340;

typedef struct UnkStruct_8044B8EC {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ UnkStruct_8009D340* unk_0x08;
    /* 0x0C */ u8 unk_0x0C[0x14 - 0xC];
    /* 0x14 */ u8 unk_0x14;
    /* 0x15 */ u8 unk_0x15;
    /* 0x16 */ u8 unk_0x16;
} UnkStruct_8044B8EC;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80543DC0;

void fn_8013B490(UnkStruct_8053AB10*);
void fn_8009D340(UnkStruct_8009D340*, s32, f32, f32);

