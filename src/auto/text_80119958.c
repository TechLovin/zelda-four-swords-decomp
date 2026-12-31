/* Functions from 0x80119958 to 0x80119998, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_80119958 {
    /* 0x00 */ u8 unk_0x00;
    /* 0x01 */ u8 unk_0x01;
    /* 0x02 */ u8 unk_0x02;
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ s32 unk_0x08;
    /* 0x0C */ s32 unk_0x0C;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ f32 unk_0x14;
    /* 0x18 */ f32 unk_0x18;
    /* 0x1C */ s32 unk_0x1C;
    /* 0x20 */ s32 unk_0x20;
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ s32 unk_0x28;
} UnkStruct_80119958;

extern const f32 lbl_8053C798;

void fn_80119958(UnkStruct_80119958* self) {
    self->unk_0x00 = 0;
    self->unk_0x01 = 0;
    self->unk_0x02 = 0;
    self->unk_0x04 = 0;
    self->unk_0x08 = 0;
    self->unk_0x0C = 0;
    self->unk_0x14 = lbl_8053C798;
    self->unk_0x18 = lbl_8053C798;
    self->unk_0x1C = 0;
    self->unk_0x20 = 0;
    self->unk_0x24 = 0;
    self->unk_0x28 = 0;
    self->unk_0x10 = 0;
}
