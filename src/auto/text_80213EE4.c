/* Functions from 0x80213EE4 to 0x80213EFC, found by decomp-toolkit. */
#include "common.h"
typedef struct UnkStruct_80207F00 {
    /* 0x00 */ u8 unk_0x00[0x3C];
    /* 0x3C */ f32 unk_0x3C;
    /* 0x40 */ f32 unk_0x40;
    /* 0x44 */ f32 unk_0x44;
} UnkStruct_80207F00;


extern const f32 lbl_8053FB80; /* 0.0f */
void fn_80213EE4(UnkStruct_80207F00* self) {
    self->unk_0x3C = lbl_8053FB80;
    self->unk_0x40 = lbl_8053FB80;
    self->unk_0x44 = lbl_8053FB80;
}

void fn_80213EF8(void) {

}
