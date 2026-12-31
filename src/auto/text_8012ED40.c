// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8012ED40 {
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
    /* 0x094 */ u8 unk_0x094[0x1A0];
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
} UnkActor_8012ED40;

extern const f32 lbl_8053CC68;
extern const f32 lbl_8053CC6C;
extern const f32 lbl_8053CC70;
extern const f32 lbl_8053CC74;

void fn_801F5938(UnkActor_8012ED40* self);

void fn_8012ED40(UnkActor_8012ED40* self) {
    fn_801F5938(self);
    self->unk_0x234 = (self->unk_0x90 >> 8) & 0xF;
    self->unk_0x238 = (self->unk_0x90 >> 12) & 0xF;
    self->unk_0x60 = lbl_8053CC68;
    self->unk_0x64 = lbl_8053CC6C;
    self->unk_0x68 = lbl_8053CC70;
    self->unk_0x6C = lbl_8053CC74;
    self->unk_0x70 = self->unk_0x60;
    self->unk_0x74 = self->unk_0x64;
    self->unk_0x78 = self->unk_0x68;
    self->unk_0x7C = self->unk_0x6C;
    self->unk_0x80 = self->unk_0x60;
    self->unk_0x84 = self->unk_0x64;
    self->unk_0x88 = self->unk_0x68;
    self->unk_0x8C = self->unk_0x6C;
}
