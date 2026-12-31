/* Functions from 0x802DFA80 to 0x802DFAC4, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_802DFA80 {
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
    u8 pad_0x90[0x230 - 0x90];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234;
} UnkStruct_802DFA80;

extern const f32 lbl_80541174;
extern const f32 lbl_80541178;
extern const f32 lbl_8054117C;
extern const f32 lbl_80541180;

void fn_802DFA80(UnkStruct_802DFA80* self) {
    self->unk_0x60 = lbl_80541174;
    self->unk_0x64 = lbl_80541174;
    self->unk_0x68 = lbl_80541178;
    self->unk_0x6C = lbl_80541178;
    self->unk_0x80 = lbl_8054117C;
    self->unk_0x84 = lbl_8054117C;
    self->unk_0x88 = lbl_80541180;
    self->unk_0x8C = lbl_80541180;
    self->unk_0x230 = 0;
    self->unk_0x234 = 0xFF;
}
