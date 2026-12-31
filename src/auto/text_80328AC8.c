/* Functions from 0x80328AC8 to 0x80328B48, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_80328AC8 {
    /* 0x000 */ u8 pad_0x000[0x60];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ f32 unk_0x070;
    /* 0x074 */ f32 unk_0x074;
    /* 0x078 */ f32 unk_0x078;
    /* 0x07C */ f32 unk_0x07C;
    /* 0x080 */ f32 unk_0x080;
    /* 0x084 */ f32 unk_0x084;
    /* 0x088 */ f32 unk_0x088;
    /* 0x08C */ f32 unk_0x08C;
    /* 0x090 */ u8 pad_0x090[0x20];
    /* 0x0B0 */ u32 unk_0x0B0;
    /* 0x0B4 */ u8 pad_0x0B4[0x4];
    /* 0x0B8 */ s32 unk_0x0B8;
    /* 0x0BC */ u8 pad_0x0BC[0x4C];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 pad_0x10C[0x8];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 pad_0x118[0x118];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
} UnkStruct_80328AC8;

extern const f32 lbl_80541CC4;
extern const f32 lbl_80541CC8;
extern const f32 lbl_80541CCC;
extern const f32 lbl_80541CD0;
extern const f32 lbl_80541CD4;
extern const f32 lbl_80541CD8;
void fn_80328AC8(UnkStruct_80328AC8* self) {
    self->unk_0x108 = 10000;
    self->unk_0x234 = 0;
    self->unk_0x23C = 0;
    self->unk_0x238 = 0;
    self->unk_0x230 = 0;
    self->unk_0x114 = 2;
    self->unk_0x0B8 = 2;
    self->unk_0x0B0 = 0x1042304;
    self->unk_0x080 = lbl_80541CC4;
    self->unk_0x084 = lbl_80541CC4;
    self->unk_0x088 = lbl_80541CC8;
    self->unk_0x08C = lbl_80541CC8;
    self->unk_0x060 = lbl_80541CCC;
    self->unk_0x064 = lbl_80541CCC;
    self->unk_0x068 = lbl_80541CD0;
    self->unk_0x06C = lbl_80541CD0;
    self->unk_0x070 = lbl_80541CD4;
    self->unk_0x074 = lbl_80541CD4;
    self->unk_0x078 = lbl_80541CD8;
    self->unk_0x07C = lbl_80541CD8;
}
