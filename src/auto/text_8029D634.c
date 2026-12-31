/* Functions from 0x8029D634 to 0x8029D674, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8029D634 {
    u8 pad_0x0[0x60];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    u8 pad_0x70[0x80 - 0x70];
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u32 unk_0x90;
    u8 pad_0x94[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
} UnkStruct_8029D634;

extern const f32 lbl_8054076C;
extern const f32 lbl_80540770;
extern const f32 lbl_80540774;
extern const f32 lbl_80540778;

void fn_8029D634(UnkStruct_8029D634* self) {
    self->unk_0x60 = lbl_8054076C;
    self->unk_0x64 = lbl_8054076C;
    self->unk_0x68 = lbl_80540770;
    self->unk_0x6C = lbl_80540770;
    self->unk_0x80 = lbl_80540774;
    self->unk_0x84 = lbl_80540774;
    self->unk_0x88 = lbl_80540778;
    self->unk_0x8C = lbl_80540778;
    self->unk_0x230 = self->unk_0x90 & 3;
}
