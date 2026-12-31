// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkTimer {
    /* 0x00 */ f32 unk_0x00;
    /* 0x04 */ u16 unk_0x04;
    /* 0x06 */ u16 unk_0x06;
    /* 0x08 */ s16 unk_0x08;
    /* 0x0C */ f32 unk_0x0C;
    /* 0x10 */ f32 unk_0x10;
} UnkTimer;

typedef struct UnkStruct_801D6D08 {
    /* 0x00 */ u8 unk_0x00[0x28];
    /* 0x28 */ UnkTimer unk_0x28;
} UnkStruct_801D6D08;

extern const f32 lbl_8053F154;

void fn_801E4AB0(UnkTimer* timer, u16 arg1, s16 arg2, f32 arg3);

void fn_801D6D08(UnkStruct_801D6D08* self) {
    fn_801E4AB0(&self->unk_0x28, 30, 0x400, lbl_8053F154);
}
