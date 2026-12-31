/* Functions from 0x803221F4 to 0x8032221C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_803221F4 {
    /* 0x000 */ u8 unk_0x0[0x3C];
    /* 0x03C */ f32 unk_0x3C;
    /* 0x040 */ f32 unk_0x40;
    /* 0x044 */ f32 unk_0x44;
    /* 0x048 */ u8 unk_0x48[0x278 - 0x48];
    /* 0x278 */ s32 unk_0x278;
} UnkStruct_803221F4;

extern const f32 lbl_80541AE0;
void fn_803221F4(UnkStruct_803221F4* self) {
    self->unk_0x3C = self->unk_0x40 = self->unk_0x44 = lbl_80541AE0;
    if (self->unk_0x278 <= 180) {
        self->unk_0x278 = 182;
    }
}
