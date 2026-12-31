/* Functions from 0x80378D94 to 0x80378E54, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor_80378D94 {
    /* 0x000 */ u8 unk_0x0[0x60];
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
    /* 0x090 */ u8 unk_0x90[0x20];
    /* 0x0B0 */ u32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0xB4[0x4];
    /* 0x0B8 */ s32 unk_0xB8;
    /* 0x0BC */ s32 unk_0xBC;
    /* 0x0C0 */ u8 unk_0xC0[0x38];
    /* 0x0F8 */ s32 unk_0xF8;
    /* 0x0FC */ u8 unk_0xFC[0xA8];
    /* 0x1A4 */ s32 unk_0x1A4;
    /* 0x1A8 */ u8 unk_0x1A8[0x88];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ f32 unk_0x238;
    /* 0x23C */ f32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 unk_0x250;
    /* 0x251 */ u8 unk_0x251;
} UnkActor_80378D94;

extern const f32 lbl_80542FD8;
extern const f32 lbl_80542FDC;
extern const f32 lbl_80542FE4;
extern const f32 lbl_80543008;
extern const f32 lbl_8054300C;

void fn_80378D94(UnkActor_80378D94* self) {
    self->unk_0x60 = lbl_80543008;
    self->unk_0x64 = lbl_80542FE4;
    self->unk_0x68 = lbl_8054300C;
    self->unk_0x6C = lbl_80542FDC;
    self->unk_0x70 = self->unk_0x60;
    self->unk_0x74 = self->unk_0x64;
    self->unk_0x78 = self->unk_0x68;
    self->unk_0x7C = self->unk_0x6C;
    self->unk_0x80 = self->unk_0x60;
    self->unk_0x84 = self->unk_0x64;
    self->unk_0x88 = self->unk_0x68;
    self->unk_0x8C = self->unk_0x6C;
    self->unk_0xB8 = 1;
    self->unk_0xF8 = 2;
    self->unk_0xBC = 3;
    self->unk_0x1A4 = 1;
    self->unk_0xB0 = 0xA040304;
    self->unk_0x234 = 0;
    self->unk_0x23C = lbl_80542FD8;
    self->unk_0x238 = lbl_80542FD8;
    self->unk_0x230 = 0;
    self->unk_0x240 = 0;
    self->unk_0x250 = 0;
    self->unk_0x251 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = -1;
    self->unk_0x24C = 0;
}
