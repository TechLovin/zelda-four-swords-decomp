/* Functions from 0x802072E4 to 0x80207324, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_802072E4 {
    /* 0x00 */ u8 pad_0x00[0x60];
    /* 0x60 */ f32 unk_0x60;
    /* 0x64 */ f32 unk_0x64;
    /* 0x68 */ f32 unk_0x68;
    /* 0x6C */ f32 unk_0x6C;
    /* 0x70 */ f32 unk_0x70;
    /* 0x74 */ f32 unk_0x74;
    /* 0x78 */ f32 unk_0x78;
    /* 0x7C */ f32 unk_0x7C;
} UnkStruct_802072E4;

extern const f32 lbl_8053F8BC;
extern const f32 lbl_8053F8C0;
extern const f32 lbl_8053F8C4;

void fn_802072E4(UnkStruct_802072E4* self) {
    self->unk_0x60 = lbl_8053F8BC;
    self->unk_0x64 = lbl_8053F8C0;
    self->unk_0x68 = lbl_8053F8C4;
    self->unk_0x6C = lbl_8053F8C4;
    self->unk_0x70 = self->unk_0x60;
    self->unk_0x74 = self->unk_0x64;
    self->unk_0x78 = self->unk_0x68;
    self->unk_0x7C = self->unk_0x6C;
}
