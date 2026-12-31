// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_80130CEC {
    /* 0x000 */ u8 unk_0x000[0x60];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ f32 unk_0x70;
    /* 0x074 */ f32 unk_0x74;
    /* 0x078 */ f32 unk_0x78;
    /* 0x07C */ f32 unk_0x7C;
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 unk_0x094[0x1A8];
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
} UnkActor_80130CEC;

extern const f32 lbl_8053CC94;
extern const f32 lbl_8053CC98;

void fn_801F5938(UnkActor_80130CEC* self);

void fn_80130CEC(UnkActor_80130CEC* self) {
    fn_801F5938(self);
    self->unk_0x60 = lbl_8053CC94;
    self->unk_0x64 = lbl_8053CC94;
    self->unk_0x68 = lbl_8053CC98;
    self->unk_0x6C = lbl_8053CC98;
    self->unk_0x70 = self->unk_0x60;
    self->unk_0x74 = self->unk_0x64;
    self->unk_0x78 = self->unk_0x68;
    self->unk_0x7C = self->unk_0x6C;
    self->unk_0x80 = self->unk_0x60;
    self->unk_0x84 = self->unk_0x64;
    self->unk_0x88 = self->unk_0x68;
    self->unk_0x8C = self->unk_0x6C;
    self->unk_0x23C = (self->unk_0x90 >> 22) & 0x1F;
    self->unk_0x240 = (self->unk_0x90 >> 17) & 0x1F;
}
