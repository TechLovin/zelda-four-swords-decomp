// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8021C00C {
    /* 0x0 */ s32 unk_0x0;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ s32 unk_0x8;
} UnkStruct_8021C00C; // size 0xC

typedef struct UnkStatus {
    /* 0x0 */ u8 unk_0x0;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ u8 unk_0x8;
    /* 0x9 */ u8 unk_0x9;
} UnkStatus; // size 0xC

typedef struct UnkStruct_80216238 {
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ u8 unk_0x08;
    /* 0x09 */ u8 unk_0x09;
    /* 0x0A */ u8 unk_0x0A;
    /* 0x0C */ UnkStruct_8021C00C unk_0x0C;
    /* 0x18 */ UnkStatus mStatus;
} UnkStruct_80216238;

void fn_8021C00C(UnkStruct_8021C00C* self);
void fn_801ED80C(UnkStatus* status);
void fn_801ED7F0(UnkStatus* status);

UnkStruct_80216238* fn_80216238(UnkStruct_80216238* self) {
    fn_8021C00C(&self->unk_0x0C);
    self->unk_0x08 = 0;
    self->unk_0x09 = 0;
    self->unk_0x0A = 0;
    fn_8021C00C(&self->unk_0x0C);
    fn_801ED80C(&self->mStatus);
    self->unk_0x00 = 0;
    self->unk_0x04 = -1;
    self->unk_0x08 = 0;
    self->unk_0x09 = 0;
    self->unk_0x0A = 0;
    fn_8021C00C(&self->unk_0x0C);
    fn_801ED7F0(&self->mStatus);
    return self;
}
