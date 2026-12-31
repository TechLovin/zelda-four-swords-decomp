// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8021CBA0 {
    /* 0x00 */ s32 unk_0x00[5];
    /* 0x14 */ u8 unk_0x14;
} UnkStruct_8021CBA0; /* built by fn_8021CBA0 */

typedef struct UnkStruct_8021C5B0 {
    /* 0x00 */ u8 unk_0x00;
    /* 0x01 */ u8 unk_0x01;
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ f32 unk_0x08;
    /* 0x0C */ f32 unk_0x0C;
    /* 0x10 */ f32 unk_0x10;
    /* 0x14 */ f32 unk_0x14;
    /* 0x18 */ f32 unk_0x18;
    /* 0x1C */ f32 unk_0x1C;
    /* 0x20 */ f32 unk_0x20;
    /* 0x24 */ f32 unk_0x24;
    /* 0x28 */ f32 unk_0x28;
    /* 0x2C */ f32 unk_0x2C;
    /* 0x30 */ UnkStruct_8021CBA0 unk_0x30;
} UnkStruct_8021C5B0;

extern const f32 lbl_8053FCFC;

void fn_8021CBA0(UnkStruct_8021CBA0* self);

UnkStruct_8021C5B0* fn_8021C5B0(UnkStruct_8021C5B0* self) {
    self->unk_0x00 = 0;
    self->unk_0x01 = 0;
    self->unk_0x04 = -1;
    self->unk_0x08 = lbl_8053FCFC;
    self->unk_0x0C = lbl_8053FCFC;
    self->unk_0x10 = lbl_8053FCFC;
    self->unk_0x14 = lbl_8053FCFC;
    self->unk_0x18 = lbl_8053FCFC;
    self->unk_0x1C = lbl_8053FCFC;
    self->unk_0x20 = lbl_8053FCFC;
    self->unk_0x24 = lbl_8053FCFC;
    self->unk_0x28 = lbl_8053FCFC;
    self->unk_0x2C = lbl_8053FCFC;
    fn_8021CBA0(&self->unk_0x30);
    return self;
}
