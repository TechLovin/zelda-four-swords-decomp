/* Functions from 0x802B67F8 to 0x802B684C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_802B67F8 {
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
    /* 0x090 */ u8 pad_0x90[0x1A0];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ f32 unk_0x234;
    /* 0x238 */ f32 unk_0x238;
    /* 0x23C */ f32 unk_0x23C;
    /* 0x240 */ f32 unk_0x240;
} UnkStruct_802B67F8;

extern const f32 lbl_80540A38;
extern const f32 lbl_80540A40;
extern const f32 lbl_80540A44;
extern const f32 lbl_80540A68;
extern const f32 lbl_80540A6C;
extern const f32 lbl_80540A70;

void fn_802B67F8(UnkStruct_802B67F8* self) {
    self->unk_0x60 = lbl_80540A68;
    self->unk_0x64 = lbl_80540A68;
    self->unk_0x68 = lbl_80540A6C;
    self->unk_0x6C = lbl_80540A6C;
    self->unk_0x80 = lbl_80540A44;
    self->unk_0x84 = lbl_80540A44;
    self->unk_0x88 = lbl_80540A40;
    self->unk_0x8C = lbl_80540A40;
    self->unk_0x234 = self->unk_0x238 = self->unk_0x23C = lbl_80540A38;
    self->unk_0x240 = lbl_80540A70;
    self->unk_0x230 = 0;
}
