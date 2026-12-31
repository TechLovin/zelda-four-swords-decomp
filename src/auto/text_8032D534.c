/* Functions from 0x8032D534 to 0x8032D578, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8032D534 {
    /* 0x000 */ u8 pad_0x0[0x3C];
    /* 0x03C */ f32 unk_0x3C;
    /* 0x040 */ f32 unk_0x40;
    /* 0x044 */ f32 unk_0x44;
    /* 0x048 */ u8 pad_0x48[0x230 - 0x48];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 pad_0x234[0x24C - 0x234];
    /* 0x24C */ s32 unk_0x24C;
} UnkStruct_8032D534;

extern const f32 lbl_80541D88;
extern const s32 lbl_804719D8[];
void fn_8032D534(UnkStruct_8032D534* self) {
    self->unk_0x3C = self->unk_0x40 = self->unk_0x44 = lbl_80541D88;
    if (self->unk_0x24C < 800) {
        self->unk_0x24C = 800;
    }
    self->unk_0x230 = 1;
}

s32 fn_8032D564(void* self, s32 index) {
    return lbl_804719D8[index];
}
