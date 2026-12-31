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

typedef struct UnkStruct_80440EE8 {
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ s32 unk_0x04;
} UnkStruct_80440EE8;

typedef struct UnkStruct_804111C4 {
    /* 0x000 */ u8 unk_0x000[0x18];
    /* 0x018 */ UnkStruct_8009D340* unk_0x018;
    /* 0x01C */ u8 unk_0x01C[0x334];
    /* 0x350 */ s32 unk_0x350;
} UnkStruct_804111C4;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkStruct_80440EE8* lbl_8053AED8;
extern const f32 lbl_80543898; /* 0.0f */

void fn_8037AA7C(void);
void fn_8013B490(UnkStruct_8053AB10*);
void fn_8009D340(UnkStruct_8009D340*, s32, f32, f32);
void fn_80440EE8(UnkStruct_80440EE8*);

void fn_804111C4(UnkStruct_804111C4* self) {
    if (self->unk_0x350 == 0x15) {
        fn_8037AA7C();
    }
    fn_8013B490(lbl_8053AB10);
    self->unk_0x018->unk_0x100 = 1;
    fn_8009D340(self->unk_0x018, lbl_8053AB10->unk_0x10, lbl_80543898, lbl_80543898);
    fn_80440EE8(lbl_8053AED8);
}
