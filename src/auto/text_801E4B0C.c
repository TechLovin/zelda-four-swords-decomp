/* Functions from 0x801E4B0C to 0x801E4B30, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_801E4B0C {
    /* 0x00 */ f32 unk_0x00;
    /* 0x04 */ s16 unk_0x04;
    /* 0x06 */ s16 unk_0x06;
    /* 0x08 */ s16 unk_0x08;
    /* 0x0C */ f32 unk_0x0C;
    /* 0x10 */ f32 unk_0x10;
} UnkStruct_801E4B0C;

extern const f32 lbl_8053F568;

void fn_801E4B0C(UnkStruct_801E4B0C* self) {
    self->unk_0x00 = lbl_8053F568;
    self->unk_0x04 = 0;
    self->unk_0x06 = 0;
    self->unk_0x08 = 0;
    self->unk_0x0C = lbl_8053F568;
    self->unk_0x10 = lbl_8053F568;
}
