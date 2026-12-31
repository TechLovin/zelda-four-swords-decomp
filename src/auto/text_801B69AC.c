/* Functions from 0x801B69AC to 0x801B6A2C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor_801B69AC {
    /* 0x000 */ u8 pad_0x0[0x60];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 pad_0x70[0x10];
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u8 pad_0x90[0x8F];
    /* 0x11F */ u8 unk_0x11F;
    /* 0x120 */ u8 pad_0x120[0x110];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ f32 unk_0x24C;
    /* 0x250 */ f32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ f32 unk_0x25C;
    /* 0x260 */ f32 unk_0x260;
    /* 0x264 */ f32 unk_0x264;
    /* 0x268 */ f32 unk_0x268;
    /* 0x26C */ f32 unk_0x26C;
} UnkActor_801B69AC;

extern const f32 lbl_8053EA98;
extern const f32 lbl_8053EA9C;
extern const f32 lbl_8053EAB8;
extern const f32 lbl_8053EABC;

void fn_801B69AC(UnkActor_801B69AC* self) {
    self->unk_0x60 = lbl_8053EAB8;
    self->unk_0x64 = lbl_8053EAB8;
    self->unk_0x68 = lbl_8053EABC;
    self->unk_0x6C = lbl_8053EABC;
    self->unk_0x80 = lbl_8053EAB8;
    self->unk_0x84 = lbl_8053EAB8;
    self->unk_0x88 = lbl_8053EABC;
    self->unk_0x8C = lbl_8053EABC;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x258 = lbl_8053EA9C;
    self->unk_0x25C = lbl_8053EA9C;
    self->unk_0x260 = lbl_8053EA9C;
    self->unk_0x264 = lbl_8053EA9C;
    self->unk_0x268 = lbl_8053EA9C;
    self->unk_0x26C = lbl_8053EA9C;
    self->unk_0x24C = self->unk_0x250 = self->unk_0x254 = lbl_8053EA98;
    self->unk_0x230 = 0;
    self->unk_0x11F = 1;
}
