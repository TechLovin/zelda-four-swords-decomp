/* Functions from 0x8033571C to 0x80335858, found by decomp-toolkit. */
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8033571C {
    /* 0x000 */ u8 unk_0x000[0x14];
    /* 0x014 */ f32 unk_0x14;
    /* 0x018 */ u8 unk_0x018[0x48];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 unk_0x070[0x10];
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u16 unk_0x94;
    /* 0x096 */ u8 unk_0x096[0x1A];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x4];
    /* 0x0B8 */ s32 unk_0xB8;
    /* 0x0BC */ u8 unk_0x0BC[0x4C];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x124];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ f32 unk_0x234;
    /* 0x238 */ f32 unk_0x238;
    /* 0x23C */ f32 unk_0x23C;
    /* 0x240 */ f32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ f32 unk_0x260;
    /* 0x264 */ f32 unk_0x264;
    /* 0x268 */ f32 unk_0x268;
    /* 0x26C */ s16 unk_0x26C;
} UnkStruct_8033571C;

extern const f32 lbl_80541F70;
extern const f32 lbl_80541F74;
extern const f32 lbl_80541F84;
extern const f32 lbl_80541F88;
extern const f32 lbl_80541FA8;
extern const f32 lbl_80541FB0;
extern const f32 lbl_80541FB4;
extern const f32 lbl_80541FD0;
extern const f32 lbl_80541FD4;
extern const f32 lbl_80541FD8;
extern const f32 lbl_80541FDC;
extern const f32 lbl_80541FE0;
extern const f32 lbl_80541FE4;
extern const f32 lbl_80541FE8;
extern const f32 lbl_80541FEC;
extern const f32 lbl_80541FF0;

void fn_8033571C(UnkStruct_8033571C* self) {
    self->unk_0x108 = 0x80;
    self->unk_0xB0 = 0x42304;
    if (self->unk_0x90 & 1) {
        self->unk_0x250 = 1;
        self->unk_0x60 = lbl_80541FD0;
        self->unk_0x64 = lbl_80541FD4;
        self->unk_0x68 = lbl_80541F74;
        self->unk_0x6C = lbl_80541F88;
        self->unk_0x80 = lbl_80541FD8;
        self->unk_0x84 = lbl_80541FD0;
        self->unk_0x88 = lbl_80541FDC;
        self->unk_0x8C = lbl_80541FE0;
    } else {
        self->unk_0x250 = 0;
        self->unk_0x60 = lbl_80541FD4;
        self->unk_0x64 = lbl_80541FE4;
        self->unk_0x68 = lbl_80541FB4;
        self->unk_0x6C = lbl_80541FE8;
        self->unk_0x80 = lbl_80541FEC;
        self->unk_0x84 = lbl_80541FB0;
        self->unk_0x88 = lbl_80541FF0;
        self->unk_0x8C = lbl_80541F74;
    }
    self->unk_0x94 = (self->unk_0x90 >> 4) & 1;
    self->unk_0x234 = lbl_80541F70;
    self->unk_0x238 = lbl_80541F70;
    self->unk_0x23C = lbl_80541F70;
    self->unk_0x240 = lbl_80541F84;
    self->unk_0x260 = self->unk_0x264 = self->unk_0x268 = lbl_80541F70;
    if (self->unk_0x94 == 0) {
        self->unk_0x230 = 0;
    } else {
        self->unk_0x230 = 5;
        self->unk_0x14 = lbl_80541FA8;
    }
    self->unk_0x24C = 0;
    self->unk_0x248 = 10;
    self->unk_0x244 = 100;
    self->unk_0x254 = 0;
    self->unk_0x258 = 0;
    self->unk_0x25C = 0;
    self->unk_0x26C = 0;
    self->unk_0xB8 = 1;
}
