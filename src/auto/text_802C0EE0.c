/* Functions from 0x802C0EE0 to 0x802C0F20, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_802C0EE0 {
    u8 pad_0x0[0x3C];
    f32 unk_0x3C;
    f32 unk_0x40;
    f32 unk_0x44;
    u8 pad_0x48[0x248 - 0x48];
    s32 unk_0x248;
    s32 unk_0x24C;
    s32 unk_0x250;
    s32 unk_0x254;
} UnkStruct_802C0EE0;

extern const f32 lbl_80540C40;

void fn_802C0EE0(UnkStruct_802C0EE0* self) {
    self->unk_0x3C = self->unk_0x40 = self->unk_0x44 = lbl_80540C40;
    self->unk_0x248 = 0;
    if (self->unk_0x254 < 180) {
        self->unk_0x254 = 180;
    }
    self->unk_0x24C = 255;
    self->unk_0x250 = 1;
}
