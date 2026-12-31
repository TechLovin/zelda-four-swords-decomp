/* Functions from 0x801B0710 to 0x801B07DC, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor_801B0710 {
    /* 0x000 */ u8 pad_0x0[0x3C];
    /* 0x03C */ f32 unk_0x3C;
    /* 0x040 */ f32 unk_0x40;
    /* 0x044 */ f32 unk_0x44;
    /* 0x048 */ u8 pad_0x48[0x60 - 0x48];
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
    /* 0x090 */ u8 pad_0x90[0x98 - 0x90];
    /* 0x098 */ s32 unk_0x98;
    /* 0x09C */ u8 pad_0x9C[0xB8 - 0x9C];
    /* 0x0B8 */ s32 unk_0xB8;
    /* 0x0BC */ s32 unk_0xBC;
    /* 0x0C0 */ u8 pad_0xC0[0x108 - 0xC0];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 pad_0x10C[0x230 - 0x10C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ f32 unk_0x25C;
    /* 0x260 */ f32 unk_0x260;
    /* 0x264 */ f32 unk_0x264;
} UnkActor_801B0710;

extern const f32 lbl_8053E890;
extern const f32 lbl_8053E8B4;
extern const f32 lbl_8053E8B8;
extern const f32 lbl_8053E8C0;
extern const f32 lbl_8053E8C4;
extern const f32 lbl_8053E8C8;
extern const f32 lbl_8053E8CC;
extern const f32 lbl_8053E8D0;
extern const f32 lbl_8053E8D4;
extern const f32 lbl_8053E8D8;

void fn_801B0710(UnkActor_801B0710* self) {
    self->unk_0x60 = lbl_8053E8C0;
    self->unk_0x64 = lbl_8053E8C4;
    self->unk_0x68 = lbl_8053E8C8;
    self->unk_0x6C = lbl_8053E8CC;
    self->unk_0x80 = lbl_8053E8C0;
    self->unk_0x84 = lbl_8053E8C4;
    self->unk_0x88 = lbl_8053E8C8;
    self->unk_0x8C = lbl_8053E8D0;
    self->unk_0x70 = lbl_8053E8B8;
    self->unk_0x74 = lbl_8053E8D4;
    self->unk_0x78 = lbl_8053E8B4;
    self->unk_0x7C = lbl_8053E8D8;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0xB8 = 1;
    self->unk_0x98 = 2;
    self->unk_0x250 = 0x12;
    self->unk_0xBC = 4;
    self->unk_0x25C = self->unk_0x260 = self->unk_0x264 = lbl_8053E890;
    self->unk_0x3C = self->unk_0x40 = self->unk_0x44 = lbl_8053E890;
    self->unk_0x108 = 0x3EF;
    self->unk_0x258 = 2;
    self->unk_0x254 = self->unk_0x108;
    self->unk_0x230 = 0;
}
