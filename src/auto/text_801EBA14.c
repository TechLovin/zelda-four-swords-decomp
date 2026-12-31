/* Functions from 0x801EBA14 to 0x801EBA60, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_801EBA14 {
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ f32 unk_0x08;
    /* 0x0C */ f32 unk_0x0C;
    /* 0x10 */ f32 unk_0x10;
    /* 0x14 */ f32 unk_0x14;
    /* 0x18 */ f32 unk_0x18;
    /* 0x1C */ f32 unk_0x1C;
    /* 0x20 */ f32 unk_0x20;
    /* 0x24 */ s16 unk_0x24;
} UnkStruct_801EBA14;

extern const f32 lbl_8053F69C;
extern const f32 lbl_8053F6A0;
extern const f32 lbl_8053F6A4;
extern const f32 lbl_8053F6A8;
extern const f32 lbl_8053F6AC;
extern const f32 lbl_8053F6B0;

void fn_801EBA14(UnkStruct_801EBA14* self) {
    self->unk_0x00 = 1;
    self->unk_0x04 = 1;
    self->unk_0x08 = lbl_8053F69C;
    self->unk_0x0C = lbl_8053F6A0;
    self->unk_0x10 = lbl_8053F6A4;
    self->unk_0x14 = lbl_8053F6A8;
    self->unk_0x18 = lbl_8053F6AC;
    self->unk_0x1C = lbl_8053F6B0;
    self->unk_0x20 = lbl_8053F6AC;
    self->unk_0x24 = 0x600;
}
