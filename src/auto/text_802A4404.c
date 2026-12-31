/* Functions from 0x802A4404 to 0x802A4430, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_802A4404 {
    u8 pad_0x00[0x44];
    f32 unk_0x44;
    u8 pad_0x48[0x60 - 0x48];
    f32 unk_0x60;
    f32 unk_0x64;
    f32 unk_0x68;
    f32 unk_0x6C;
    u8 pad_0x70[0x230 - 0x70];
    s32 unk_0x230;
} UnkStruct_802A4404;

extern const f32 lbl_805407A4;
extern const f32 lbl_805407B4;
extern const f32 lbl_805407B8;

void fn_802A4404(UnkStruct_802A4404* self) {
    self->unk_0x60 = lbl_805407B4;
    self->unk_0x64 = lbl_805407B4;
    self->unk_0x68 = lbl_805407B8;
    self->unk_0x6C = lbl_805407B8;
    self->unk_0x44 = lbl_805407A4;
    self->unk_0x230 = 0;
}
