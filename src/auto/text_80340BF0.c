// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_80340BF0 {
    /* 0x000 */ u8 unk_0x0[0xC];
    /* 0x00C */ f32 unk_0xC;
    /* 0x010 */ f32 unk_0x10;
    /* 0x014 */ u8 unk_0x14[0x10];
    /* 0x024 */ f32 unk_0x24;
    /* 0x028 */ f32 unk_0x28;
    /* 0x02C */ u8 unk_0x2C[0x285];
    /* 0x2B1 */ u8 unk_0x2B1;
    /* 0x2B2 */ u8 unk_0x2B2[0x2];
    /* 0x2B4 */ f32 unk_0x2B4;
} UnkActor_80340BF0;

extern const f32 lbl_8054227C;
extern const f32 lbl_80542288;

void fn_801BB1AC(void* actor);

void fn_80340BF0(UnkActor_80340BF0* self) {
    fn_801BB1AC(self);
    self->unk_0xC -= lbl_80542288;
    self->unk_0x24 -= lbl_80542288;
    self->unk_0x10 -= lbl_80542288;
    self->unk_0x28 -= lbl_80542288;
    self->unk_0x2B4 = lbl_8054227C;
    self->unk_0x2B1 = 1;
}
