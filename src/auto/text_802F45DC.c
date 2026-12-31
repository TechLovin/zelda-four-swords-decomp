/* Functions from 0x802F45DC to 0x802F45FC, found by decomp-toolkit. */
#include "common.h"
typedef struct UnkPos_800FD4A0 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ f32 unk_0x0C;
    /* 0x10 */ f32 unk_0x10;
} UnkPos_800FD4A0;


extern const f32 lbl_805414E0;
void fn_802F45DC(UnkPos_800FD4A0* self) {
    self->unk_0x0C += lbl_805414E0;
    self->unk_0x10 += lbl_805414E0;
}
